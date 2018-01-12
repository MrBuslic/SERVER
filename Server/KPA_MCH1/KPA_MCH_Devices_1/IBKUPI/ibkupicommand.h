// ibkupicommand.h - заголовочный файл структуры IbkupiCommand

#ifndef IBKUPICOMMAND_H_
#define IBKUPICOMMAND_H_

#include <QDataStream>
//#include <QString>
#include <QStringList>


struct IbkupiCommand
{
public:
	quint8 kop_;
	QByteArray message_block_;
	QDataStream message_stream_;
	quint16 report_;
	quint32 check_field1_;
	quint32 check_field2_;
	IbkupiCommand();
	IbkupiCommand(quint8 kop, QString report, quint32 check_field1 = 0x80000000, quint32 check_field2 = 0x00000000);
	IbkupiCommand(const IbkupiCommand & obj);
	IbkupiCommand & IbkupiCommand::operator=(const IbkupiCommand & obj);
	//static void set_report_list(QMap<QString, quint16> list) { IbkupiCommand::report_list_ = list; }
	static QMap<QString, quint16> report_list_;
private:
	
};

#endif