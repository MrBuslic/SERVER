// icbkvariable.cpp - реализация функций структуры IcbkVariable

#include "icbkvariable.h"


IcbkVariable::IcbkVariable(quint16 number, quint16 min, quint16 max, QList<quint16> size, quint16 block_size) :
number_(number),
size_(size),
block_size_(block_size)
{
	value_range_[0] = min;
	value_range_[1] = max;

	if (size_ == QList<quint16>())
		size_.append(1);

	int number_of_words = 1;
	for (int i = 0; i < size_.size(); i++)
		number_of_words *= size_[i]; // общее число СД с учётом всех индексов

	index_range_[0] = 0;
	index_range_[1] = (number_of_words / block_size) - 1;

	for(int i = 0; i < number_of_words; i++)
		data_.append(0);
}

IcbkVariable::IcbkVariable() :
number_(0),
size_(QList<quint16>()),
block_size_(0)
{
	size_.append(1);
	value_range_[0] = 0;
	value_range_[1] = 65535;
	data_.append(0);
}

IcbkVariable & IcbkVariable::operator=(const IcbkVariable & obj)
{
	if(this == &obj)
		return *this;

	number_ = obj.number_;
	size_ = obj.size_;
	block_size_ = obj.block_size_;
	value_range_[0] = obj.value_range_[0];
	value_range_[1] = obj.value_range_[1];
	index_range_[0] = obj.index_range_[0];
	index_range_[1] = obj.index_range_[1];
	data_ = obj.data_;

	return *this;
}


IcbkVariable::~IcbkVariable()
{
}

int IcbkVariable::setDataBlock(quint16 index, QList<quint16> data)
{
	if (data.size() != block_size_)
		return ARGUMENT_ERROR;

	if ((index < index_range_[0]) || (index > index_range_[1]))
		return ARGUMENT_ERROR;

	for (int i = 0; i < block_size_; i++)
	{
		if ((data[i] < value_range_[0]) || (data[i] > value_range_[1]))
			return ARGUMENT_ERROR;
		data_[i + (index * block_size_)] = data[i];
	}

	return SUCCESS;
}

quint16 & IcbkVariable::getData(quint16 first_index, quint16 second_index, quint16 third_index)
{
	if((first_index == 0xFFFF) && (second_index == 0xFFFF) && (third_index == 0xFFFF))
		return data_[0];

	if ((second_index == 0xFFFF) && (third_index == 0xFFFF))
		return data_[first_index];

	if(third_index == 0xFFFF)
		return data_[first_index * size_[0] + second_index];

	return data_[first_index * size_[0] + second_index * size_[1] + third_index];
}