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
	typedef std::shared_ptr<PkmtCommand> Ptr;
	quint8 kop_;
	//QByteArray message_block_;
	//QDataStream message_stream_;
	PkmtCommand();
	PkmtCommand(quint16 number, QString name, quint8 kop, QVariantList arg, QObject *parent = 0);
	PkmtCommand(const PkmtCommand & obj);
	PkmtCommand & PkmtCommand::operator=(const PkmtCommand & obj);
	const quint8 getKop() { return kop_; }
};

#endif