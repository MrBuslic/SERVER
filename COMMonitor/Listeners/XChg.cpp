#include "XChg.h"
#include <Windows.h>
//#include <MMSystem.h>
#include <QTimer>

using namespace XChgMon;

inline static unsigned short getGoodOs(const int addr)
{
	return ((addr << 11) & 0xFFFF);
}

BaseXChgListener::BaseXChgListener( int xchgid, bool _singleShot )
	: id(xchgid), currentState(XS_None), swd(SWD_NOFLAGS),
	obeyOnboardTimeBoundaries(true), finished(false), singleShot(_singleShot),
	MonitorServicesConsumer(nullptr)
{	}

void BaseXChgListener::setupAwaitedSWD( const int _swd )
{
	swd = _swd;
}

bool BaseXChgListener::checkSwdMatch(const OMNI_msg& mko_msg)
{
	switch(swd)
	{
	case SWD_NOFLAGS:
		return (mko_msg.swd == getGoodOs(addr));
	case SWD_NOREPLY:
		return (mko_msg.noReply == 1);
	case SWD_IGNORE:
		return true;
	case SWD_IGNOREFLAGS:
		return ((mko_msg.swd & 0xF800) == getGoodOs(addr));
	default:
		return (static_cast<unsigned short>(swd & 0xFFFF) == mko_msg.swd);
	}

	return true;
}

//*
//	Используемые признаки:
//	* (bool)obeyOnboardTimeBoundaries - для обмена обе границы заданы по бортовому времени
//	* (double)timeStart, timeEnd - границы по БВ
//	* (double)waitTime - время мониторинга в секундах. 
//		Отсчитывается от создания листенера (при obeyOnboardTimeBoundaries == false)
//
//	Т.о., время жизни листенера - либо жёсткое по БВ при obeyOnboardTimeBoundaries,
//		либо до истечения waitTime от момента создания листенера.
//*/

void BaseXChgListener::Commit(const OMNI_msg::SPtr& mko_msg)
{	
	if (finished)
		return;

	if (currentState == XS_None)	// получено первое сообщение
		currentState = XS_NotSeen;

	if (obeyOnboardTimeBoundaries)
	{
		double currentTime = pService->GetTime();

		/*if (currentTime < 1.0) // БВ ещё не пошло
			return;*/

		// если время ещё не настало, пропускаем анализ сообщения
		if (currentTime < timeStart)
			return;

		if (currentTime > timeEnd)
			return reportResult();
	}

	if (checkMessageMatch(*mko_msg)) // всё сошлось
		saveMatchedMessage(mko_msg);
}

void BaseXChgListener::saveMatchedMessage( const OMNI_msg::SPtr& mko_msg )
{
	currentState = XS_Seen;
	matchedMessages.push_back(mko_msg);
	emit MessageMatched(mko_msg.get());
	if (singleShot)
		reportResult();
}

void BaseXChgListener::reportResult()
{
	finished = true;
	emit Completed(this);
}

void BaseXChgListener::setupTimeBoundaries( double _timeStart, double _timeEnd, double _waitTime )
{
	timeStart = _timeStart;
	timeEnd = _timeEnd;
	waitTime = _waitTime;

	obeyOnboardTimeBoundaries = ((timeEnd > 0) && (timeStart > 0));

	// если нет хотя бы одной границы по БВ, форсируем остановку через waitTime мс
	if (!obeyOnboardTimeBoundaries)
		QTimer::singleShot(static_cast<int>(waitTime) * 1000, this, SLOT(reportResult()));
}

///////////////////////////////////////////////////////////////////////////

DataXChgListener::DataXChgListener( int xchgid, bool _singleShot )
	: BaseXChgListener(xchgid, _singleShot)
{ }

void DataXChgListener::setup( int _line, int _addr, int _saddr, 
	const QVariantList& _dataWords, bool _rxFlag)
{
	line = _line;
	rxFlag = _rxFlag;
	addr = _addr;
	saddr = _saddr;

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

bool DataXChgListener::checkMessageMatch( const OMNI_msg& mko_msg )
{
	// "быстрая" проверка по простым полям
	if ( (mko_msg.receive != rxFlag) ||
		 (mko_msg.chan != line) ||
		 (mko_msg.addr != addr) || 
		 ((saddr != 0) && (mko_msg.saddr != saddr)) // 0 в п/а == контролируем все п/а
		 )
			return false;

	if (!checkSwdMatch(mko_msg))
		return false;

	const QVariantList& src = mko_msg.words;
	if (messageFilters.empty())
		return true;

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

///////////////////////////////////////////////////////////////////////////

F4XChgListener::F4XChgListener( int xchgid, bool _singleShot )
	: BaseXChgListener(xchgid, _singleShot)
{	}

void F4XChgListener::setup( int _line, int _addr, int _f4cmd )
{
	f4cmd = _f4cmd;
	line = _line;
	addr = _addr;
}

bool F4XChgListener::checkMessageMatch( const OMNI_msg& mko_msg )
{
	if ((!mko_msg.isF4) ||
		(mko_msg.chan != line) ||
		(mko_msg.addr != addr))
			return false;

	if (!checkSwdMatch(mko_msg))
		return false;

	return (mko_msg.F4code == f4cmd);
}

///////////////////////////////////////////////////////////////////////////

DummyXChgListener::DummyXChgListener()
	: BaseXChgListener(-1, true)
{	}

bool DummyXChgListener::checkMessageMatch( const OMNI_msg& mko_msg )
{
	return true;
}
