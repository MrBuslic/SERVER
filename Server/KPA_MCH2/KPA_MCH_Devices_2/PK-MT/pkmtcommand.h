// pkmtcommand.h - заголовочный файл структуры PkmtCommand

#ifndef PKMTCOMMAND_H_
#define PKMTCOMMAND_H_

#include <QDataStream>
//#include <QString>
#include <QStringList>
#include "ksusrack.h"


class PkmtCommand : public KsusRackCommand
{
public:
	quint8 kop_;
	QByteArray message_block_;
	QDataStream message_stream_;
	PkmtCommand();
	PkmtCommand(quint8 kop);
	PkmtCommand(const PkmtCommand & obj);
	PkmtCommand & PkmtCommand::operator=(const PkmtCommand & obj);
};

#endif