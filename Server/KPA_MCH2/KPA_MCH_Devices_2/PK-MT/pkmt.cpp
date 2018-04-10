// qpkmt.cpp - реализация функций класса Pkmt

#include "pkmt.h"

#include <QMessageBox>
#include <QtCore>


Pkmt::Pkmt(const QString &ip, quint16 port, QObject *parent) :
KsusRack("ПК-МТ", ip, port, parent),
report_kop_(0),
report_message_length_(0),
last_PKMT_state_(0),
ARM_state_(0),
Ref_Signal_state_(0),
IMSS_1_mode_(0),
IMSS_2_mode_(0),
IMSS_3_mode_(0),
IMSS_1_state_(0),
IMSS_2_state_(0),
IMSS_3_state_(0),
Channels_state_(0),
error_number_(0),
report_check_(ksus_rack_codes::error),
last_text_message_(""),
pi8_timer_(this)
{
	createCommandList();
	createParameterLists();

	can_send_command_ = CreateEvent(NULL, TRUE, TRUE, NULL);

	pi8_timer_.setInterval(5000);
	connect(this, SIGNAL(startPI8Timer()), &pi8_timer_, SLOT(start()));
	connect(this, SIGNAL(stopPI8Timer()), &pi8_timer_, SLOT(stop()));
	connect(&pi8_timer_, SIGNAL(timeout()), this, SLOT(getPI8Data()));

	if (QDir().exists(QCoreApplication::applicationDirPath() + "/ПИ8"))
	{
		qDebug() << "Директория файлов ПИ8 найдена";
	}
	else
	{
		qDebug() << "Директория ПИ8 не найдена";
		if (QDir().mkdir(QCoreApplication::applicationDirPath() + "/ПИ8"))
		{
			qDebug() << "Директория ПИ8 создана";
		}
		else
		{
			qDebug() << "Директория ПИ8 - ошибка создания";
		}
	}

}

void Pkmt::createCommandList()
{
	command_list_.insert("Загрузить режимы ИМСС", PkmtCommand(0, "Загрузить режимы ИМСС", 0x01, QVariantList()));
	command_list_.insert("Загрузить данные каналов", PkmtCommand(0, "Загрузить данные каналов", 0x02, QVariantList()));
	command_list_.insert("Начать комплексную проверку", PkmtCommand(0, "Начать комплексную проверку", 0x03, QVariantList()));
	command_list_.insert("Остановить комплексную проверку", PkmtCommand(0, "Остановить комплексную проверку", 0x04, QVariantList()));
	command_list_.insert("Получить данные ПИ8", PkmtCommand(0, "Получить данные ПИ8", 0x05, QVariantList()));
	command_list_.insert("Передать информацию о состоянии МЧ ПК-МТ", PkmtCommand(0, "Передать информацию о состоянии МЧ ПК-МТ", 0x06, QVariantList()));
	command_list_.insert("Установить длину теста", PkmtCommand(0, "Установить длину теста", 0x07, QVariantList()));
	command_list_.insert("Установить параметры ИДЦК", PkmtCommand(0, "Установить параметры ИДЦК", 0x08, QVariantList()));
	command_list_.insert("Установить затухание на выходе ИМСС", PkmtCommand(0, "Установить затухание на выходе ИМСС", 0x09, QVariantList()));
	command_list_.insert("Установить затухание на выходе БПР 0917-70", PkmtCommand(0, "Установить затухание на выходе БПР 0917-70", 0x0A, QVariantList()));
	command_list_.insert("Управление опорным сигналом БПЧ ПРД", PkmtCommand(0, "Управление опорным сигналом БПЧ ПРД", 0x0B, QVariantList()));
	command_list_.insert("Управление опорным сигналом БПР 0917-70", PkmtCommand(0, "Управление опорным сигналом БПР 0917-70", 0x0C, QVariantList()));
	command_list_.insert("Управление частотой БПР 0917-70", PkmtCommand(0, "Управление частотой БПР 0917-70", 0x0E, QVariantList()));
	command_list_.insert("Выключить ПЭВМ МЧ ПК-МТ", PkmtCommand(0, "Выключить ПЭВМ МЧ ПК-МТ", 0x0D, QVariantList()));
}

void Pkmt::createParameterLists()
{
	//Новые параметры ++++++++++++++++++++++++
	imss_station_number_.insert(1, 0x01);
	imss_station_number_.insert(2, 0x02);
	imss_station_number_.insert(3, 0x03);

	imss_station_mode_.insert("ПР", 0x00);
	imss_station_mode_.insert("ОСБ", 0x01);
	imss_station_mode_.insert("контроль", 0x02);
	imss_station_mode_.insert("не используется", 0x03);

	speed_gs_prd_.insert(1.5, 0x10);
	speed_gs_prd_.insert(6, 0x30);
	speed_gs_prd_.insert(12, 0x40);
	speed_gs_prd_.insert(60, 0x60);

	speed_gs_prm_.insert(1.5, 0x10);
	speed_gs_prm_.insert(6, 0x30);
	speed_gs_prm_.insert(12, 0x40);
	speed_gs_prm_.insert(60, 0x60);

	for (int i = 1; i < 47; i++)
	{
		quint8 buf_num = i;
		line_number_.insert(i, buf_num);
	}

	recive_gs_speed_.insert(60, 0x00);
	recive_gs_speed_.insert(300, 0x02);

	receive_mode_osb_.insert("Узкополосный", 0x00);
	receive_mode_osb_.insert("Широкополосный", 0x01);

	clock_speed_shps_.insert("4.8", 0x00);
	clock_speed_shps_.insert("19.2", 0x01);

	struct_shps_prm_.insert("Периодическая", 0x00);
	struct_shps_prm_.insert("Непериодическая", 0x10);
	key_shps_prm_.insert("Основной", 0x00);
	key_shps_prm_.insert("Резервный", 0x01);

	channel_type_.insert("ППА ПРД 1", 0x01);
	channel_type_.insert("ППА ПРД 2", 0x02);
	channel_type_.insert("ППА ПРД 3", 0x03);
	channel_type_.insert("ППА ПРМ 1", 0x04);
	channel_type_.insert("ППА ПРМ 2", 0x05);
	channel_type_.insert("ППА ПРМ 3", 0x06);
	channel_type_.insert("ИКНС ПРД", 0x07);
	channel_type_.insert("БАЛОИ-1.2", 0x08);
	channel_type_.insert("БАЛОИ-9.6", 0x09);
	channel_type_.insert("ПИ8", 0x0A);

	test_length_.insert("е4", 0x40);
	test_length_.insert("2е4", 0x42);
	test_length_.insert("5е4", 0x45);
	test_length_.insert("е5", 0x50);
	test_length_.insert("2е5", 0x52);
	test_length_.insert("5е5", 0x55);
	test_length_.insert("е6", 0x60);
	test_length_.insert("2е6", 0x62);
	test_length_.insert("5е6", 0x65);
	test_length_.insert("е7", 0x70);
	test_length_.insert("2е7", 0x72);
	test_length_.insert("5е7", 0x75);

	sequence_type_.insert("Меандр", 0x22);
	sequence_type_.insert("1110010", 0x23);
	sequence_type_.insert("ПСП 4", 0x25);
	sequence_type_.insert("ПСП 9", 0x26);
	sequence_type_.insert("ПСП 15", 0x27);
	sequence_type_.insert("1000000", 0x28);
	sequence_type_.insert("0111111", 0x29);

	ref_signal_state_.insert("вкл", 0x01);
	ref_signal_state_.insert("откл", 0x00);

	quint8 buf_num = 0;
	for (double i = 0; i < 32; i = i + 0.5)
	{
		attenuation_value_.insert(i, buf_num);
		buf_num++;
	}

	freq_table_.insert("f1", 7515);
	freq_table_.insert("f2", 7955);
	freq_table_.insert("f3", 8200);
	freq_table_.insert("f4", 1498);

	//+++++++++++++++++++++++++++++++++++++++++++++++++
	/*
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
	*/

	errors_list_.insert('1', "Не удалось установить соединение с ПКД-ЦН");
	errors_list_.insert('2', "Не удалось установить соединение с коммутатором");
	errors_list_.insert('3', "Не удалось установить соединение с ИМСС");
	errors_list_.insert('4', "Не удалось установить режимы МШР");
	errors_list_.insert('5', "Не получены данные ДПКР");
	errors_list_.insert('6', "Не удалось установить синхронизм с РТР");
	errors_list_.insert('7', "Нет приёма ГС в АВУР");
}

KsusRackCommand::Ptr Pkmt::makeCommand(quint16 number, QString name, QVariantList arg, bool chain, bool need_report)
{
	if (!command_list_.contains(name))
		throw std::exception("Несуществующая команда ПК-МТ");
	
	PkmtCommand::Ptr new_command = std::make_shared<PkmtCommand>(command_list_.value(name));
	new_command->setNumber(number);
	
	QByteArray MessageDataBlock;
	MessageDataBlock = makeDataBlock(name, arg);
	new_command->stream_ << quint32(MessageDataBlock.size()); //Добавляем длину сообщения
	for (int i = 0; i < MessageDataBlock.size(); i++)//Добавляем само сообщение
	{
		quint8 buf = MessageDataBlock[i];
		new_command->stream_ << buf;
	}
	new_command->setArg(arg);
	return std::static_pointer_cast<PkmtCommand>(new_command);
}

//int Pkmt::sendCommand(QString name, QVariantList parameters)
//{
//	QTime t;
//	t.start();
//
//	//waitForEvent(&can_send_command_, 5000, false);
//
//	if (t.elapsed())
//		qDebug("Time elapsed: %d ms", t.elapsed());
//
//	ResetEvent(can_send_command_);
//
//	if (!command_list_.contains(name))
//		throw std::exception("Несуществующая команда ПК-МТ");
//	QByteArray MessageDataBlock;
//	last_command_ = command_list_.value(name);
//	MessageDataBlock = makeDataBlock(name, parameters);
//	last_command_.message_stream_ << quint32(MessageDataBlock.size()); //Добавляем длину сообщения
//	last_command_.message_block_.append(MessageDataBlock);
//
//	/*switch(last_command_.kop_)
//	{
//	case 0x01:
//	case 0x02:
//	case 0x03:
//	case 0x04:
//	case 0x05:
//	case 0x06:
//	case 0x08:
//	case 0x09:
//	case 0x0A:
//	case 0x0D: break;
//	case 0x07: channels_data_sent_ = last_command_.message_block_.right(1 + parameters.size()*8);
//	break;
//	case 0x0B:
//	case 0x0C: break;
//	default: throw std::exception("Неверный код команды ПК-МТ");
//	break;
//	}*/
//
//	send();
//
//	return SUCCESS;
//}

QByteArray Pkmt::makeDataBlock(QString name, const QVariantList &parameters)
{
	quint8 command_kop = command_list_.value(name).kop_;
	QByteArray data_block;
	QDataStream stream(&data_block, QIODevice::WriteOnly);
	//stream.setByteOrder(QDataStream::LittleEndian);
	stream << quint8(command_kop);

	switch (command_kop)
	{
	case 0x01: addImssConf(stream, parameters);
		break;
	case 0x02: addChannelsConf(stream, parameters);
		break;
	case 0x03: makeComplexTestBlock(stream, parameters);
		break;
	case 0x04: makeStopComplexTestBlock(stream, parameters);
		break;
	case 0x07: makeTestLengthBlock(stream, parameters);
		break;
	case 0x08: makeSequenceTypeIDCKblock(stream, parameters);
		break;
	case 0x09: makeAttenuationIMSSblock(stream, parameters);
		break;
	case 0x0A: makeAttenuationBPRblock(stream, parameters);
		break;
	case 0x0B:
	case 0x0C: makeRefSignalBlock(stream, parameters);
		break;
	case 0x0E: makeBPRfrequencyBlock(stream, parameters);
		break;
	case 0x05:
	case 0x0D:
	case 0x06: break;
	default: throw std::exception("Неверный код команды ПК-МТ");
		break;
	}

	return data_block;
}

void Pkmt::addImssConf(QDataStream &stream, const QVariantList &parameters)
{
	quint8 mode = parameters[0].toUInt();
	stream << quint8(parameters[1].toUInt()) << quint8(parameters[0].toUInt());

	switch (mode)
	{
	case 0: quint8 chastota_prd_ar[3];
		makeFrequencyValueArray(parameters[2].toFloat(), chastota_prd_ar);
		stream << quint8(chastota_prd_ar[0]) << quint8(chastota_prd_ar[1]) << quint8(chastota_prd_ar[2]);
		stream << quint8(speed_gs_prd_.value(parameters[3].toFloat()));

		quint8 chastota_prm_ar[3];
		makeFrequencyValueArray(parameters[4].toFloat(), chastota_prm_ar);
		stream << quint8(chastota_prm_ar[0]) << quint8(chastota_prm_ar[1]) << quint8(chastota_prm_ar[2]);
		stream << quint8(speed_gs_prm_.value(parameters[5].toFloat()));
		break;

	case 1: stream << quint8(parameters[2].toUInt()) << quint8(recive_gs_speed_.value(parameters[3].toUInt()));
		stream << quint8(receive_mode_osb_.value(parameters[4].toString())) << quint8(clock_speed_shps_.value(parameters[5].toString()));
		stream << quint8(struct_shps_prm_.value(parameters[6].toString()) + key_shps_prm_.value(parameters[7].toString()));
		stream << quint8(0x00) << quint8(0x00) << quint8(0x00);
		break;

	case 2:
	case 3:	stream << quint64(0x0);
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
	for (int i = 0; i<parameters.size(); i++)
	{
		QVariantList channel = parameters[i].toList();
		quint8 channel_type_code = channel_type_.value(channel[0].toString());

		stream << quint8(channel_type_.value(channel[0].toString())) << quint8(channel[1].toUInt());

		//stream << quint8(channel_direction_.value(channel_type_.value(channel[0].toString())));
		//stream << quint8(signal_speed_.value(channel[2].toReal()));

		stream << quint8(channel[2].toUInt()) << quint8(channel[3].toUInt()) << quint8(channel[4].toUInt());

		// Для нескольких каналов тип сигнала может быть только "Непрерывный"
		/*if(channel_type_code == 0x05 || channel_type_code == 0x09 || (channel_type_code > 0x09 && channel_type_code < 0x0F))
		stream << quint8(0x00);
		else
		stream << quint8(signal_type_.value(channel[6].toString()));
		*/
	}
}

void Pkmt::addShosNumber(QDataStream &stream, const QVariantList &parameters)
{
	QString shos_number_str = QString::number(parameters[0].toUInt());
	quint8 shos_number_1 = shos_number_str.mid(2, 2).toUInt();
	quint8 shos_number_2 = shos_number_str.mid(0, 2).toUInt();
	stream << quint8(shos_number_1) << quint8(shos_number_2);

}

void Pkmt::makeComplexTestBlock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(parameters[1].toUInt()) << quint8(parameters[2].toUInt());
	stream << quint8(parameters[3].toUInt());
	QVariantList channels_list = parameters[4].toList();
	if (channels_list[0].toUInt() == 0)
	{
		quint8 byte = 0x00;
		stream << byte;
	}
	else
	{
		stream << quint8(channels_list.size());
		for (int i = 0; i < channels_list.size(); i++)
		{
			stream << quint8(channels_list[i].toUInt());
		}
	}
}

void Pkmt::makeStopComplexTestBlock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt());
}

void Pkmt::makeTestLengthBlock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(test_length_.value(parameters[1].toString()));
}

void Pkmt::makeSequenceTypeIDCKblock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(sequence_type_.value(parameters[1].toString()));
}

void Pkmt::makeAttenuationIMSSblock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(attenuation_value_.value(parameters[1].toDouble()));
}

void Pkmt::makeAttenuationBPRblock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(parameters[1].toUInt());
}

void Pkmt::makeRefSignalBlock(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(ref_signal_state_.value(parameters[1].toString()));
}

void Pkmt::makeBPRfrequencyBlock(QDataStream &stream, const QVariantList &parameters)
{
	stream.setByteOrder(QDataStream::LittleEndian);
	stream << quint32(parameters[0].toUInt());
}

void Pkmt::addFrequencyCheck(QDataStream &stream, const QVariantList &parameters)
{
	stream << quint8(parameters[0].toUInt()) << quint8(parameters[1].toUInt());
	stream << quint8(parameters[2].toUInt()) << quint8(parameters[3].toUInt()) << quint8(parameters[4].toUInt());
	//channels_data_sent_.append(last_command_.message_block_.left(8)); 
}

//int Pkmt::send()
//{
//	//last_command_.message_stream_.device()->seek(1);
//	//last_command_.message_stream_ << quint8(last_command_.message_block_.size()-3);			//видимо не нужно, разобраться
//
//	this->write(last_command_.message_block_);
//	QString buf;
//	for (int i = 0; i<last_command_.message_block_.size(); i++)
//		buf.append(QString::number(last_command_.message_block_[i], 16).toUpper());
//	return 0;
//}
/*
void Pkmt::connectionEstablished()
{
	KsusRack::connectionEstablished();
}
*/
//void Pkmt::receive()
//{
//	QDataStream socket_stream(this);
//	socket_stream.setVersion(QDataStream::Qt_4_3);
//	socket_stream.setByteOrder(QDataStream::LittleEndian);
//	//bool set_ready_read = false;
//	forever
//	{
//		if (report_message_length_ == 0)
//		{
//			if (bytesAvailable() < sizeof(quint32))
//				break;
//			socket_stream >> report_message_length_ >> report_kop_;
//		}
//		if (bytesAvailable() < (report_message_length_ - 1))
//		{
//			break;
//		}
//		
//		processReport(socket_stream);
//		report_message_length_ = 0;
//		KsusRack::receive();
//		SetEvent(can_send_command_);
//		/*
//		if (bytesAvailable() < 4) // нет более фиксированной длины донесения, подумать нужна ли подобная проверка. (без неё есть проблемы с приёмом, странно)
//			break;
//		socket_stream >> report_message_length_ >> report_kop_;
//		processReport(socket_stream);
//		*/
//	}
//	//if(report_check_ != NOT_READY)
//		
//}

//QString Pkmt::receive()
//{
//	QDataStream socket_stream(this);
//	socket_stream.setVersion(QDataStream::Qt_4_3);
//	socket_stream.setByteOrder(QDataStream::LittleEndian);
//	report_.clear();
//	report_stream_.device()->seek(0);
//
//	if (report_message_length_ == 0)
//	{
//		if (bytesAvailable() < sizeof(quint32))
//			return "no data";
//		socket_stream >> report_message_length_;
//	}
//	if (bytesAvailable() < report_message_length_)
//	{
//		return "no data";
//	}
//	report_ = this->read(report_message_length_);
//	report_message_length_ = 0;
//	return "report";
//}

QString Pkmt::receive()
{
	QDataStream socket_stream(this);
	socket_stream.setVersion(QDataStream::Qt_4_3);
	socket_stream.setByteOrder(QDataStream::LittleEndian);

	if(report_message_length_ == 0)
	{
		report_.clear();
		if(bytesAvailable() < sizeof(quint32))
			return "no data";
		socket_stream >> report_message_length_;
	}

	report_.append(this->readAll());

	if(report_.size() == report_message_length_)
	{
		report_message_length_ = 0;
		return "report";
	}
	else
		return "chunk";
}

int Pkmt::processReport(KsusRackCommand::Ptr command)
{
	report_stream_ >> report_kop_;
	if (report_kop_ == 0x0)
		report_check_ = ksus_rack_codes::success;
	else if (report_kop_ == 0x10)
	{
		toProtocol("Команда принята к исполнению, есть новое текстовое сообщение МЧ ПК-МТ");
		report_check_ = ksus_rack_codes::success; // Разобраться что делать с текстовым сообщением
	}
	else
	{
		switch (report_kop_)
		{
		case 0x01: toProtocol("Неверный формат команды ПК-МТ");
			break;
		case 0x02: toProtocol("Команда не может быть выполнена");
			break;
		default: break;
		}
		report_check_ = ksus_rack_codes::error;
	}
	
	switch (command_list_.value(command->getName()).kop_)
	{
	/*
	case 0x04: 
		if (report_kop_ == 0x02)
		{
			message_list_.append("Очередь текстовых сообщений пуста");
			break;
		}
		else
		{
			processTextMessage(socket_stream);
			break;
		}
	*/
	case 0x05: 
		if (report_kop_ == 0x03)
		{
			report_check_ = ksus_rack_codes::error;
			toProtocol("Ошибка получения данных ПИ8 из ПК-МТ");
			throw std::exception("Ошибка получения данных ПИ8 из ПК-МТ");
			stopPTimer();
			break;
		}
		else
		{
			processPI8data(report_stream_);
			break;
		}
	case 0x06: 
		if (report_kop_ == 0x02)
		{
			toProtocol("Ошибка получения состояния ПК-МТ");
			break;
		}
		else
		{
			processPKMTstate(report_stream_);
			break;
		}
		/*
		case 0x03: processConnectionCheck();
		break;
		case 0x04: processImssConfiguration(socket_stream);
		break;
		case 0x05: processChannelsData(socket_stream);
		break;
		case 0x09: processCommunicationQuality(socket_stream);
		break;
		*/
	default: break;
	}
	return report_check_;
}

void Pkmt::processPI8data(QDataStream &socket_stream)
{
	//qDebug() << this->bytesAvailable();
	quint16 pi8_length;
	last_PI8_data_.clear();
	socket_stream >> pi8_length;		
	last_PI8_data_.append(report_.mid(3, -1));
	report_check_ = ksus_rack_codes::success;

	QFile file_pi8(PI8_full_file_name_);
	if (PI8_write_mode_ && PI8_write_counter_)
	{
		if (!file_pi8.open(QIODevice::WriteOnly))
		{
			toProtocol("Ошибка открытия файла для данных ПИ8");
			throw std::exception("Ошибка открытия файла для данных ПИ8");
		}
	}
	else
	{
		if (!file_pi8.open(QIODevice::Append))
		{
			toProtocol("Ошибка открытия файла для данных ПИ8");
			throw std::exception("Ошибка открытия файла для данных ПИ8");
		}
	}
	
	file_pi8.write(last_PI8_data_);
	file_pi8.close();
	PI8_write_counter_ = false;
	emit newPI8data(last_PI8_data_);
}

//void Pkmt::processConnectionCheck()
//{
//	if (report_kop_ == 0x10)
//		report_check_ = SUCCESS;
//	else
//		report_check_ = LOGIC_ERROR;
//}

//void Pkmt::processImssConfiguration(QDataStream &socket_stream)
//{
//	bool check_flag = true;
//	for (int i = 0; i<3; i++)
//	{
//		if (bytesAvailable() >= 11)
//			imss_[i].received_ = this->read(11);
//		else
//			throw std::exception("Ошибка при получении донесения о режимах ИМСС - недостаточно байт");
//		if (!imss_[i].etalon_.isEmpty())
//		{
//			imss_[i].result = (imss_[i].etalon_ == imss_[i].received_ ? true : false);
//			check_flag &= imss_[i].result;
//		}
//	}
//	report_check_ = check_flag ? SUCCESS : LOGIC_ERROR;
//	// Выкидываем остаток донесения
//	//this->readAll();
//}

//void Pkmt::processChannelsData(QDataStream &socket_stream)
//{
//	channels_data_received_ = Channels_state_;
//	if (channels_data_received_ == channels_data_sent_)
//		report_check_ = SUCCESS;
//	else
//		report_check_ = DRIVER_ERROR;
//}

//void Pkmt::processCommunicationQuality(QDataStream &socket_stream)
//{
//	QString error_number_str;
//
//	quint8 buf;
//
//	for (int i = 0; i<5; i++)
//	{
//		socket_stream >> buf;
//		if (buf)
//			error_number_str.prepend(QString::number(buf, 16));
//	}
//
//	error_number_ = error_number_str.toUInt();
//
//	report_check_ = SUCCESS;
//}

//void Pkmt::processTextMessage(QDataStream &socket_stream)
//{
//	quint16 message_size;
//	socket_stream >> message_size;
//	if (message_size < 4)
//		throw std::exception("Ошибка при получении текстового сообщения ПК-МТ - размер сообщения слишком мал");
//
//	last_text_message_ = this->read(message_size);
//
//	report_check_ = SUCCESS;
//
//	/*
//	quint8 message_size;
//	socket_stream >> message_size;
//	if(!message_size)
//	throw std::exception("Ошибка при получении текстового сообщения ПК-МТ - размер сообщения 0 байт");
//
//	last_text_message_ = this->read(message_size - 2);
//	frequency_check_result_.clear();
//
//	if(last_text_message_[0] != '0')
//	{
//	message_list_.append("Ошибка при проверке частотной линейки");
//	//QChar key = QChar(last_text_message_[0]);
//	//message_list_.append(errors_list_.value(key));
//	report_check_ = DRIVER_ERROR;
//	return;
//	}
//
//	last_text_message_.remove(0, 1);
//	foreach(QString buf, last_text_message_.split(";", QString::SkipEmptyParts))
//	frequency_check_result_.append(buf.toUInt());
//
//	report_check_ = SUCCESS;
//	*/
//}

void Pkmt::processPKMTstate(QDataStream &socket_stream)
{
	last_PKMT_state_.clear();
	last_PKMT_state_.append(report_.mid(1, -1));
	/*
	ARM_state_ = last_PKMT_state_.mid(0, 9);
	Ref_Signal_state_ = last_PKMT_state_.mid(8, 4);
	IMSS_1_mode_ = last_PKMT_state_.mid(12, 10);
	IMSS_2_mode_ = last_PKMT_state_.mid(22, 10);
	IMSS_3_mode_ = last_PKMT_state_.mid(32, 10);
	IMSS_1_state_ = last_PKMT_state_.mid(42, 22);
	IMSS_2_state_ = last_PKMT_state_.mid(64, 22);
	IMSS_3_state_ = last_PKMT_state_.mid(86, 22);
	Channels_state_ = last_PKMT_state_.mid(108);
	*/
	report_check_ = ksus_rack_codes::success;
}

//int Pkmt::getReport(int waiting_time_max)
//{
//	if (waitForEvent(&ready_read_event_, waiting_time_max))
//		return DRIVER_ERROR;
//	else
//		return report_check_;
//}

//int Pkmt::checkImssConfiguration(const QVariantList &parameters, quint8 mode, int waiting_time)
//{
//	DWORD time = waiting_time * 1000;
//
//	int res = 0;
//	QByteArray etalon;
//	QList <QByteArray> recieved_mode;
//	QList <QByteArray> recieved_state;
//	if (mode == 0x02) // режим "контроль"
//	{
//		Sleep(time);
//		sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
//		getReport();
//		recieved_mode.insert(0, IMSS_1_mode_.mid(0, 2));
//		recieved_mode.insert(1, IMSS_2_mode_.mid(0, 2));
//		recieved_mode.insert(2, IMSS_3_mode_.mid(0, 2));
//		for (int i = 0; i < parameters.size(); i++)
//		{
//			etalon.append(parameters[i].toUInt());
//			etalon.append(0x02);
//			if (etalon != recieved_mode[i])
//				res = LOGIC_ERROR;
//		}
//		return res;
//	}
//
//	if (mode == 0x03) // режим "не ипользуется"
//	{
//		Sleep(time);
//		sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
//		getReport();
//		recieved_mode.insert(0, IMSS_1_mode_.mid(0, 2));
//		recieved_mode.insert(1, IMSS_2_mode_.mid(0, 2));
//		recieved_mode.insert(2, IMSS_3_mode_.mid(0, 2));
//		for (int i = 0; i < parameters.size(); i++)
//		{
//			etalon.append(parameters[i].toUInt());
//			etalon.append(0x03);
//			if (etalon != recieved_mode[i])
//				res = LOGIC_ERROR;
//		}
//		return res;
//	}
//
//	if (mode == 0x00 || mode == 0x01)
//	{
//		sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
//		getReport();
//		recieved_mode.insert(0, IMSS_1_mode_);
//		recieved_mode.insert(1, IMSS_2_mode_);
//		recieved_mode.insert(2, IMSS_3_mode_);
//		recieved_state.insert(0, IMSS_1_state_);
//		recieved_state.insert(1, IMSS_2_state_);
//		recieved_state.insert(2, IMSS_3_state_);
//
//		for (int i = 0; i<parameters.size(); i++)
//		{
//			QVariantList list = parameters[i].toList();
//			list.insert(1, mode);
//			if (mode == 0x00)
//			{
//				list[2] = list[2].toInt() + freq_table_.value("f2");
//				list[4] = list[4].toInt() + freq_table_.value("f1");
//			}
//			etalon = makeDataBlock("Загрузить режимы ИМСС", list);
//			res = (etalon == recieved_mode[i].mid(1) ? SUCCESS : LOGIC_ERROR);
//			if (res)
//				break;
//			QDataStream state_stream(&recieved_state[i], QIODevice::ReadOnly);
//			state_stream.setVersion(QDataStream::Qt_4_3);
//			state_stream.setByteOrder(QDataStream::LittleEndian);
//			state_stream.device()->seek(20);
//			quint16 sync_time;
//			state_stream >> sync_time;
//			if (sync_time < 30)
//			{
//				res = LOGIC_ERROR;
//				break;
//			}
//			else
//			{
//				res = SUCCESS;
//				break;
//			}
//		}
//	}
//
//	return res;
//
//	/*
//	for (int i = 0; i<parameters.size(); i++)
//	{
//	int imss_number = parameters[i].toList().at(0).toUInt();
//	imss_[imss_number - 1].etalon_ = makeDataBlock("Загрузить режимы ИМСС", parameters[i].toList()).right(11);
//	}
//
//	int res = LOGIC_ERROR;
//	int count = waiting_time_max / 5;
//	int success_count = 0;
//
//	if (once || (!count))
//	{
//	sendCommand("Передать информацию о режимах ИМСС");
//	res = getReport();
//	}
//	else
//	{
//	while ((--count >= 0) && (success_count != 3))
//	{
//	Sleep(5000);
//	sendCommand("Передать информацию о режимах ИМСС");
//	res = getReport();
//	res ? success_count = 0 : success_count++;
//	}
//	}
//
//	for (int i = 0; i<3; i++)
//	{
//	if ((!imss_[i].etalon_.isEmpty()) && (!imss_[i].result))
//	message_list_.append(QString("Ошибка при настройке ИМСС №%1").arg(i + 1));
//	}
//
//	clearImssConf();
//	return res;
//	*/
//}

/*
int checkChannelsConfiguration(QVariantList const &parameters, int waiting_time)
{
DWORD time = waiting_time * 1000;
Sleep(time);
int res = 0;
QByteArray etalon;
QList <QByteArray> recieved;

}*/

//int Pkmt::checkFrequencyBar(int waiting_time_max)
//{
//	int res = LOGIC_ERROR;
//	int count = waiting_time_max / 5;
//	while ((--count > 0) && (res == LOGIC_ERROR))
//	{
//		Sleep(5000);
//		sendCommand("Проверить связь");
//		res = getReport();
//	}
//	if (res)
//		return res;
//	else {
//		sendCommand("Получить от ПК-МТ текстовое сообщение");
//		return getReport();
//	}
//}

//void Pkmt::clearImssConf()
//{
//	for (int i = 0; i<3; i++)
//	{
//		imss_[i].etalon_.clear();
//		imss_[i].result = false;
//	}
//}

void Pkmt::getPI8Data()
{
	//int res;
	sendCommand("Получить данные ПИ8", false); //при вызове из потока стойки false
	//if (res)
	//{
	//	toProtocol("Ошибка получения данных ПИ8 из ПК-МТ");
	//	stopPTimer();
	//	//throw std::exception("Ошибка получения данных ПИ8 из ПК-МТ");
	//}
	//else
	//{
		/*QFile file_pi8(PI8_full_file_name_);
		if (!file_pi8.open(QIODevice::Append))
		{
			toProtocol("Ошибка открытия файла для данных ПИ8");
			throw std::exception("Ошибка открытия файла для данных ПИ8");
		}
		file_pi8.write(last_PI8_data_);
		file_pi8.close();

		emit newPI8data(last_PI8_data_);*/
	/*}*/
}