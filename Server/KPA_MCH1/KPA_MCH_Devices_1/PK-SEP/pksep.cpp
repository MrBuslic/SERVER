// pksep.cpp - реализация функций класса Pksep

#include "pksep.h"

#include <QtCore>


Pksep::Pksep(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("ПК-СЭП", ip, port, parent),
	send_string_("stat"),
	socket_textstream_(this),
	pinging_(false),
	ping_timer_(this),
	command_sent_(false)
{
	//connect(&ping_timer_, SIGNAL(timeout()), this, SLOT(ping()));
	can_send_ = CreateEvent(NULL, TRUE, TRUE, NULL);
}

Pksep::~Pksep()
{
	CloseHandle(can_send_);
}
//
//int Pksep::connectToRack()
//{
//	return KsusRack::connectToRack();
//}

void Pksep::connectionEstablished()
{
	current_state_ = QString("False;False;False;False;0;0;0;0;0;0;0;0;0;0;0;0").split(';', QString::SkipEmptyParts);
	ping_timer_.start(1000);
	SetEvent(can_send_);
	KsusRack::connectionEstablished();
}

void Pksep::connectionTerminated()
{
	command_sent_ = false;
	ping_timer_.stop();
	ResetEvent(can_send_);
	KsusRack::connectionTerminated();
}

int Pksep::sendCommand(const QString &send_string, int waiting_time_max)
{
	send_string_ = send_string;
	ResetEvent(can_send_);
	if(command_sent_)
		qDebug() << "wait for can send result" << waitForEvent(&can_send_, waiting_time_max);
	command_sent_ = true;
	int result = send();
	command_sent_ = false;
	return result;
}

int Pksep::send()
{
	if(send_string_ != "stat")
		qDebug() << send_string_;
	socket_textstream_ << send_string_;
	socket_textstream_.flush();
	int res = waitForEvent(&ready_read_event_, 10000);
	if(send_string_ != "stat")
		qDebug() << "send result" << res;
	return res;
}

int Pksep::waitForCanSend(int waiting_time_max)
{
	if(command_sent_)
		return waitForEvent(&can_send_, waiting_time_max);
	else
		return 100;
}

void Pksep::receive()
{
	if(Pksep::canReadLine())
		report_ = readLine();
	else
		throw std::exception("Ошибка при обработке донесения ПК-СЭП");
	processReport();
	KsusRack::receive();
	//command_sent_ = false;
}

int Pksep::checkConnectedDevices()
{
	if(sendCommand("stat")) {
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	bool device_error = false;
	if(new_state_[0] == "False") {
		message_list_.append("Источник питания не подключен");
		device_error = true;
	}
	if(new_state_[1] == "False") {
		message_list_.append("Амперметр не подключен");
		device_error = true;
	}
	if(new_state_[2] == "False") {
		message_list_.append("Вольтметр не подключен");
		device_error = true;
	}
	if(new_state_[3] == "False") {
		message_list_.append("Блок термодатчиков не подключен");
		device_error = true;
	}

	if(device_error) {
		message_list_.prepend("Соединение с ПК-СЭП установлено");
		return DRIVER_ERROR;
	}
	else
		return SUCCESS;
}

int Pksep::sendPowerCommand(bool status)
{
	if(sendCommand(QString("outp:stat %1").arg(status ? "1" : "0"))) {
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	return checkPowerCommand(status);
}

int Pksep::checkPowerCommand(bool status)
{
	if(current_state_[4].toInt() == (int) status)
		 return SUCCESS;
	else
		return DRIVER_ERROR;
}

int Pksep::sendConfigurationCommand(double voltage, int current, QString current_protection, int overvoltage)
{
	configuration_.append(QString::number(voltage, 'f', 1));
	configuration_.append(QString::number(current));
	configuration_[1].append(".0");
	configuration_.append(current_protection == "ВКЛ" ? "1" : "0");
	configuration_.append(QString::number(overvoltage));
	configuration_[3].append(".0");

	if(sendCommand(QString(":chan1:volt ").append(configuration_[0]))) {
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	if(sendCommand(QString(":chan1:curr ").append(configuration_[1]))) {
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	if(sendCommand(QString(":chan1:prot:curr ").append(configuration_[2]))) {
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	if(sendCommand(QString(":chan1:prot:volt ").append(configuration_[3]))) {
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}


	return checkConfigurationCommand();
}

int Pksep::checkConfigurationCommand()
{
	bool configuration_error = false;
	if(configuration_[0] != new_state_[7]) {
		message_list_.append("Заданное выходное напряжение не установлено");
	}
	if(configuration_[1] != new_state_[8])
		message_list_.append("Заданный максимальный ток не установлен");
	if(configuration_[3] != new_state_[9])
		message_list_.append("Заданное значение перенапряжения не установлено");
	if(configuration_[2] != new_state_[10]) {
		if(configuration_[2].toUInt())
			message_list_.append("Защита по току не включена");
		else
			message_list_.append("Защита по току не выключена");
	}

	configuration_.clear();
	if(configuration_error)
		return DRIVER_ERROR;
	else
		return SUCCESS;
}

void Pksep::processReport()
{
	report_.chop(2);
	report_.replace(",", ".");
	if(!pinging_)
		qDebug() << report_;
	new_state_ = report_.split(';', QString::SkipEmptyParts);
	current_state_ = new_state_;
}

void Pksep::ping()
{
	if(sendCommand("stat"))
	{
		//return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	//return SUCCESS;
}

int Pksep::sendRequest()
{
	if(sendCommand("stat"))
	{
		return DRIVER_ERROR;
		SetEvent(can_send_);
	}

	return SUCCESS;
}