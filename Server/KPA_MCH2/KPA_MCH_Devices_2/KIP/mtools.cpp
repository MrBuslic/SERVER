// mtools.cpp - реализация функций класса Measurement Tools

#include "mtools.h"

#include <QtCore>


MTOOLS::MTOOLS(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("MTOOLS", ip, port, parent),
	received_message_("")
{
	freq_table_.insert(1, 7515.0);
	freq_table_.insert(2, 7955.0);
	freq_table_.insert(3, 8200.0);
	freq_table_.insert(4, 1498.0);
}

KsusRackCommand::Ptr MTOOLS::makeCommand(quint16 number, QString name, QVariantList arg, bool chain, bool need_report, int report_timeout)
{
	KsusRackCommand::Ptr new_command = std::make_shared<KsusRackCommand>(number, name, arg, chain, need_report, report_timeout);
	
	QString tmp_str = arg[0].toString();
	tmp_str.append("\n");
	QByteArray tmp_arr;
	tmp_arr.append(tmp_str);
	new_command->setData(tmp_arr);
	return new_command;
}

QString MTOOLS::receive()
{
	QDataStream socket_stream(this);
	socket_stream.setVersion(QDataStream::Qt_4_3);
	socket_stream.setByteOrder(QDataStream::LittleEndian);
	report_.clear();
	report_stream_.device()->seek(0);

	if (bytesAvailable())
	{
		report_ = this->readAll();
		return "report";
	}
	else
		return "no data";
}

int MTOOLS::processReport(KsusRackCommand::Ptr command)
{
	received_message_.clear();
	received_message_ = report_;
	received_message_ = received_message_.remove("\n");
	if (received_message_.size())
		report_check_ = ksus_rack_codes::success;
	else
		report_check_ = ksus_rack_codes::error;
	return report_check_;
}