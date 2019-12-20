// pksep.cpp - реализация функций класса Pksep

#include "pksep.h"

#include <QtCore>


Pksep::Pksep(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("ПК-СЭП", ip, port, parent),
	current_state_(QString("False;False;False;False;0;0;0;0;0;0;0;0;0;0;0;0").split(';', QString::SkipEmptyParts)),
	new_state_(QString("False;False;False;False;0;0;0;0;0;0;0;0;0;0;0;0").split(';', QString::SkipEmptyParts)),
	ping_timer_(this)
{
	connect(&ping_timer_, SIGNAL(timeout()), this, SLOT(ping()));

	if (QDir().exists(QCoreApplication::applicationDirPath() + "/ПК-СЭП_журнал"))
		qDebug() << "Директория файлов журнала ПК-СЭП найдена";
	else
	{
		qDebug() << "Директория ПК-СЭП не найдена";
		if (QDir().mkdir(QCoreApplication::applicationDirPath() + "/ПК-СЭП_журнал"))
		{
			qDebug() << "Директория журнала ПК-СЭП создана";
		}
		else
		{
			qDebug() << "Директория журнала ПК-СЭП - ошибка создания";
		}
	}
	sep_log_filename_ = QString(QCoreApplication::applicationDirPath() + QString("/ПК-СЭП_журнал/Журнал СЭП %1_%2.txt").arg(QDateTime::currentDateTime().toString("yyyy.MM.dd")).arg(QTime::currentTime().toString("hh.mm.ss")));
}

KsusRackCommand::Ptr Pksep::makeCommand(quint16 number, QString name, QVariantList arg, bool chain, bool need_report, int report_timeout)
{
	KsusRackCommand::Ptr new_command = std::make_shared<KsusRackCommand>();
	new_command->setNumber(number);
	new_command->setReportTimeout(report_timeout);

	QString tmp_str = arg[0].toString();
	QByteArray tmp_arr;
	tmp_arr.append(tmp_str);
	new_command->setData(tmp_arr);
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

int Pksep::processReport(KsusRackCommand::Ptr command)
{
	QString tmp_rep_str = report_;
	tmp_rep_str.chop(2);
	tmp_rep_str.replace(",", ".");
	new_state_ = tmp_rep_str.split(';', QString::SkipEmptyParts);
	current_state_ = new_state_;
	report_check_ = ksus_rack_codes::success;
	return  report_check_;
}

void Pksep::ping()
{
	QVariantList arg;
	arg.append("stat");
	sendCommand("stat", arg, -1);

	if (new_state_.size())
	{
		//float watt_temp = round((new_state_[12].toFloat() * new_state_[11].toFloat()) * 100) / 100;
		float watt_temp = new_state_[12].toDouble() * new_state_[11].toDouble();
		QString watt_temp_str = QString::number(watt_temp);
		QStringList watt_temp_list = watt_temp_str.split('.', QString::SkipEmptyParts);
		if(watt_temp_list.size() > 1)
		{
			if (watt_temp_list[1].size() > 2)
			watt_temp_list[1].resize(2);
				else if (watt_temp_list[1].size() <= 2)
					watt_temp_list[1] = watt_temp_list[1].leftJustified(2, '0');
					else
						watt_temp_str = watt_temp_list[0] + ".00";
			watt_temp_str = watt_temp_list[0] + "." + watt_temp_list[1];
		}
		else
		{
			watt_temp_str = watt_temp_list[0] + ".00";
		}
		QString spacer1 = "______";
		QString spacer2 = "________";
		//Для вывода данных в клиент
		emit SEPdata(QString("<font color=\"white\">%1</font> Напряжение: <font color=\"green\">%2</font> В <font color=\"white\">%3</font> <font color=\"white\">%4</font> Сила тока: <font color=\"green\">%5</font> А <font color=\"white\">%6</font> <font color=\"white\">%7</font> Мощность: <font color=\"green\">%8</font> Вт <font color=\"white\">%9</font>").arg(spacer1).arg(new_state_[12]).arg(spacer1).arg(spacer2).arg(new_state_[11]).arg(spacer2).arg(spacer1).arg(watt_temp_str/*QString::number(watt_temp)*/).arg(spacer1));
		
		QFile sep_log(sep_log_filename_);
		if (!sep_log.open(QIODevice::Append | QIODevice::Text))
		{
			qDebug() << "Ошибка открытия файла лога ПК-СЭП";
			qDebug() << sep_log_filename_;
		}
		else
		{
			QTextStream out_log(&sep_log);
			out_log << QTime::currentTime().toString() + " " ;
			for (int i = 0; i < 4; i++)
			{
				if (new_state_[i] == "true")
					out_log << "1|";
				else
					out_log << "0|";
			}
			out_log << QString(new_state_[4]) << "|";
			for (int j = 5; j < new_state_.size(); j++)
			{
				if (j != 10)
				{
					QString buf_str = QString("%1").arg(new_state_[j].toDouble(), 0, 'f', 2);
					if (buf_str.size() < 5)
						buf_str.prepend("0");
					out_log << buf_str << "|";
				}
				else
					out_log << new_state_[j] << "|";
			}
			out_log << endl;
			sep_log.close();
		}
	}
}

void Pksep::connectedOnEntry()
{
	KsusRack::connectedOnEntry();
	if (!ping_timer_.isActive())
	{
		ping_timer_.start(1500);
	}
}

void Pksep::disconnectedOnEntry()
{
	KsusRack::disconnectedOnEntry();
	ping_timer_.stop();
	emit SEPdata(QString("<font color=\"red\">Нет соединения с ПК-СЭП</font>"));
}
