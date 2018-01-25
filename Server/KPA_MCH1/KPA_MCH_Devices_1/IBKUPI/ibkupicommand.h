// ibkupicommand.h - заголовочный файл структуры IbkupiCommand

#ifndef IBKUPICOMMAND_H_
#define IBKUPICOMMAND_H_

#include <QDataStream>
//#include <QString>
#include <QStringList>

struct description
{
	quint16 report_kop_;
	uint max_wait_time_;
	quint16 check_data_;
};

struct IbkupiCommand
{
public:
	quint8 kop_;
	QByteArray message_block_;
	QDataStream message_stream_;
	quint16 report_;
	quint32 check_field1_;
	quint32 check_field2_;
	QList<description> report_descripsion_;
	
	IbkupiCommand();
	IbkupiCommand(quint8 kop, QString report, quint32 check_field1 = 0x80000000, quint32 check_field2 = 0x00000000);
	IbkupiCommand(const IbkupiCommand & obj);
	IbkupiCommand & IbkupiCommand::operator=(const IbkupiCommand & obj);
	//static void set_report_list(QMap<QString, quint16> list) { IbkupiCommand::report_list_ = list; }
	static QMap<QString, quint16> report_list_;
	
 	const quint16 get_command_number() const { return command_number_; }
	void set_command_number(quint16 new_command_number) { command_number_ = new_command_number; }
	void set_report_descripsion(QList<description> new_description) { report_descripsion_.append(new_description); }
	void set_descripsion_check_data(quint16 new_check_data, int description_pos = 1) { report_descripsion_[description_pos].check_data_ = new_check_data; }
	const quint16 get_check_data(int description_pos = 1) const { return report_descripsion_[description_pos].check_data_; }
private:
	quint16 command_number_;
	
	
};

#endif