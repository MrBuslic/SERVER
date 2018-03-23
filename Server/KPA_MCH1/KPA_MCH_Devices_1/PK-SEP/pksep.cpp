// pksep.cpp - реализация функций класса Pksep

#include "pksep.h"

#include <QtCore>


Pksep::Pksep(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("ПК-СЭП", ip, port, parent),
	send_string_("stat"),
	current_state_(QString("False;False;False;False;0;0;0;0;0;0;0;0;0;0;0;0").split(';', QString::SkipEmptyParts)),
	//socket_textstream_(this),
	ping_timer_(this),
	command_sent_(false)
{
	connect(&ping_timer_, SIGNAL(timeout()), this, SLOT(ping()));
	can_send_ = CreateEvent(NULL, TRUE, TRUE, NULL);
	//ping_timer_.setInterval(1500);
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
	//current_state_ = QString("False;False;False;False;0;0;0;0;0;0;0;0;0;0;0;0").split(';', QString::SkipEmptyParts);
	//ping_timer_.start(1500);
	//SetEvent(can_send_);
	//KsusRack::connectionEstablished();
}

void Pksep::connectionTerminated()
{
	command_sent_ = false;
	ping_timer_.stop();
	//ResetEvent(can_send_);
	//KsusRack::connectionTerminated();
}

//int Pksep::sendCommand(const QString &send_string, int waiting_time_max)
//{
//	send_string_ = send_string;
//	QTime t;
//	t.start();
//	//waitForEvent(&can_send_, waiting_time_max, false);
//
//	if(t.elapsed())
//		qDebug("Time elapsed: %d ms", t.elapsed());
//
//	ResetEvent(can_send_);
//	int result = send();
//	return result;
//}

//int Pksep::send()
//{
//	qDebug() << "command was sent: " << send_string_;
//	socket_textstream_ << send_string_;
//	socket_textstream_.flush();
//	return 0;
//}

KsusRackCommand * Pksep::makeCommand(quint16 number, QString name, QVariantList arg)
{
	KsusRackCommand * new_command = new KsusRackCommand();
	new_command->setNumber(number);

	QString tmp_str = arg[0].toString();
	/*tmp_str = tmp_str.toUtf8();
	new_command->stream_.setByteOrder(QDataStream::LittleEndian);
	new_command->stream_.device()->seek(0);
	new_command->stream_ << tmp_str;
	new_command->setArg(arg);
	QByteArray t = new_command->getData();
	QString tmp = t;*/
	new_command->setData(tmp_str);
	return new_command;
}

QString Pksep::receive()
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

//QString Pksep::receive()
//{
//	if (Pksep::canReadLine())
//		report_ = readLine();
//	else
//		throw std::exception("Ошибка при обработке донесения ПК-СЭП");
//	processReport();
//	KsusRack::receive();
//	SetEvent(can_send_);
//	return "";
//}

int Pksep::checkConnectedDevices()
{
	bool device_error = false;
	if (new_state_[0] == "False") {
		toProtocol("Источник питания не подключен");
		device_error = true;
	}
	if (new_state_[1] == "False") {
		toProtocol("Амперметр не подключен");
		device_error = true;
	}
	if (new_state_[2] == "False") {
		toProtocol("Вольтметр не подключен");
		device_error = true;
	}
	if (new_state_[3] == "False") {
		toProtocol("Блок термодатчиков не подключен");
		device_error = true;
	}

	if(device_error) {
		toProtocol("Соединение с ПК-СЭП не установлено");
		return DRIVER_ERROR;
	}
	else
		return SUCCESS;
}

int Pksep::sendPowerCommand(bool status)
{
	//sendCommand(QString("outp:stat %1").arg(status ? "1" : "0"));
	getReport();
	return checkPowerCommand(status);
}

int Pksep::checkPowerCommand(bool status)
{
	if (current_state_[4].toInt() == (int)status)
		return SUCCESS;
	else
	{
		qDebug() << current_state_;
		return DRIVER_ERROR;
	}
}
/*
int Pksep::sendConfigurationCommand(double voltage, int current, QString current_protection, int overvoltage)
{
	configuration.append(QString::number(voltage, 'f', 1));
	configuration.append(QString::number(current));
	configuration[1].append(".0");
	configuration.append(current_protection == "ВКЛ" ? "1" : "0");
	configuration.append(QString::number(overvoltage));
	configuration[3].append(".0");
	int res = 0;
	sendCommand(QString(":chan1:volt ").append(configuration[0]));
	res = getReport();
	sendCommand(QString(":chan1:curr ").append(configuration[1]));
	res = getReport();
	sendCommand(QString(":chan1:prot:curr ").append(configuration[2]));
	res = getReport();
	sendCommand(QString(":chan1:prot:volt ").append(configuration[3]));
	res = getReport();
	if (res)
	{
		message_list_.append("Ошибка при изменении конфигурации ПК-СЭП");
		throw std::exception("Ошибка при изменении конфигурации ПК-СЭП");
	}
	return checkConfigurationCommand();
}
*/
int Pksep::checkConfigurationCommand(QStringList config)
{
	bool configurationerror = false;
	if (config[0] != new_state_[7]) {
		toProtocol("Заданное выходное напряжение не установлено");
		configurationerror = true;}
	if (config[1] != new_state_[8]) {
		toProtocol("Заданный максимальный ток не установлен");
		configurationerror = true;}
	if (config[3] != new_state_[9]) {
		toProtocol("Заданное значение перенапряжения не установлено");
		configurationerror = true;}
	if (config[2] != new_state_[10]) {
		if (config[2].toUInt())
			toProtocol("Защита по току не включена");
		else
			toProtocol("Защита по току не выключена");
	}

	configuration.clear();
	if(configurationerror)
		return DRIVER_ERROR;
	else
		return SUCCESS;
}

int Pksep::processReport(KsusRackCommand * command)
{
	//QTextStream report_stream(report_);
	QString tmp_rep_str = report_;
	tmp_rep_str.chop(2);
	tmp_rep_str.replace(",", ".");
	new_state_ = tmp_rep_str.split(';', QString::SkipEmptyParts);
	qDebug() << "report";
	current_state_ = new_state_;
	report_check_ = ksus_rack_codes::success;
	return  report_check_;
}

void Pksep::ping()
{
	QVariantList arg;
	arg.append("stat");
	sendCommand("stat", false, arg);
	//getReport();
	if (new_state_.size())
	{
		float watt_temp = new_state_[12].toFloat() * new_state_[11].toFloat();
		QString spacer1 = "______";
		QString spacer2 = "________";
		QString spacer3 = "______";
		//Для вывода данных в клиент
		//emit SEPdata(QString("Напряжение: <font color=\"green\">%1</font><font color=\"white\">**********</font>Сила тока: <font color=\"green\">%2</font><font color=\"white\">**********</font>Мощность: <font color=\"green\">%2</font>").arg(new_state_[12]).arg(new_state_[11]).arg(QString::number(watt_temp)));
		emit SEPdata(QString("<font color=\"white\">%1</font> Напряжение: <font color=\"green\">%2</font> В <font color=\"white\">%3</font> <font color=\"white\">%4</font> Сила тока: <font color=\"green\">%5</font> А <font color=\"white\">%6</font> <font color=\"white\">%7</font> Мощность: <font color=\"green\">%8</font> Вт <font color=\"white\">%9</font>").arg(spacer1).arg(new_state_[12]).arg(spacer1).arg(spacer2).arg(new_state_[11]).arg(spacer2).arg(spacer3).arg(QString::number(watt_temp)).arg(spacer3));
	}
}

int Pksep::sendRequest()
{
	int res = 0;
	//sendCommand("stat");
	res = getReport();
	return res;
}

int Pksep::getReport(int waiting_time_max)
{
	//if (waitForEvent(&ready_read_event_, waiting_time_max))
	//{
	//	//SetEvent(can_send_);
	//	return DRIVER_ERROR;
	//}
	//else
	//	return report_check_;
	return 0;
}

void Pksep::connectedOnEntry()
{
	KsusRack::connectedOnEntry();
	if (!ping_timer_.isActive())
	{
		ping_timer_.start(2000);
	}
}

void Pksep::disconnectedOnEntry()
{
	KsusRack::disconnectedOnEntry();
	ping_timer_.stop();
}
