#include "XChg.h"
#include "../MKO_Monitor.h"
#include <MMSystem.h>

void XChgListener::Commit(const OMNI_msg& mko_msg)
{	
	if (currentState == XS_Completed)
		return;

	double currentTime = parent->onboardTimeStamp();

	// проверка, не вышел ли таймаут проверки
	if ((obeyOnboardTimeLimit && (currentTime > timeStart)) ||
			(!obeyOnboardTimeLimit && ((localTimestamp() - localStartTime) > waitTime)))
	{
		reportResult(currentState);
		currentState = XS_Completed;
	}

	// если время ещё не настало, пропускаем анализ сообщения
	if (obeyOnboardTimeLimit && (currentTime < timeStart))
		return;

	if (currentState == XS_None)	// получено первое сообщение
		currentState = XS_NotSeen;
	
	if ((mko_msg.receive == rxFlag)	&&
		(mko_msg.addr == addr) && 
		((mko_msg.saddr != 0) && (mko_msg.saddr == saddr)) && 
		checkDataMatch(mko_msg.words)
		) // всё сошлось
	{
			currentState = XS_Seen;
			matchedMessages.push_back(mko_msg);
			//reportResult(XS_Completed); 
	}
}

void XChgListener::reportResult( XChgState result )
{
	emit Completed(this, result);
}

void XChgListener::setup( int _addr, int _saddr, double _timeStart, 
	double _timeEnd, double _waitTime, const QVariantList& _dataWords, bool _rxFlag )
{
	rxFlag = _rxFlag;
	addr = _addr;
	saddr = _saddr;
	timeStart = _timeStart;
	timeEnd = _timeEnd;
	waitTime = _waitTime;

	// [[1,0xFFAC],[[1,0x3265],[2,0x6321],[3,0x1010]]
	for (auto messageIt = _dataWords.begin(); messageIt != _dataWords.end(); ++messageIt)
	{
		MESSAGE_MATCH_DATA msgMatch;
		QVariantList rawMessageMatchData = messageIt->toList();
		
		for (auto dataIt = rawMessageMatchData.begin(); dataIt != rawMessageMatchData.end(); ++dataIt)
		{
			QVariantList rawWordMatchData = dataIt->toList();
			if (rawWordMatchData.size() != 2)
				throw std::invalid_argument("Message info len != 2");

			msgMatch.push_back(WORD_MATCH_DATA(static_cast<unsigned char>(rawWordMatchData[0].toInt()), 
					static_cast<unsigned char>(rawWordMatchData[1].toInt()) ));
		}

		filters.push_back(msgMatch);
	}

	obeyOnboardTimeLimit = ((timeEnd >= 0) && (waitTime == 0));
	
	localStartTime = localTimestamp();
}

XChgListener::XChgListener( Mko_Monitor* pParent, int xchgid )
	: id(xchgid), parent(pParent), currentState(XS_None), obeyOnboardTimeLimit(true)
{	}

double XChgListener::localTimestamp()
{
	return double(timeGetTime()) / 1000;
}

bool XChgListener::checkDataMatch( const QVariantList& src )
{
	for (auto filterIt = filters.begin(); filterIt != filters.end(); ++filterIt)
	{
		bool filterMatch = true;
		for (auto wordIt = filterIt->begin(); filterMatch && (wordIt != filterIt->end()); ++wordIt)
		{
			unsigned char wordNum = wordIt->first;
			unsigned short wordVal = wordIt->second;

			filterMatch = ((wordNum < src.length()) &&
				(static_cast<unsigned short>(src[wordNum].toUInt()) == wordVal));
		}
		if (filterMatch)
			return true;
	}

	return false;
}

