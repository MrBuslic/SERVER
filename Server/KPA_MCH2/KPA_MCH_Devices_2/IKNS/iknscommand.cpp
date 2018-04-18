// iknscommand.cpp - реализация функций структуры IknsCommand

#include "iknscommand.h"

#include <QtCore>


IknsCommand::IknsCommand() :
	KsusRackCommand(),
	kop_(0)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
}

IknsCommand::IknsCommand(QObject *parent, quint16 number, QString name, quint8 kop, QVariantList arg, bool chain, bool need_report, int report_timeout) :
KsusRackCommand(number, name, arg, chain, need_report, report_timeout),
	kop_(kop)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
}

IknsCommand::IknsCommand(const IknsCommand & obj) :
	KsusRackCommand(obj)
{
	kop_ = obj.kop_;
	stream_.setByteOrder(QDataStream::LittleEndian);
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
	return *this;
}
