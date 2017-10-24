// qpkmt.cpp - реализация функций класса Pkmt

#include "pkmt.h"

#include <QMessageBox>
#include <QtCore>


Pkmt::Pkmt(const QString &ip, quint16 port,  QObject *parent) :
	KsusRack("ПК-МТ", ip, port, parent),
	report_kop_(0),
	error_number_(0),
	report_check_(DRIVER_ERROR),
	last_text_message_("")
{
	createCommandList();
	createParameterLists();
}

void Pkmt::createCommandList()
{
	command_list_.insert("Начало работы",  PkmtCommand(0x01, 1));
	command_list_.insert("Завершение работы", PkmtCommand(0x02, 1));
	command_list_.insert("Проверить связь", PkmtCommand(0x03, 1));
	command_list_.insert("Передать информацию о режимах ИМСС", PkmtCommand(0x04, 34));
	command_list_.insert("Передать информацию о каналах", PkmtCommand(0x05, 10));
	command_list_.insert("Загрузить режимы ИМСС", PkmtCommand(0x06, 1));
	command_list_.insert("Загрузить данные каналов", PkmtCommand(0x07, 1));
	command_list_.insert("Начать сеанс", PkmtCommand(0x08, 1));
	command_list_.insert("Отчёт о качестве связи", PkmtCommand(0x09, 6));
	command_list_.insert("Завершить сеанс",  PkmtCommand(0x0A, 1));
	command_list_.insert("Начать сеанс связи по СхОС", PkmtCommand(0x0B, 1));
	command_list_.insert("Начать комплексную проверку частотной линейки", PkmtCommand(0x0C, 1));
	command_list_.insert("Получить от ПК-МТ текстовое сообщение", PkmtCommand(0x0D, 4));
	command_list_.insert("Начать прием последовательности ИК-8", PkmtCommand(0x0E, 1));
	command_list_.insert("Завершить прием последовательности ИК-8", PkmtCommand(0x0F, 1));
}

void Pkmt::createParameterLists()
{
	gs_speed_pr_.insert(1.5, 16);
	gs_speed_pr_.insert(6, 48);
	gs_speed_pr_.insert(12, 64);
	gs_speed_pr_.insert(60, 96);

	gs_speed_osb_.insert(60, 0x00);
	gs_speed_osb_.insert(300, 0x02);

	decoder_.insert("ВЫКЛ", 0x00);
	decoder_.insert("ВКЛ", 0x01);

	receive_mode_osb_.insert("Узкополосный", 0x00);
	receive_mode_osb_.insert("Широкополосный", 0x01);

	clock_speed_shps_.insert(4.8, 0x00);
	clock_speed_shps_.insert(19.2, 0x01);

	shps_struct_.insert("Периодическая", 0x00);
	shps_struct_.insert("Непериодическая", 0x10);

	channel_type_.insert("Канал ИКНС №1 ПРД", 0x01); // прд
	channel_type_.insert("Канал ИКНС №2 ПРД", 0x02); // прд
	channel_type_.insert("Канал ИКНС №3 ПРД", 0x03); // прд
	channel_type_.insert("Канал ИКНС №4 ПРД", 0x04); // прд
	channel_type_.insert("Канал ПИ8/БАЛОИ-9,6", 0x05); // прм
	channel_type_.insert("Канал СПС (ИСК) (передача)", 0x06); // прд
	channel_type_.insert("Канал КУ-1 (передача)", 0x07); // прд
	channel_type_.insert("Абонентский канал (передача)", 0x08); // прд
	channel_type_.insert("Абонентский канал (прием)", 0x09); // прм
	channel_type_.insert("Канал ИКНС №1 ПРМ", 0x0A); // прм
	channel_type_.insert("Канал ИКНС №2 ПРМ", 0x0B); // прм
	channel_type_.insert("Канал ИКНС №3 ПРМ", 0x0C); // прм
	channel_type_.insert("Канал ИКНС №4 ПРМ", 0x0D); // прм
	channel_type_.insert("Канал БАЛОИ-1,2", 0x0E); // прм
	//channel_type_.insert("Канал ИК-8", 0x0E); // прм

	channel_direction_.insert(0x01, 0x00);
	channel_direction_.insert(0x02, 0x00);
	channel_direction_.insert(0x03, 0x00);
	channel_direction_.insert(0x04, 0x00);
	channel_direction_.insert(0x05, 0x01);
	channel_direction_.insert(0x06, 0x00);
	channel_direction_.insert(0x07, 0x00);
	channel_direction_.insert(0x08, 0x00);
	channel_direction_.insert(0x09, 0x01);
	channel_direction_.insert(0x0A, 0x01);
	channel_direction_.insert(0x0B, 0x01);
	channel_direction_.insert(0x0C, 0x01);
	channel_direction_.insert(0x0D, 0x01);
	channel_direction_.insert(0x0F, 0x01);
	channel_direction_.insert(0x0E, 0x01);

	signal_speed_.insert(1.2, 0x00);
	signal_speed_.insert(2.4, 0x01);
	signal_speed_.insert(4.8, 0x02);
	signal_speed_.insert(9.6, 0x03);
	signal_speed_.insert(0.1, 0x04);

	signal_type_.insert("Непрерывный", 0x00);
	signal_type_.insert("СБД", 0x01);

	errors_list_.insert('1', "Не удалось установить соединение с ПКД-ЦН");
	errors_list_.insert('2', "Не удалось установить соединение с коммутатором");
	errors_list_.insert('3', "Не удалось установить соединение с ИМСС");
	errors_list_.insert('4', "Не удалось установить режимы МШР");
	errors_list_.insert('5', "Не получены данные ДПКР");
	errors_list_.insert('6', "Не удалось установить синхронизм с РТР");
	errors_list_.insert('7', "Нет приёма ГС в АВУР");
}

int Pkmt::sendCommand(QString name, QVariantList parameters)
{
	if(!command_list_.contains(name))
		throw std::exception("Несуществующая команда ПК-МТ");
	last_command_ = command_list_.value(name);
	last_command_.message_stream_ << quint8(0x05) << quint8(0) << quint8(0x01);
	last_command_.message_block_.append(makeDataBlock(name, parameters));

	switch(last_command_.kop_)
	{
		case 0x01:
		case 0x02:
		case 0x03:
		case 0x04:
		case 0x05:
		case 0x06:
		case 0x08:
		case 0x09:
		case 0x0A:
		case 0x0D: break;
		case 0x07: channels_data_sent_ = last_command_.message_block_.right(1 + parameters.size()*8);
				   break;
		case 0x0B:
		case 0x0C: break;
		default: throw std::exception("Неверный код команды ПК-МТ");
				 break;
	}

	send();

	return SUCCESS;
}

QByteArray Pkmt::makeDataBlock(QString name, const QVariantList &parameters)
{
	quint8 command_kop = command_list_.value(name).kop_;
	QByteArray data_block;
	QDataStream stream(&data_block, QIODevice::WriteOnly);
	stream << quint8(command_kop);

	switch(command_kop)
	{
		case 0x01:
		case 0x02:
		case 0x03:
		case 0x04:
		case 0x05:
		case 0x08:
		case 0x09:
		case 0x0A:
		case 0x0D: break;
		case 0x06: addImssConf(stream, parameters);
				   break;
		case 0x07: addChannelsConf(stream, parameters);
				   break;
		case 0x0B: addShosNumber(stream, parameters);
				   break;
		case 0x0C: addFrequencyCheck(stream, parameters);
				   break;
		default: throw std::exception("Неверный код команды ПК-МТ");
				 break;
	}

	return data_block;
}

void Pkmt::addImssConf(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(parameters[1].toUInt());

	switch(parameters[1].toUInt())
	{
		case 0: quint8 chastota_prd_ar[3];
				makeFrequencyValueArray(parameters[2].toDouble(), chastota_prd_ar);
				stream << quint8(chastota_prd_ar[0]) << quint8(chastota_prd_ar[1]) << quint8(chastota_prd_ar[2]);
				stream << quint8(gs_speed_pr_.value(parameters[3].toDouble()));

				quint8 chastota_prm_ar[3];
				makeFrequencyValueArray(parameters[4].toDouble(), chastota_prm_ar);
				stream << quint8(chastota_prm_ar[0]) << quint8(chastota_prm_ar[1]) << quint8(chastota_prm_ar[2]);
				stream << quint8(gs_speed_pr_.value(parameters[5].toDouble()));
				stream << quint8(decoder_.value(parameters[6].toString()));
				break;

		case 1: stream << quint8(parameters[2].toUInt()) << quint8(gs_speed_osb_.value(parameters[3].toUInt()));
				stream << quint8(receive_mode_osb_.value(parameters[4].toString())) << quint8(clock_speed_shps_.value(parameters[5].toDouble()));
				stream << quint8((parameters[6].toUInt()-1) | shps_struct_.value(parameters[7].toString()));
				stream << quint8(0x00) << quint8(0x00) << quint8(0x00) << quint8(0x01);
				break;

		case 2: stream << quint64(0x0) << quint8(0x0);
				break;
		default: throw std::exception("Неверный код режима работы ИМСС");
				 break;
	}
}

void Pkmt::makeFrequencyValueArray(double frequency, quint8 *ar)
{
	QString chastota_prd_str = QString::number(frequency, 'f', 2);
	ar[0] = chastota_prd_str.mid(5, 2).toUInt(nullptr, 16);
	ar[1] = chastota_prd_str.mid(2, 2).toUInt(nullptr, 16);
	ar[2] = chastota_prd_str.mid(0, 2).toUInt(nullptr, 16);
}

void Pkmt::addChannelsConf(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters.size());
	for(int i=0; i<parameters.size(); i++)
	{
		QVariantList channel = parameters[i].toList(); 
		quint8 channel_type_code = channel_type_.value(channel[0].toString()); 

		stream << quint8(channel_type_.value(channel[0].toString())) << quint8(channel[1].toUInt());
		stream << quint8(channel_direction_.value(channel_type_.value(channel[0].toString())));
		stream << quint8(signal_speed_.value(channel[2].toReal()));

		stream << quint8(channel[3].toUInt()) << quint8(channel[4].toUInt()) << quint8(channel[5].toUInt());

		// Для нескольких каналов тип сигнала может быть только "Непрерывный"
		if(channel_type_code == 0x05 || channel_type_code == 0x09 || (channel_type_code > 0x09 && channel_type_code < 0x0F))
			stream << quint8(0x00);
		else
			stream << quint8(signal_type_.value(channel[6].toString()));
	}
}

void Pkmt::addShosNumber(QDataStream &stream, const QVariantList &parameters)
{
	QString shos_number_str = QString::number(parameters[0].toUInt());
	quint8 shos_number_1 = shos_number_str.mid(2, 2).toUInt();
	quint8 shos_number_2 = shos_number_str.mid(0, 2).toUInt();
	stream << quint8(shos_number_1) << quint8(shos_number_2);
}

void Pkmt::addFrequencyCheck(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(parameters[1].toUInt());
	stream << quint8(parameters[2].toUInt()) << quint8(parameters[3].toUInt()) << quint8(parameters[4].toUInt());
	//channels_data_sent_.append(last_command_.message_block_.left(8)); 
}

int Pkmt::send()
{
	last_command_.message_stream_.device()->seek(1);
	last_command_.message_stream_ << quint8(last_command_.message_block_.size()-3);

	this->write(last_command_.message_block_);
	QString buf;
	for(int i=0; i<last_command_.message_block_.size(); i++)
		buf.append(QString::number(last_command_.message_block_[i], 16).toUpper());
	return 0;
}

void Pkmt::connectionEstablished()
{
	KsusRack::connectionEstablished();
}

void Pkmt::receive()
{
	QDataStream socket_stream(this);
	socket_stream.setVersion(QDataStream::Qt_4_3);

	forever
	{
		if(bytesAvailable() < last_command_.report_size_)
			break;
		socket_stream >> report_kop_;
		processReport(socket_stream);
	}
	KsusRack::receive();
}

void Pkmt::processReport(QDataStream &socket_stream)
{
	if(report_kop_ == 0x0)
		report_check_ = SUCCESS;
	else
	{
		switch(report_kop_)
		{
		case 0x01: message_list_.append("Неверный формат команды ПК-МТ");
				   break;
		case 0x02: message_list_.append("Команда не может быть выполнена");
				   break;
		case 0x03: message_list_.append("СхОС с заданным номером не найдена");
				   break;
		default: break;
		}
		report_check_ = DRIVER_ERROR;
	}

	switch(last_command_.kop_)
	{
	case 0x03: processConnectionCheck();
				break;
	case 0x04: processImssConfiguration(socket_stream);
				break;
	case 0x05: processChannelsData(socket_stream);
				break;
	case 0x09: processCommunicationQuality(socket_stream);
				break;
	case 0x0D: processTextMessage(socket_stream);
				break;
	default: break;
	}
}

void Pkmt::processConnectionCheck()
{
	if(report_kop_ == 0x10)
		report_check_ = SUCCESS;
	else
		report_check_ = LOGIC_ERROR;
}

void Pkmt::processImssConfiguration(QDataStream &socket_stream)
{
	bool check_flag = true;
	for(int i=0; i<3; i++)
	{ 
		if(bytesAvailable() >= 11)
			imss_[i].received_ = this->read(11);
		else
			throw std::exception("Ошибка при получении донесения о режимах ИМСС - недостаточно байт");
		if(!imss_[i].etalon_.isEmpty())
		{
			imss_[i].result = (imss_[i].etalon_ == imss_[i].received_ ? true : false);
			check_flag &= imss_[i].result;
		}
	}
	report_check_ = check_flag ? SUCCESS : LOGIC_ERROR;
	// Выкидываем остаток донесения
	//this->readAll();
}

void Pkmt::processChannelsData(QDataStream &socket_stream)
{
	channels_data_received_ = this->readAll();
	if(channels_data_received_ == channels_data_sent_) 
		report_check_ = SUCCESS;
	else
		report_check_ = DRIVER_ERROR;
}

void Pkmt::processCommunicationQuality(QDataStream &socket_stream)
{
	QString error_number_str;

	quint8 buf;

	for(int i=0; i<5; i++)
	{
		socket_stream >> buf;
		if(buf)
			error_number_str.prepend(QString::number(buf, 16));
	}

	error_number_ = error_number_str.toUInt();

	report_check_ = SUCCESS;
}

void Pkmt::processTextMessage(QDataStream &socket_stream)
{
	quint8 message_size;
	socket_stream >> message_size;
	if(!message_size)
		throw std::exception("Ошибка при получении текстового сообщения ПК-МТ - размер сообщения 0 байт");

	last_text_message_ = this->read(message_size-2);
	frequency_check_result_.clear();
	
	if(last_text_message_[0] != '0')
	{
		message_list_.append("Ошибка при проверке частотной линейки");
		//QChar key = QChar(last_text_message_[0]);
		//message_list_.append(errors_list_.value(key));
		report_check_ = DRIVER_ERROR;
		return;
	}

	last_text_message_.remove(0, 1);
	foreach(QString buf, last_text_message_.split(";", QString::SkipEmptyParts))
		frequency_check_result_.append(buf.toUInt());

	report_check_ = SUCCESS;
}

int Pkmt::getReport(int waiting_time_max)
{
	if(waitForEvent(&ready_read_event_, waiting_time_max))
		return DRIVER_ERROR;
	else
		return report_check_;
}

int Pkmt::checkImssConfiguration(const QVariantList &parameters, bool once, int waiting_time_max)
{
	for (int i = 0; i<parameters.size(); i++)
	{
		int imss_number = parameters[i].toList().at(0).toUInt();
		imss_[imss_number - 1].etalon_ = makeDataBlock("Загрузить режимы ИМСС", parameters[i].toList()).right(11);
	}

	int res = LOGIC_ERROR;
	int count = waiting_time_max / 5;
	int success_count = 0;

	if (once || (!count))
	{
		sendCommand("Передать информацию о режимах ИМСС");
		res = getReport();
	}
	else
	{
		while ((--count >= 0) && (success_count != 3))
		{
			Sleep(5000);
			sendCommand("Передать информацию о режимах ИМСС");
			res = getReport();
			res ? success_count = 0 : success_count++;
		}
	}

	for (int i = 0; i<3; i++)
	{
		if ((!imss_[i].etalon_.isEmpty()) && (!imss_[i].result))
			message_list_.append(QString("Ошибка при настройке ИМСС №%1").arg(i + 1));
	}

	clearImssConf();
	return res;
}

int Pkmt::checkFrequencyBar(int waiting_time_max)
{
	int res = LOGIC_ERROR;
	int count = waiting_time_max / 5;
	while((--count > 0) && (res == LOGIC_ERROR))
	{
		Sleep(5000);
		sendCommand("Проверить связь");
		res = getReport();
	}
	if(res)
		return res;
	else {
		sendCommand("Получить от ПК-МТ текстовое сообщение");
		return getReport();
	}
}

void Pkmt::clearImssConf()
{
	for(int i=0; i<3; i++)
	{
		imss_[i].etalon_.clear();
		imss_[i].result = false;
	}
}