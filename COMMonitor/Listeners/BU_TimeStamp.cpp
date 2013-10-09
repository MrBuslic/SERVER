#include "BU_TimeStamp.h"

void BU_TimeStamp_Listener::Commit(const OMNI_msg& mko_msg) 
{
	if ((mko_msg.addr == BU_TIMESTAMP_ADDR) && 
		(mko_msg.saddr == BU_TIMESTAMP_SADDR))
	{
		emit timeTick(mko_msg.words[0].toInt(), 
			WordsToUTC(mko_msg.words[1].toInt(), mko_msg.words[2].toInt()));
	}
}

QDateTime BU_TimeStamp_Listener::WordsToUTC( unsigned short lo, unsigned short hi )
{
/*
  F E D C B A 9 8 7 6 5 4 3 2 1 0
 | hour  |   minute  |   second  |
 |    year   | month |   day   |H|
*/
	int hour = ((lo >> 12) & 0xF) | ((hi & 0x1) << 5);
	int minute = (lo >> 6) & 0x3F;
	int second = lo & 0x3F;
	int year = (hi >> 10) & 0x3F + 2000;
	int month = (hi >> 6) & 0xF;
	int day = (hi >> 1) & 0x1F;

	QDate date;
	date.setYMD(year, month, day);
	QTime time;
	time.setHMS(hour, minute, second);
	return QDateTime(date, time);
}
