// pkmtcommand.h - заголовочный файл структуры PkmtCommand

#ifndef PKMTCOMMAND_H_
#define PKMTCOMMAND_H_

#include <QDataStream>
//#include <QString>
#include <QStringList>


struct PkmtCommand
{
public:
	quint8 kop_;
	quint8 report_size_;
	QByteArray message_block_;
	QDataStream message_stream_;
	PkmtCommand();
	PkmtCommand(quint8 kop, quint8 report_size);
	PkmtCommand(const PkmtCommand & obj);
	PkmtCommand & PkmtCommand::operator=(const PkmtCommand & obj);
};

#endif