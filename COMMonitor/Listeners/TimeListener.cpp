#include "TimeListener.h"

void TimeListener::Commit(const OMNI_msg& mko_msg) 
{
	if ((mko_msg.addr == BU_TIMESTAMP_ADDR) && 
		(mko_msg.saddr == BU_TIMESTAMP_SADDR))
	{
		emit timeTick(mko_msg.words[0].toInt());
	}
}
