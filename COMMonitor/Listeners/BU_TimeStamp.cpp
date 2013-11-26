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
	int hour = static_cast<int>((lo >> 12) & 0xF) | ((hi & 0x1) << 5);
	int minute = static_cast<int>((lo >> 6) & 0x3F);
	int second = static_cast<int>(lo & 0x3F);
	int year = static_cast<int>((hi >> 10) & 0x3F) + 2000;
	int month = static_cast<int>((hi >> 6) & 0xF) + 1;
	int day = static_cast<int>((hi >> 1) & 0x1F) + 1;

	QDate date;
	date.setYMD(year, month, day);
	QTime time;
	time.setHMS(hour, minute, second);
	return QDateTime(date, time);
}
