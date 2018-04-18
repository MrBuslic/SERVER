// ibkupicommand.cpp - реализация функций структуры IbkupiCommand

#include "ibkupicommand.h"

#include <QtCore>

QMap<QString, quint8> IbkupiCommand::report_list_ = QMap<QString, quint8>();

IbkupiCommand::IbkupiCommand(quint16 number, QString name, quint8 kop, QVariantList arg, quint32 check_field1, quint32 check_field2, int report_timeout, QObject *parent) :
KsusRackCommand(number, name, arg, false, true, report_timeout, parent),
	kop_(kop),
	check_field1_(check_field1),
	check_field2_(check_field2),
	report_descripsion_()
{
	stream_.setByteOrder(QDataStream::LittleEndian);
}

IbkupiCommand::IbkupiCommand() :
	KsusRackCommand(),
	kop_(0),
	check_field1_(0),
	check_field2_(0),
	report_descripsion_()
{
	stream_.setByteOrder(QDataStream::LittleEndian);
}

IbkupiCommand::IbkupiCommand(const IbkupiCommand & obj) :
	KsusRackCommand(obj)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	kop_ = obj.kop_;
	check_field1_ = obj.check_field1_;
	check_field2_ = obj.check_field2_;
	report_descripsion_ = obj.report_descripsion_;
}

IbkupiCommand & IbkupiCommand::operator=(const IbkupiCommand & obj)
{
	if(this == &obj)
		return *this;
	
	KsusRackCommand::operator=(obj);

	kop_ = obj.kop_;
	check_field1_ = obj.check_field1_;
	check_field2_ = obj.check_field2_;
	report_descripsion_ = obj.report_descripsion_;

	return *this;
}