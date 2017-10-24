// iknscommand.h - заголовочный файл структуры IknsCommand

#ifndef IKNSCOMMAND_H_
#define IKNSCOMMAND_H_

#include <QDataStream>
//#include <QString>
#include <QStringList>


struct IknsCommand
{
public:
	quint8 kop_;
	QByteArray message_block_;
	QDataStream message_stream_;
	IknsCommand();
	IknsCommand(quint8 kop);
	IknsCommand(const IknsCommand & obj);
	IknsCommand & IknsCommand::operator=(const IknsCommand & obj);
};

#endif