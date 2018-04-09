// ikns.cpp - реализация функций класса Ikns

#include "ikns.h"

#include <QMessageBox>
#include <QtCore>


Ikns::Ikns(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("МЧ ИКНС", ip, port, parent),
	report_kop_(0),
	report_check_(ksus_rack_codes::error),
	scenario_sent_(0),
	scenario_received_(0),
	incoming_message_size_(0),
	ikns_state_(0),
	rd_count_(0),
	at_message_count_(0),
	at_message_received_(0),
	show_ikns_reports_(false)
{
	createCommandList();
	createReportList();
	createParameterLists();
	connect(this, SIGNAL(messages(QByteArray)), this, SLOT(processIknsReport(QByteArray)));
}

void Ikns::createCommandList()
{
	command_list_.insert("Начало работы", IknsCommand(this, 0, "Начало работы", 0x01, QVariantList(), false, true));
	command_list_.insert("Завершение работы", IknsCommand(this, 0, "Завершение работы", 0x02, QVariantList(), false, true));
	command_list_.insert("Проверить связь", IknsCommand(this, 0, "Проверить связь", 0x03, QVariantList(), false, true));
	command_list_.insert("Передать информацию о сценариях", IknsCommand(this, 0, "Передать информацию о сценариях", 0x04, QVariantList(), false, true));
	command_list_.insert("Загрузить сценарий", IknsCommand(this, 0, "Загрузить сценарий", 0x05, QVariantList(), false, true));
	command_list_.insert("Начать сеанс", IknsCommand(this, 0, "Начать сеанс", 0x06, QVariantList(), false, true));
	command_list_.insert("Завершить сеанс", IknsCommand(this, 0, "Завершить сеанс", 0x08, QVariantList(), false, true));
	command_list_.insert("Массив МДИ", IknsCommand(this, 0, "Массив МДИ", 0x09, QVariantList(), false, true));
	command_list_.insert("Массив МКИ", IknsCommand(this, 0, "Массив МКИ", 0x0A, QVariantList(), false, true));
	command_list_.insert("ИОК БАЛОИ", IknsCommand(this, 0, "ИОК БАЛОИ", 0x0B, QVariantList(), false, true));
	command_list_.insert("Контроль БАЛОИ завершен", IknsCommand(this, 0, "Контроль БАЛОИ завершен", 0x0C, QVariantList(), false, true));
	command_list_.insert("Массив КПИ", IknsCommand(this, 0, "Массив КПИ", 0x0D, QVariantList(), false, true));
	command_list_.insert("Донесение МЧ КСУС положительное", IknsCommand(this, 0, "Донесение МЧ КСУС положительное", 0xA0, QVariantList(), false, false));
	command_list_.insert("Донесение МЧ КСУС отрицательное", IknsCommand(this, 0, "Донесение МЧ КСУС отрицательное", 0xA1, QVariantList(), false, false));
}

void Ikns::createReportList()
{
	report_list_.insert("Параметры выдачи МТ-АТ", 0x20);
	report_list_.insert("Параметры выдачи ИБЦ", 0x21);
	report_list_.insert("Квитанция КПИ", 0x22);
	report_list_.insert("ИБЦ", 0x23);
	report_list_.insert("Результат контроля дуплеской связи", 0x24);
	report_list_.insert("Сообщение АТ принято", 0x25);
	report_list_.insert("Запрос техн. информации БАЛОИ", 0x26);
	report_list_.insert("Информация 15Э1820", 0x27);
}

void Ikns::createParameterLists()
{
	scenario_list_.insert("Контроль каналов дуплексной связи", 0x00);
	scenario_list_.insert("Контроль каналов низкоскоростной связи", 0x01);
	scenario_list_.insert("Контроль прохождения тестовых посылок СУ (ЗИР)", 0x02);
	scenario_list_.insert("Контроль прохождения тестовых посылок СУ (ОИР)", 0x03);
	scenario_list_.insert("Контроль прохождения КПИ", 0x04);
	scenario_list_.insert("Контроль передачи ТС (ИБЦ2) (АТ)", 0x05);
	scenario_list_.insert("Контроль каналов ТС (ИБЦ1 и ИБЦ2) (МТ)", 0x06);
	scenario_list_.insert("Включение БАЛОИ (ИПАС АТ с имитатором АПД)", 0x07);
	scenario_list_.insert("Включение БАЛОИ (ИПАС АТ с АПД)", 0x08);
	scenario_list_.insert("Параметры выдачи в АТ №01011", 0x09);
	scenario_list_.insert("Параметры выдачи в АТ №01052", 0x0A);
	scenario_list_.insert("Параметры выдачи в АТ №15152", 0x0C);
	scenario_list_.insert("Контроль работоспособности БАЛОИ 11", 0x0D);
	scenario_list_.insert("Контроль работоспособности БАЛОИ 22", 0x0E);
	scenario_list_.insert("Контроль работоспособности БАЛОИ 33", 0x0F);
	scenario_list_.insert("Контроль приема квитанции на КПИ", 0x10);
	scenario_list_.insert("Контроль приема информации 15Э1820", 0x11);
	scenario_list_.insert("Сброс селекторов", 0x12);
	scenario_list_.insert("Тест", 0xFF);
}
KsusRackCommand::Ptr Ikns::makeCommand(quint16 number, QString name, QVariantList arg, bool chain, bool need_report)
{
	if (!command_list_.contains(name))
		throw std::exception("Недопустимое значение команды ИКНС");

	IknsCommand::Ptr new_command = std::make_shared<IknsCommand>(command_list_.value(name));
	new_command->setNumber(number);
	quint8 command_kop = command_list_.value(name).kop_;
	new_command->stream_ << quint16(0x0) << quint8(command_kop);
	if (command_kop && command_kop <= 0x08 || command_kop == 0x0C) // 01 - 08, 0C
	{
		switch (command_kop)
		{
		case 0x05:
			new_command->stream_ << quint8(arg[0].toInt());
			scenario_sent_ = quint8(arg[0].toInt());
			break;
		case 0x0C:
			new_command->stream_ << quint8(arg[0].toInt());
			break;
		case 0x06: // При запуске сценария сброс счетчиков сообщений АТ (проверить для чего)
			rd_count_ = 0;
			at_message_count_ = 0;
			at_message_received_ = 0;
			break;
		}
	}
	else // 09, 0A, 0B, 0D, 0xA0, 0xA1
	{
		if (command_kop == 0xA0 || command_kop == 0xA1)
			new_command->stream_ << report_kop_; // Убедиться что коп донесения сохраняется
		
		if (arg.size())
		{
			for (int i = 0; i < arg.size(); i++)
			{
				new_command->stream_ << quint16(arg[i].toInt());
			}
		}
	}
	new_command->stream_.device()->seek(0);
	new_command->stream_ << quint16(new_command->getData().size() - sizeof(quint16));
	/*for (int i = 0; i < data_block.size(); i++)
	{
		quint8 buf = data_block[i];
		new_command->stream_ << buf;
		
	}*/
	return std::static_pointer_cast<KsusRackCommand>(new_command);
}
//// 01 - 08, 0C
//int Ikns::sendCommand(QString name, quint8 additional_block_1)
//{
//	if(!command_list_.contains(name))
//		throw std::exception("Недопустимое значение команды ИКНС");
//	last_command_ = command_list_.value(name);
//	last_command_.message_stream_ << quint16(0x0) << last_command_.kop_;
//
//	if(last_command_.kop_ == 0x05)
//	{
//		last_command_.message_stream_ << quint8(additional_block_1);
//		scenario_sent_ = additional_block_1;
//	}
//
//	if(last_command_.kop_ == 0x0C)
//		last_command_.message_stream_ << quint8(additional_block_1);
//	
//	// При запуске сценария сброс счетчиков сообщений АТ
//	if(last_command_.kop_ == 0x06)
//	{
//		rd_count_ = 0;
//		at_message_count_ = 0;
//		at_message_received_ = 0;
//	}
//
//	send();
//
//	return SUCCESS;
//}
//
//// 09, 0A, 0B, 0D, 0xA0, 0xA1
//int Ikns::sendCommand(QString name, const QByteArray &data)
//{
//	if(!command_list_.contains(name))
//		throw std::exception("Недопустимое значение команды ИКНС");
//	last_command_ = command_list_.value(name);
//	last_command_.message_stream_ << quint16(0x0) << last_command_.kop_;
//
//	if(last_command_.kop_ == 0xA0 || last_command_.kop_ == 0xA1)
//		last_command_.message_stream_ << report_kop_;
//
//	if(data.size())
//		last_command_.message_stream_ << data;
//		
//	send();
//
//	return SUCCESS;
//}

//void Ikns::connectionEstablished()
//{
//	KsusRack::connectionEstablished();
//}

//int Ikns::send()
//{
//	last_command_.message_stream_.device()->seek(0);
//	last_command_.message_stream_ << quint16(last_command_.message_block_.size()-sizeof(quint16));
//	this->write(last_command_.message_block_);
//	return 0;
//}

QString Ikns::receive()
{
	QDataStream socket_stream(this);
	socket_stream.setVersion(QDataStream::Qt_4_3);
	socket_stream.setByteOrder(QDataStream::LittleEndian);
	report_.clear();
	report_stream_.device()->seek(0);

	if (incoming_message_size_ == 0)
	{
		if (bytesAvailable() < sizeof(quint16))
			return "no data";
		socket_stream >> incoming_message_size_;
	}
	if (bytesAvailable() < incoming_message_size_)
	{
		return "no data";
	}
	report_ = this->read(incoming_message_size_);
	incoming_message_size_ = 0;
	if (report_.at(0) == ((char)0x00) || report_.at(0) == ((char)0x01) || report_.at(0) == ((char)0x02))
		return "report";
	else
		return "message";
}

//void Ikns::receive()
//{
//	QDataStream socket_stream(this);
//	socket_stream.setByteOrder(QDataStream::LittleEndian);
//	socket_stream.setVersion(QDataStream::Qt_4_3);
//
//	forever
//	{
//		if(incoming_message_size_ == 0)
//		{
//			if(bytesAvailable() < sizeof(quint16))
//				break;
//			socket_stream >> incoming_message_size_;
//		}
//		
//		if(bytesAvailable() < incoming_message_size_)
//		{
//			break;
//		}
//
//		processReport(socket_stream);
//		incoming_message_size_ = 0;
//	}
//}
int Ikns::processReport(KsusRackCommand::Ptr command)
{
	report_stream_ >> report_kop_;
	if (report_kop_ == 0x0)
		report_check_ = ksus_rack_codes::success;
	else if (report_kop_ == 0x01)
	{
		toProtocol("Неверный формат команды");
		report_check_ = ksus_rack_codes::error;
	}
	else if (report_kop_ == 0x02)
	{
		toProtocol("Команда не может быть выполнена");
		report_check_ = ksus_rack_codes::error;
	}

	quint8 command_from_report;
	report_stream_ >> command_from_report;

	switch (command_from_report)
	{
	case 0x03: processConnectionCheck(report_stream_);
		break;
	case 0x04: processScenarioReport(report_stream_);
		break;
	case 0x05: processScenarioReport(report_stream_);
		break;
	default: break;
	}
	return report_check_;
}
//void Ikns::processReport(QDataStream &socket_stream)
//{
//	socket_stream >> report_kop_;
//	
//	if((report_kop_ >= 0x00) && (report_kop_ <= 0x02))
//	{
//		processReply(socket_stream); // Обработка донесения ИКНС
//		KsusRack::receive();
//	}
//	else
//		processIknsReport(socket_stream); // Обработка доклада ИКНС
//}
//
//void Ikns::processReply(QDataStream &socket_stream)
//{
//	if(report_kop_ == 0x0)
//		report_check_ = SUCCESS;
//	else if(report_kop_ == 0x01)
//	{
//		toProtocol("Неверный формат команды");
//		report_check_ = DRIVER_ERROR;
//	}
//	else if(report_kop_ == 0x02)
//	{
//		toProtocol("Команда не может быть выполнена");
//		report_check_ = DRIVER_ERROR;
//	}
//
//	quint8 command_from_report;
//	socket_stream >> command_from_report;
//
//	switch(command_from_report)
//	{
//	case 0x03: processConnectionCheck(socket_stream);
//			   break;
//	case 0x04: processScenarioReport(socket_stream);
//			   break;
//	case 0x05: processScenarioReport(socket_stream);
//			   break;
//	default: break;
//	}
//}

void Ikns::processIknsReport(QByteArray new_report)
{
	QDataStream report_stream(&new_report, QIODevice::ReadOnly);
	report_stream >> report_kop_;
	QByteArray tmp_arr;
	while (report_stream.atEnd() == false)
	{
		quint8 buf;
		report_stream >> buf;
		tmp_arr.append(buf);
	}
	QString str = "";
	QChar fill_ch = '0';
	for (int i = 0; i < tmp_arr.size(); i++)
	{
		if (i && !(i % 4))
			str.append(" ");
		int buf_int = tmp_arr[i];
		str.append(QString(" %1").arg(buf_int, 4, 16, fill_ch));
	}
	str.toUpper();
	toProtocol(QString("Принято сообщение ИКНС, КОП сообщения: %1\nДанные сообщения: %2").arg(QString::number(report_kop_, 16)).arg(str));
	sendCommand("Донесение МЧ КСУС положительное", false);
}

//void Ikns::processIknsReport(QDataStream &socket_stream)
//{
//	switch(report_kop_)
//	{
//	case 0x20:	{
//					QByteArray ikns_report = read(incoming_message_size_-1);
//					if(!message_list_.isEmpty() && message_list_.last().startsWith("С МЧ-ИКНС на РТР отправлена команда передачи CУ"))
//						message_list_.removeLast();
//					else
//						rd_count_ = 0;
//					at_message_count_ += (((quint8) ikns_report[0]) * ((quint8) ikns_report[1]) * ((quint8) ikns_report[33]));
//					rd_count_ += ikns_report[33];
//					message_list_.append(QString("С МЧ-ИКНС на РТР отправлена команда передачи CУ\n"
//												"Параметры выдачи:\n"
//												"КЦО - %1\n"
//												"КРО - %2\n"
//												"КРД - %3\n"
//												"Общее количество сообщений, передаваемых по АТ в текущем сценарии - %4").arg((quint8) ikns_report[0]).arg((quint8) ikns_report[1]).arg(rd_count_).arg(at_message_count_));
//					break;
//				}
//	case 0x25:	if(at_message_count_)
//				{
//					at_message_received_++;
//					if((at_message_count_ > 1) && show_ikns_reports_)
//						toProtocol(QString("Получено %1 из %2 ожидаемых сообщений АТ").arg(at_message_received_).arg(at_message_count_));
//				}
//				break;
//	default:	this->read(incoming_message_size_-1); // Выкидываем все пришедшие байты
//				break;
//	}
//	sendCommand("Донесение МЧ КСУС положительное", false);
//}

void Ikns::processConnectionCheck(QDataStream &socket_stream)
{
	socket_stream >> ikns_state_;
}

void Ikns::processScenarioReport(QDataStream &socket_stream)
{
	socket_stream >> scenario_received_;
	if(!report_check_)
	{
		if(scenario_sent_ == scenario_received_)
			report_check_ = ksus_rack_codes::success;
		else
			report_check_ = ksus_rack_codes::error;
	}
}

//int Ikns::getReport(int waiting_time_max)
//{
//	/*int res = waitForEvent(&ready_read_event_, waiting_time_max);
//	if(res)
//		return res;
//	else
//		return report_check_;*/
//	return 0;
//}