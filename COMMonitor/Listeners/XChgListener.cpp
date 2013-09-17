#include "XChgListener.h"
#include "../MKO_Monitor.h"
#include <MMSystem.h>

void XChgListener::Commit(const OMNI_msg& mko_msg)
{
	double currentTime = parent->onboardTimeStamp();
	if ((obeyOnboardTimeLimit && (currentTime > timeStart)) ||
			(!obeyOnboardTimeLimit && ((localTimestamp() - localStartTime) > waitTime)))
		reportResult(currentState);

	if (obeyOnboardTimeLimit && (currentTime < timeStart))
		return;
	
}

void XChgListener::reportResult( XChgState result )
{
	emit Completed(this, result);
}

void XChgListener::setup( int _mkoLine, int _addr, int _saddr, double _timeStart, 
	double _timeEnd, double _waitTime, const QVariantList& _dataWords )
{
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

