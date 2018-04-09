// e4440a.cpp - реализация функций класса E4440A

#include "e4440a.h"

#include <QtCore>


E4440A::E4440A(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("E4440A", ip, port, parent),
	received_message_("")
{
	message_ready_ = CreateEvent(NULL, TRUE, FALSE, NULL);
	sa_map_.insert("МТ", 1);
	sa_map_.insert("АТ", 2);
}

E4440A::~E4440A()
{
	CloseHandle(message_ready_);
}

//int E4440A::sendCommand(const QString &command, bool wait_for_reply, int max_waiting_time)
//{
//	if(connectToRack())
//		return DRIVER_ERROR;
//
//	received_message_.clear();
//
//	write(QByteArray().append(command).append('\n'));
//	
//	if(wait_for_reply)
//	{
//		if(waitForEvent(&message_ready_, max_waiting_time))
//			return DRIVER_ERROR;
//	}
//	else
//		Sleep(300);
//
//	disconnectFromRack();
//	return SUCCESS;
//}

KsusRackCommand::Ptr E4440A::makeCommand(quint16 number, QString name, QVariantList arg, bool chain, bool need_report)
{
	KsusRackCommand::Ptr new_command = std::make_shared<KsusRackCommand>(number, name, arg, chain, need_report);
	
	QString tmp_str = arg[0].toString();
	QByteArray tmp_arr;
	tmp_arr.append(tmp_str);
	new_command->setData(tmp_arr);
	return new_command;
}

QString E4440A::receive()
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

int E4440A::processReport(KsusRackCommand::Ptr command)
{
	received_message_ = report_;
	if (received_message_.size())
		report_check_ = ksus_rack_codes::success;
	else
		report_check_ = ksus_rack_codes::error;
	return report_check_;
}

//void E4440A::receive()
//{
//	received_message_.append(readAll());
//	if(received_message_.endsWith('\n')) {
//		received_message_.chop(1);
//		SetEvent(message_ready_);
//	}
//}

QByteArray E4440A::makeQuery(const QString &command)
{
	QString query = command;
	query.chop(query.size() - query.indexOf(" "));
	query.append('?');
	return QByteArray().append(query);
}

bool E4440A::checkAnswer(const QString &answer)
{
	return received_message_ == answer;
}

const int E4440A::get_freq_output(int freq_input) const
{
	int delta = freq_input - 7955;

	if(delta < 0)
		return 7515 - delta;
	else
		return 7515 + delta;
}