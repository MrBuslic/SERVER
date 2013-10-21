// pkmtcommand.cpp - реализация функций структуры PkmtCommand

#include "pkmtcommand.h"

#include <QtCore>


PkmtCommand::PkmtCommand() :
	kop_(0),
	report_size_(0),
	message_block_(nullptr),
	message_stream_(&message_block_, QIODevice::WriteOnly)
{
	//message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
}

PkmtCommand::PkmtCommand(quint8 kop, quint8 report_size)  :
	kop_(kop),
	report_size_(report_size),
	message_block_(nullptr),
	message_stream_(&message_block_, QIODevice::WriteOnly)
{
	//message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
}

PkmtCommand::PkmtCommand(const PkmtCommand & obj) :
	message_stream_(&message_block_, QIODevice::WriteOnly)
{
	kop_ = obj.kop_;
	report_size_ = obj.report_size_;
	if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	//message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);
}

PkmtCommand & PkmtCommand::operator=(const PkmtCommand & obj)
{
	if(this == &obj)
		return *this;
	kop_ = obj.kop_;
	report_size_ = obj.report_size_;
	if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);
	return *this;
}
