// iknscommand.h - заголовочный файл структуры IknsCommand

#ifndef IKNSCOMMAND_H_
#define IKNSCOMMAND_H_

#include <QDataStream>
#include <QStringList>
#include "ksusrack.h"


struct IknsCommand : public KsusRackCommand
{
public:
	typedef std::shared_ptr<IknsCommand> Ptr;
	quint8 kop_;
	IknsCommand();
	IknsCommand(QObject *parent, quint16 number, QString name, quint8 kop, QVariantList arg, bool chain, bool need_report, int report_timeout);
	IknsCommand(const IknsCommand & obj);
	IknsCommand & IknsCommand::operator=(const IknsCommand & obj);
};

#endif