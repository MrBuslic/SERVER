// ibkupicommand.h - заголовочный файл структуры IbkupiCommand

#ifndef IBKUPICOMMAND_H_
#define IBKUPICOMMAND_H_

#include <QDataStream>
#include <QStringList>
#include "ksusrack.h"

struct description
{
	quint16 report_kop_;
	uint max_wait_time_;
	quint16 check_data_;
};

class IbkupiCommand : public KsusRackCommand
{
public:
	IbkupiCommand();
	IbkupiCommand(QObject *parent, quint16 number, QString name, quint8 kop, QVariantList arg, quint32 check_field1 = 0x80000000, quint32 check_field2 = 0x00000000);
	IbkupiCommand(const IbkupiCommand & obj);
	IbkupiCommand & IbkupiCommand::operator=(const IbkupiCommand & obj);
	quint32 getCheckField1() { return check_field1_; }
	quint32 getCheckField2() { return check_field2_; }
	quint8 getKop() { return kop_; }
	static QMap<QString, quint16> report_list_;
	void set_report_descripsion(QList<description> new_description) { report_descripsion_.append(new_description); }
	void set_descripsion_check_data(quint16 new_check_data, int description_pos = 1) { report_descripsion_[description_pos].check_data_ = new_check_data; }
	//const quint16 get_check_data(int description_pos = 1) const { return report_descripsion_[description_pos].check_data_; }
	const QList<description> getReportsDescription() const { return report_descripsion_; }
private:
	quint8 kop_;
	quint32 check_field1_;
	quint32 check_field2_;
	QList<description> report_descripsion_;
};
#endif