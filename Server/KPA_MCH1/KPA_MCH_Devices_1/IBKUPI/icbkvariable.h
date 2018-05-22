// icbkvariable.h - заголовочный файл класс IcbkVariable

#ifndef ICBKVARIABLE_H_
#define ICBKVARIABLE_H_

#include "ksusrack.h"

class IcbkVariable
{
public:
	IcbkVariable(quint16 number, quint16 min, quint16 max, QList<quint16> size = QList<quint16>(), quint16 block_size = 1);
	IcbkVariable();
	~IcbkVariable();
	const quint16 getMin() { return value_range_[0]; }
	const quint16 getMax() { return value_range_[1]; }
	int setDataBlock(quint16 index, QList<quint16> data);
	quint16 & getData(quint16 first_index = 0xFFFF, quint16 second_index = 0xFFFF, quint16 third_index = 0xFFFF);
	quint16 getNumber() { return number_; }
	IcbkVariable & IcbkVariable::operator=(const IcbkVariable & obj);

private:
	quint16 number_;
	quint16 value_range_[2];
	quint16 index_range_[2];
	QList<quint16> size_;
	quint16 block_size_;
	QList<quint16> data_;
};
#endif