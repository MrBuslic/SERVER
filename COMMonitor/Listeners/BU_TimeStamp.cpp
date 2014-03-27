#include "BU_TimeStamp.h"
#include "BU_DataTypes.h"

void BU_TimeStamp_Listener::Commit(const OMNI_msg& mko_msg) 
{
	if (((mko_msg.addr == BU_TIMESTAMP_ADDR) && 
		(mko_msg.saddr == BU_TIMESTAMP_SADDR)) && 
		(mko_msg.nWords == 3))
	{
		pService->SetTimeStamp(mko_msg.words[0].toInt(), 
			WordsToUTC(mko_msg.words[1].toInt(), mko_msg.words[2].toInt()));
	}
}

QDateTime BU_TimeStamp_Listener::WordsToUTC( unsigned short lo, unsigned short hi )
{
	return BU_Data::BUDate(hi, lo).toQDateTime(); // ???
}
