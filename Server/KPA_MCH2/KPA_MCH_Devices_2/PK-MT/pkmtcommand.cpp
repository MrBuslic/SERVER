// pkmtcommand.cpp - реализация функций структуры PkmtCommand

#include "pkmtcommand.h"

#include <QtCore>


PkmtCommand::PkmtCommand() :
KsusRackCommand(),
kop_(0)
//message_block_(nullptr),
//message_stream_(&message_block_, QIODevice::WriteOnly)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	/*message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);*/
}

PkmtCommand::PkmtCommand(quint16 number, QString name, quint8 kop, QVariantList arg, QObject *parent) :
KsusRackCommand(number, name, arg, false, true, parent),
kop_(kop)
//message_block_(nullptr),
//message_stream_(&message_block_, QIODevice::WriteOnly)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	/*message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);*/
}

PkmtCommand::PkmtCommand(const PkmtCommand & obj) :
KsusRackCommand(obj)
//message_stream_(&message_block_, QIODevice::WriteOnly)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	kop_ = obj.kop_;
	/*if (obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
	if (message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);*/
}

PkmtCommand & PkmtCommand::operator=(const PkmtCommand & obj)
{
	if (this == &obj)
		return *this;

	KsusRackCommand::operator=(obj);

	kop_ = obj.kop_;
	/*if (this == &obj)
		return *this;
	kop_ = obj.kop_;
	if (obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	if (message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);*/
	return *this;
}
