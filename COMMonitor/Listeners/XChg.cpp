#include "XChg.h"
#include <Windows.h>
//#include <MMSystem.h>
#include <QTimer>

using namespace XChgMon;

//*
//	Используемые признаки:
//	* (bool)obeyOnboardTimeBoundaries - для обмена обе границы заданы по бортовому времени
//	* (double)timeStart, timeEnd - границы по БВ
//	* (double)waitTime - время мониторинга в секундах. 
//		Отсчитывается либо от создания листенера (при timeStart == 0)
//
//	Т.о., время жизни листенера - либо жёсткое по БВ при obeyOnboardTimeBoundaries,
//		либо до истечения waitTime от момента создания листенера.
//*/

void BaseXChgListener::Commit(const OMNI_msg& mko_msg)
{	
	if (finished)
		return;

	if (currentState == XS_None)	// получено первое сообщение
		currentState = XS_NotSeen;

	if (fastCheckMessageMismatch(mko_msg))
		return;

	if (obeyOnboardTimeBoundaries)
	{
		double currentTime = -1.0;
		emit getTime(&currentTime);

		if (fabs(currentTime + 1.0) < 0.01)
			throw std::exception("BaseXChgListener: ошибка получения метки времени при обработке сообщения");

		// если время ещё не настало, пропускаем анализ сообщения
		if (currentTime < timeStart)
			return;

		if (currentTime > timeEnd)
			return reportResult();
	}

	if (checkExactMessageMatch(mko_msg)) // всё сошлось
		saveMatchedMessage(mko_msg);

	// проверка, не закончилось ли время, отведённое на проверку
	//if ((localTimestamp() - localStartTime) > waitTime)
	//	return reportResult();
}


// "быстрая" проверка по простым полям
bool DataXChgListener::fastCheckMessageMismatch( const OMNI_msg& mko_msg )
{
	return ((mko_msg.receive != rxFlag) ||
		(mko_msg.chan != line) ||
		(mko_msg.addr != addr) || 
		(mko_msg.saddr != saddr) ||
		((os != OS_ANY) && (mko_msg.swd != os)));
}

void BaseXChgListener::saveMatchedMessage( const OMNI_msg& mko_msg )
{
	currentState = XS_Seen;
	matchedMessages.push_back(mko_msg);
	emit MessageMatched(&mko_msg);
	if (singleShot)
		reportResult();
}

void BaseXChgListener::reportResult()
{
	finished = true;
	emit Completed(this);
}


void F4XChgListener::setup( int _line, int _addr, int _f4cmd )
{
	f4cmd = _f4cmd;
	line = _line;
	addr = _addr;
}

F4XChgListener::F4XChgListener( int xchgid, bool _singleShot )
	: BaseXChgListener(xchgid, _singleShot)
{	}

bool F4XChgListener::fastCheckMessageMismatch( const OMNI_msg& mko_msg )
{
	return ((!mko_msg.isF4) ||
		(mko_msg.chan != line) ||
		(mko_msg.addr != addr));
}

bool F4XChgListener::checkExactMessageMatch( const OMNI_msg& mko_msg )
{
	return (mko_msg.F4code == f4cmd);
}

void BaseXChgListener::setupTimeBoundaries( double _timeStart, double _timeEnd, double _waitTime )
{
	timeStart = _timeStart;
	timeEnd = _timeEnd;
	waitTime = _waitTime;

	obeyOnboardTimeBoundaries = ((timeEnd > 0) && (timeStart > 0));

	//localStartTime = (waitTime > 0) ? localTimestamp() : -1;

	// если нет хотя бы одной границы по БВ, форсируем остановку через waitTime мс
	if (!obeyOnboardTimeBoundaries)
		QTimer::singleShot(waitTime * 1000, this, SLOT(reportResult()));

}

BaseXChgListener::BaseXChgListener( int xchgid, bool _singleShot )
	: id(xchgid), currentState(XS_None),
	obeyOnboardTimeBoundaries(true), finished(false), singleShot(_singleShot)
{	}

void DataXChgListener::setup( int _line, int _addr, int _saddr, 
	const QVariantList& _dataWords, bool _rxFlag, int _os)
{
	line = _line;
	rxFlag = _rxFlag;
	addr = _addr;
	saddr = _saddr;
	os = _os;

	/*[
		[
			[1,0xFFAC],
		],
		[
			[1, 0x3265],
			[2, 0x6321, 0x0FFF],
			[3, 0x0FA0, 0x0FFF, 0xFAF]
		]
	]*/
	for (auto messageIt = _dataWords.begin(); messageIt != _dataWords.end(); ++messageIt)
	{
		MESSAGE_MATCH_DATA msgMatch;
		QVariantList rawMessageMatchData = messageIt->toList();
		
		for (auto dataIt = rawMessageMatchData.begin(); dataIt != rawMessageMatchData.end(); ++dataIt)
		{
			QVariantList rawWordMatchData = dataIt->toList();
			switch (rawWordMatchData.size())
			{
			case 2:
				// [1, 0xFFAC]
				msgMatch.push_back(
					WORD_MATCH_DATA(
						static_cast<unsigned char> (rawWordMatchData[0].toInt()) - 1, /*номер СД*/ 
						static_cast<unsigned short>(rawWordMatchData[1].toInt()), /*значение min*/
						static_cast<unsigned short>(rawWordMatchData[1].toInt()), /*значение max*/
						0xFFFF																									  /*маска*/
						)
					);
				break;
			case 3:
				// [1, 0x0FAC, 0x0FFF]
				msgMatch.push_back(
					WORD_MATCH_DATA(
						static_cast<unsigned char> (rawWordMatchData[0].toInt()) - 1, /*номер СД*/
						static_cast<unsigned short>(rawWordMatchData[1].toInt()), /*значение min*/
						static_cast<unsigned short>(rawWordMatchData[1].toInt()), /*значение max*/
						static_cast<unsigned short>(rawWordMatchData[2].toInt())	/*маска*/
						)
					);
				break;
			case 4:
				// [1, 0x0FA0, 0x0FFF, 0xFAF]
				msgMatch.push_back(
					WORD_MATCH_DATA(
						static_cast<unsigned char> (rawWordMatchData[0].toInt()) - 1, /*номер СД*/
						static_cast<unsigned short>(rawWordMatchData[1].toInt()), /*значение min*/
						static_cast<unsigned short>(rawWordMatchData[3].toInt()), /*значение max*/
						static_cast<unsigned short>(rawWordMatchData[2].toInt())	/*маска*/
						)
					);
				break;
			default:
				throw std::invalid_argument("Неверное описание слова данных");
			}
		}

		messageFilters.push_back(msgMatch);
	}
}

bool DataXChgListener::checkExactMessageMatch( const OMNI_msg& mko_msg )
{
	const QVariantList& src = mko_msg.words;
	for (auto msgFilterIt = messageFilters.begin(); msgFilterIt != messageFilters.end(); ++msgFilterIt)
	{
		bool filterMatch = true;
		for ( auto wordIt = msgFilterIt->begin(); 
			filterMatch && (wordIt != msgFilterIt->end()); 
			++wordIt )
		{
			unsigned char  wordNum     = std::get<0>(*wordIt);
			unsigned short wordValMin  = std::get<1>(*wordIt);
			unsigned short wordValMax  = std::get<2>(*wordIt);
			unsigned short wordValMask = std::get<3>(*wordIt);

			if (wordNum >= src.length())
			{
				filterMatch = false;
				break;
			}

			unsigned short realValueMasked = \
				static_cast<unsigned short>(src[wordNum].toUInt()) & wordValMask;

			filterMatch = (
					(realValueMasked >= (wordValMin & wordValMask)) &&
					(realValueMasked <= (wordValMax & wordValMask))
				);
		}

		if (filterMatch)
			return true;
	}

	return false;
}

DataXChgListener::DataXChgListener( int xchgid, bool _singleShot )
	: BaseXChgListener(xchgid, _singleShot)
{ }

