// ibkupicommand.cpp - реализация функций структуры IbkupiCommand

#include "ibkupicommand.h"

#include <QtCore>

QMap<QString, quint16> IbkupiCommand::report_list_ = QMap<QString, quint16>();

IbkupiCommand::IbkupiCommand() :
	kop_(0),
	message_block_(nullptr),
	message_stream_(&message_block_, QIODevice::WriteOnly),
	report_(0),
	check_field1_(0),
	check_field2_(0),
	report_descripsion_(),
	command_number_(0)
{
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
}

IbkupiCommand::IbkupiCommand(quint8 kop, QString report, quint32 check_field1, quint32 check_field2) :
	kop_(kop),
	message_block_(nullptr),
	message_stream_(&message_block_, QIODevice::WriteOnly),
	report_(report_list_.value(report)),
	check_field1_(check_field1),
	check_field2_(check_field2),
	report_descripsion_(),
	command_number_(0)
{
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
}

IbkupiCommand::IbkupiCommand(const IbkupiCommand & obj) :
	message_stream_(&message_block_, QIODevice::WriteOnly)
{
	kop_ = obj.kop_;
	if(obj.message_block_.size() == 0)
		message_block_.resize(0);
	else
		message_block_ = obj.message_block_;
	message_stream_.setByteOrder(QDataStream::LittleEndian);
	message_stream_.setVersion(QDataStream::Qt_4_3);
	if(message_stream_.device() != nullptr)
		message_stream_.device()->seek(0);
	report_ = obj.report_;
	check_field1_ = obj.check_field1_;
	check_field2_ = obj.check_field2_;
	command_number_ = obj.command_number_;
	report_descripsion_ = obj.report_descripsion_;
}

IbkupiCommand & IbkupiCommand::operator=(const IbkupiCommand & obj)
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
	report_ = obj.report_;
	check_field1_ = obj.check_field1_;
	check_field2_ = obj.check_field2_;
	command_number_ = obj.command_number_;
	report_descripsion_ = obj.report_descripsion_;
	
	return *this;
}
