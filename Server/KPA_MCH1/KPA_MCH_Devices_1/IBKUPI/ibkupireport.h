// ibkupireport.h - заголовочный файл структуры IbkupiReport

#ifndef IBKUPIREPORT_H_
#define IBKUPIREPORT_H_

#include <QDataStream>


struct IbkupiReport
{
public:
	quint8 kop_;
	QByteArray message_block_;
	QDataStream message_stream_;
	IbkupiReport();
	IbkupiReport(quint8 kop, const QByteArray &message_block);
	IbkupiReport(const IbkupiReport & obj);
	IbkupiReport & operator=(const IbkupiReport &obj);
	//QDataStream & operator>>(QDataStream &in, IbkupiReport &obj);
};

#endif