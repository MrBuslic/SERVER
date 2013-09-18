#include "XChgListener.h"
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
		reportResult(currentState);

	// если время ещё не настало, пропускаем анализ сообщения
	if (obeyOnboardTimeLimit && (currentTime < timeStart))
		return;
	
	if ((mko_msg.chan == mkoLine) && 
		(mko_msg.receive == rxFlag)	&&
		(mko_msg.addr == addr) && 
		(mko_msg.saddr == saddr) && 
		std::equal(dataWords.begin(), dataWords.end(), mko_msg.words.begin())
		) // всё сошлось
	{
			currentState = XS_Completed;
			reportResult(XS_Completed); 
	}
}

void XChgListener::reportResult( XChgState result )
{
	emit Completed(this, result);
}

void XChgListener::setup( int _mkoLine, int _addr, int _saddr, double _timeStart, 
	double _timeEnd, double _waitTime, const QVariantList& _dataWords, bool _rxFlag )
{
	rxFlag = _rxFlag;
	mkoLine = _mkoLine;
	addr = _addr;
	saddr = _saddr;
	timeStart = _timeStart;
	timeEnd = _timeEnd;
	waitTime = _waitTime;
	dataWords = _dataWords;

	obeyOnboardTimeLimit = ((timeStart >= 0) && (timeEnd >= 0) && (waitTime == 0));
	localStartTime = localTimestamp();
}

XChgListener::XChgListener( Mko_Monitor* pParent, int xchgid )
	: id(xchgid), parent(pParent), currentState(XS_None), obeyOnboardTimeLimit(true)
{	}

double XChgListener::localTimestamp()
{
	return double(timeGetTime()) / 1000;
}

