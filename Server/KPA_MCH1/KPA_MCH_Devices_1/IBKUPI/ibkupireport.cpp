// ibkupireport.cpp - реализация функций структуры IbkupiReport

#include "ibkupireport.h"

#include <QtCore>


IbkupiReport::IbkupiReport() :
	kop_(0),
	message_block_(nullptr),
	message_stream_(&message_block_, QIODevice::ReadOnly)
{
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
}

IbkupiReport::IbkupiReport(quint8 kop, const QByteArray &message_block)  :
	kop_(kop),
	message_block_(message_block),
	message_stream_(&message_block_, QIODevice::ReadOnly)
{
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
	message_stream_.device()->seek(0);
}

IbkupiReport::IbkupiReport(const IbkupiReport & obj) :
	kop_(obj.kop_),
	message_stream_(&message_block_, QIODevice::ReadOnly)
{
	if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);
}

IbkupiReport & IbkupiReport::operator=(const IbkupiReport &obj)
{
	if(this == &obj)
		return *this;
	kop_ = obj.kop_;
	if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);
	return *this;
}
//
//QDataStream & IbkupiReport::operator>>(QDataStream &in, IbkupiReport &obj)
//{
//	return in;
//}