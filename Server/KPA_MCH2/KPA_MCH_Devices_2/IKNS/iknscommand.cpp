// iknscommand.cpp - реализация функций структуры IknsCommand

#include "iknscommand.h"

#include <QtCore>


IknsCommand::IknsCommand() :
	KsusRackCommand(),
	kop_(0)
	//message_block_(nullptr),
	//message_stream_(&message_block_, QIODevice::WriteOnly)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	//message_stream_.setByteOrder(QDataStream::LittleEndian);
	//message_stream_.setVersion(QDataStream::Qt_4_3);
}

IknsCommand::IknsCommand(QObject *parent, quint16 number, QString name, quint8 kop, QVariantList arg, bool chain, bool need_report) :
	KsusRackCommand(number, name, arg, chain, need_report),
	kop_(kop)
	//message_block_(nullptr),
	//message_stream_(&message_block_, QIODevice::WriteOnly)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	/*message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);*/
}

IknsCommand::IknsCommand(const IknsCommand & obj) :
	KsusRackCommand(obj)
	//message_stream_(&message_block_, QIODevice::WriteOnly)
{
	kop_ = obj.kop_;
	stream_.setByteOrder(QDataStream::LittleEndian);
	/*if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);*/
}

IknsCommand & IknsCommand::operator=(const IknsCommand & obj)
{
	if (this == &obj)
		return *this;

	number_ = obj.number_;
	name_ = obj.name_;
	arg_ = obj.arg_;
	status_ = obj.status_;
	if (obj.data_.size() == 0)
		data_.resize(0);
	else
		data_ = obj.data_;
	if (stream_.device() != nullptr)
		stream_.device()->seek(0);

	kop_ = obj.kop_;
	/*if(this == &obj)
		return *this;
	kop_ = obj.kop_;
	if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);*/
	return *this;
}
