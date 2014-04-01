#ifndef BU_DATAFORMAT_H
#define BU_DATAFORMAT_H

#include <QDateTime>

namespace BU_Data
{

// Используется для преобразования слов данных в float и обратно
union BUFloat
{
	BUFloat()
	{
		SetRaw(0, 0);
	}

	BUFloat(const unsigned short word0, unsigned short word1)
	{
		SetRaw(word0, word1);
	}

	explicit BUFloat(const float val)
		: _value(val)
	{	}
	
	float value() 
	{
		return _value;
	}

	// Задаёт значение по данным двух составляющих его слов
	void SetRaw(const unsigned short word0, const unsigned short word1)
	{
		RAW.hi = word0;
		RAW.lo = word1;
	}

	unsigned short word0()
	{
		return RAW.hi;
	}

	unsigned short word1()
	{
		return RAW.lo;
	}

private:
	struct 
	{
		unsigned short hi;
		unsigned short lo;
	} RAW;

	float _value;
};

/*
 F E D C B A 9 8 7 6 5 4 3 2 1 0
| hour  |   minute  |   second  |
|    year   | month |   day   |H|
*/

// Используется для преобразования метки времени QDateTime
// в слова данных и обратно
union BUDate
{
	BUDate()
	{
		SetRaw(0, 0);
	};

	explicit BUDate(const QDateTime& src)
	{
		SetDateTime(src.date(), src.time());
	}

	BUDate(const QDate& srcDate, const QTime& srcTime)
	{
		SetDateTime(srcDate, srcTime);
	}
	
	BUDate(const unsigned short word0, const unsigned short word1)
	{
		SetRaw(word0, word1);
	}

	void SetRaw(const unsigned short word0, const unsigned short word1)
	{
		RAW.hi = word0;
		RAW.lo = word1;
	}
	
	void SetDateTime(const QDate& srcDate, const QTime& srcTime)
	{
		if ((srcDate.year() < 2000) || (srcDate.year() > 2063))
			throw std::invalid_argument("Год должен быть в интервале [2000, 2063]!");

		day   = srcDate.day();
		month = srcDate.month();
		year  = srcDate.year() - 2000;

		hour   = srcTime.hour();
		minute = srcTime.minute();
		second = srcTime.second();
	}

	QDateTime toQDateTime()
	{
		return QDateTime(QDate(2000 + year, month, day), QTime(hour, minute, second));
	};

	unsigned short word0()
	{
		return RAW.hi;
	}

	unsigned short word1()
	{
		return RAW.lo;
	}

private:
	typedef unsigned long BU_BITFIELD;
	struct 
	{
		BU_BITFIELD second : 6;
		BU_BITFIELD minute : 6;
		BU_BITFIELD hour   : 5;
		BU_BITFIELD day    : 5;
		BU_BITFIELD month  : 4;
		BU_BITFIELD year   : 6;
	};

	struct
	{
		unsigned short lo;
		unsigned short hi;
	} RAW;

};

}

#endif // BU_DATAFORMAT_H