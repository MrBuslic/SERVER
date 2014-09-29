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

// 01, 02, 03, 04, 05, 06_3, 08, 09, 0A, 0B, 0D, 0E, 0F
int Pkmt::sendCommand(QString name, quint16 additional_block_1)
{
	if(!command_list_.contains(name))
		throw std::exception("Недопустимое значение команды ПК-МТ");
	last_command_ = command_list_.value(name);
	last_command_.message_stream_ << quint8(0x05) << quint8(0) << quint8(0x01) << last_command_.kop_;

	if(last_command_.kop_ == 0x0B)
	{
		QString shos_number_str = QString::number(additional_block_1);
		quint8 shos_number_1 = shos_number_str.mid(2, 2).toUInt();
		quint8 shos_number_2 = shos_number_str.mid(0, 2).toUInt();
		last_command_.message_stream_ << quint8(shos_number_1) << quint8(shos_number_2);
	}
	if(last_command_.kop_ == 06)
	{
		last_command_.message_stream_ << quint8(additional_block_1) << quint8(0x02) << quint64(0x0) << quint8(0x0);
			imss_[additional_block_1-1].sent_ = last_command_.message_block_.right(11);
	}
	send();

	return SUCCESS;
}

// 06_1
int Pkmt::sendCommand(QString name, int nomer_imss, double chastota_prd, double skorost_gs_prd, double chastota_prm, double skorost_gs_prm, QString dekoder)
{
	if(!command_list_.contains(name))
		throw std::exception("Недопустимое значение команды ПК-МТ");
	last_command_ = command_list_.value(name);
	last_command_.message_stream_ << quint8(0x05) << quint8(0) << quint8(0x01) << last_command_.kop_;

	last_command_.message_stream_ << quint8(nomer_imss) << quint8(0x00);

	quint8 chastota_prd_ar[3];
	makeFrequencyValueArray(chastota_prd, chastota_prd_ar);
	last_command_.message_stream_ << quint8(chastota_prd_ar[0]) << quint8(chastota_prd_ar[1]) << quint8(chastota_prd_ar[2]);

	last_command_.message_stream_ << quint8(gs_speed_pr_.value(skorost_gs_prd));

	quint8 chastota_prm_ar[3];
	makeFrequencyValueArray(chastota_prm, chastota_prm_ar);
	last_command_.message_stream_ << quint8(chastota_prm_ar[0]) << quint8(chastota_prm_ar[1]) << quint8(chastota_prm_ar[2]);

	last_command_.message_stream_ << quint8(gs_speed_pr_.value(skorost_gs_prm));
	last_command_.message_stream_ << quint8(decoder_.value(dekoder));


	imss_[nomer_imss-1].sent_ = last_command_.message_block_.right(11);

	send();

	return 0;
}

// 06_2
int Pkmt::sendCommand(QString name, int nomer_imss, int nomer_lin, int skorost_gs, QString rezhim_pr, double chastota_shps, int klyuch_shps, QString struktura_shps)
{
	if(!command_list_.contains(name))
		throw std::exception("Недопустимое значение команды ПК-МТ");
	last_command_ = command_list_.value(name);
	last_command_.message_stream_ << quint8(0x05) << quint8(0) << quint8(0x01) << last_command_.kop_;

	last_command_.message_stream_ << quint8(nomer_imss) << quint8(0x01) << quint8(nomer_lin);
	last_command_.message_stream_ << quint8(gs_speed_osb_.value(skorost_gs)) << quint8(receive_mode_osb_.value(rezhim_pr)) << quint8(clock_speed_shps_.value(chastota_shps));

	last_command_.message_stream_ << quint8((klyuch_shps-1) | shps_struct_.value(struktura_shps));

	last_command_.message_stream_ << quint8(0x00) << quint8(0x00) << quint8(0x00) << quint8(0x01);


	imss_[nomer_imss-1].sent_ = last_command_.message_block_.right(11);

	send();

	return 0;
}

// 07
int Pkmt::sendCommand(QString name, QVariantList arg)
{
	if(!command_list_.contains(name))
		throw std::exception("Недопустимое значение команды ПК-МТ");
	last_command_ = command_list_.value(name);
	last_command_.message_stream_ << quint8(0x05) << quint8(0) << quint8(0x01) << last_command_.kop_;

	last_command_.message_stream_ << quint8(arg.size());
	
	for(int i=0; i<arg.size(); i++)
	{
		QVariantList channel = arg[i].toList();
		quint8 channel_type_code = channel_type_.value(channel[0].toString()); 

		last_command_.message_stream_ << quint8(channel_type_.value(channel[0].toString())) << quint8(channel[1].toUInt());
		last_command_.message_stream_ << quint8(channel_direction_.value(channel_type_.value(channel[0].toString())));
		last_command_.message_stream_ << quint8(signal_speed_.value(channel[2].toReal()));

		last_command_.message_stream_ << quint8(channel[3].toUInt()) << quint8(channel[4].toUInt()) << quint8(channel[5].toUInt());

		// Для нескольких каналов тип сигнала может быть только "Непрерывный"
		if(channel_type_code == 0x05 || channel_type_code == 0x09 || (channel_type_code > 0x09 && channel_type_code < 0x0F))
			last_command_.message_stream_ << quint8(0x00);
		else
			last_command_.message_stream_ << quint8(signal_type_.value(channel[6].toString()));
	}

	channels_data_sent_ = last_command_.message_block_.right(1 + arg.size()*8);

	send();

	return 0;
}

// 0C
int Pkmt::sendCommand(QString name, int nomer_imss, int nomer_lin, int adres_x, int adres_y, int adres_z)
{
	if(!command_list_.contains(name))
		throw std::exception("Недопустимое значение команды ПК-МТ");
	last_command_ = command_list_.value(name);
	last_command_.message_stream_ << quint8(0x05) << quint8(0) << quint8(0x01) << last_command_.kop_;

	last_command_.message_stream_ << quint8(nomer_imss) << quint8(nomer_lin);
	last_command_.message_stream_ << quint8(adres_x) << quint8(adres_y) << quint8(adres_z);

	channels_data_sent_.append(last_command_.message_block_.left(8));

	send();

	return 0;
}

void Pkmt::connectionEstablished()
{
	KsusRack::connectionEstablished();
}

int Pkmt::send()
{
	last_command_.message_stream_.device()->seek(1);
	last_command_.message_stream_ << quint8(last_command_.message_block_.size()-3);

	this->write(last_command_.message_block_);
	QString buf;
	for(int i=0; i<last_command_.message_block_.size(); i++)
		buf.append(QString::number(last_command_.message_block_[i], 16).toUpper());
	qDebug() << buf;
	return 0;
}

void Pkmt::receive()
{
	QDataStream socket_stream(this);
	socket_stream.setVersion(QDataStream::Qt_4_3);

	forever
	{
		if(bytesAvailable() < last_command_.report_size_)
		{
			break;
		}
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
		if(report_kop_ == 0x03)
			message_list_.append("СхОС с заданным номером не найдена");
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
	for(int i=0; i<3; i++)
	{ 
		if(bytesAvailable() >= 11)
			imss_[i].received_ = this->read(11);
		else
			throw std::exception("Ошибка при получении донесения о режимах ИМСС - недостаточно байт");
		if(!imss_[i].sent_.isEmpty())
		{
			report_check_ = (imss_[i].sent_ == imss_[i].received_ ? SUCCESS : LOGIC_ERROR);
			imss_[i].result = !report_check_; 
		}
		//if(imss_configuration_sent_[0] == imss_configuration_received_[0])
		//	break;
		//if(i == 2)
		//	throw std::exception("Ошибка при получении донесения о режимах ИМСС - не получена информация по заданному ИМСС");
	}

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

	last_text_message_ = this->read(message_size);
	frequency_check_result_.clear();
	/*
	if(last_text_message_[0] != '0')
	{
		message_list_.append("Ошибка при проверке частотной линейки");
		message_list_.append(errors_list_.value(last_text_message_[0].toAscii()));
		report_check_ = DRIVER_ERROR;
		return;
	}

	last_text_message_.remove(0, 1);*/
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

int Pkmt::checkImssConfiguration(bool once)
{
	int res = LOGIC_ERROR;
	Sleep(7500);
	if(once)
	{
		sendCommand("Передать информацию о режимах ИМСС");
		res = getReport();
	}
	else
	{
		int count = 60; // Ждем 5 минут
		while((--count > 0) && (res == LOGIC_ERROR))
		{
			Sleep(5000);
			sendCommand("Передать информацию о режимах ИМСС");
			res = getReport();
		}
	}
	return res;
}

int Pkmt::checkFrequencyBar()
{
	int res = LOGIC_ERROR;
	int count = 180; // Ждем 15 минут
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

void Pkmt::makeFrequencyValueArray(double frequency, quint8 *ar)
{
	QString chastota_prd_str = QString::number(frequency, 'f', 2);
	ar[0] = chastota_prd_str.mid(5, 2).toUInt(nullptr, 16);
	ar[1] = chastota_prd_str.mid(2, 2).toUInt(nullptr, 16);
	ar[2] = chastota_prd_str.mid(0, 2).toUInt(nullptr, 16);
}

void Pkmt::clearImssConf()
{
	for(int i=0; i<3; i++)
	{
		imss_[i].sent_.clear();
		imss_[i].result = false;
	}
}