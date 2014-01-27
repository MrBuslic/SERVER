#include <QDateTime>
#include "BU_DataTypes.h"

int decode_utc(QDateTime _utc)
{
	BU_Data::BUDate tmp(_utc);
	return ((tmp.word0() << 16) | (tmp.word1()));
	//QTime& tmp_time = _utc.time();
	//QDate& tmp_date = _utc.date();

	//union UTC_time
	//{
	//	int val;
	//	struct
	//	{
	//		unsigned short a0;
	//		unsigned short a1;
	//	};
	//}utc_val;


	//utc_val.a0 = (unsigned short)(tmp_time.second() + (tmp_time.minute() << 6) + ((tmp_time.hour() << 12) & 0xFFFF));
	//utc_val.a1 = (unsigned short)(((tmp_time.hour() & 0x10) >> 4) + (tmp_date.day() << 1) + (tmp_date.month() << 6) + ((tmp_date.year()-2000) << 10));

	//return utc_val.val;
}
