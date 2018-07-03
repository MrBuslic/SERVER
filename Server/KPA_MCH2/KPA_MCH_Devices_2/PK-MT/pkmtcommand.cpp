// pkmtcommand.cpp - реализация функций структуры PkmtCommand

#include "pkmtcommand.h"

#include <QtCore>


PkmtCommand::PkmtCommand() :
KsusRackCommand(),
kop_(0)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
}

PkmtCommand::PkmtCommand(quint16 number, QString name, quint8 kop, QVariantList arg, int report_timeout, QObject *parent) :
KsusRackCommand(number, name, arg, false, true, report_timeout, parent),
kop_(kop)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
}

PkmtCommand::PkmtCommand(const PkmtCommand & obj) :
KsusRackCommand(obj)
{
	stream_.setByteOrder(QDataStream::LittleEndian);
	kop_ = obj.kop_;
}

PkmtCommand & PkmtCommand::operator=(const PkmtCommand & obj)
{
	if (this == &obj)
		return *this;

	KsusRackCommand::operator=(obj);

	kop_ = obj.kop_;
	return *this;
}
