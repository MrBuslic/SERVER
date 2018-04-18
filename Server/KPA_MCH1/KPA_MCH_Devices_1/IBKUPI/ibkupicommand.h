// ibkupicommand.h - заголовочный файл структуры IbkupiCommand

#ifndef IBKUPICOMMAND_H_
#define IBKUPICOMMAND_H_

#include <QDataStream>
#include <QStringList>
#include "ksusrackcommand.h"

struct description
{
	quint16 report_kop_;
	uint max_wait_time_;
	QList<quint16> check_data_;
};

class IbkupiCommand : public KsusRackCommand
{
public:
	typedef std::shared_ptr<IbkupiCommand> Ptr;
	IbkupiCommand();
	IbkupiCommand(quint16 number, QString name, quint8 kop, QVariantList arg, quint32 check_field1 = 0x80000000, quint32 check_field2 = 0x00000000, int report_timeout = 30000, QObject *parent = 0);
	IbkupiCommand(const IbkupiCommand & obj);
	IbkupiCommand & IbkupiCommand::operator=(const IbkupiCommand & obj);
	quint32 getCheckField1() { return check_field1_; }
	quint32 getCheckField2() { return check_field2_; }
	quint8 getKop() { return kop_; }
	static QMap<QString, quint8> report_list_;
	void set_report_descripsion(QList<description> new_description) { report_descripsion_.append(new_description); }
	void add_descripsion_check_data(quint16 new_check_data, int description_pos = 1) { report_descripsion_[description_pos].check_data_.append(new_check_data); }
	const QList<description> getReportsDescription() const { return report_descripsion_; }
	void removeLastReportDescription() { report_descripsion_.removeLast(); }
private:
	quint8 kop_;
	quint32 check_field1_;
	quint32 check_field2_;
	QList<description> report_descripsion_;
};
#endif