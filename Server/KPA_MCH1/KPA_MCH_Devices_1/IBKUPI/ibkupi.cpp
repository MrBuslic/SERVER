// ibkupi.cpp - реализация функций класса Ibkupi

#include "ibkupi.h"

#include <QMessageBox>
#include <QtCore>


Ibkupi::Ibkupi(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("ИБКУПИ", ip, port, parent),
	mko_line_(0),
	ibkupi_state_(0),
	report_check_(ksus_rack_codes::error),
	incoming_report_size_(0),
	sent_baloi_message_(0x0000),
	expected_baloi_message_(0x0000),
	baloi_rns_(0),
	msg_timer_(this)
{
	report_stream_.setByteOrder(QDataStream::LittleEndian);
	os_[0] = 0;
	os_[1] = 0;

	createReportList();
	createReportListReverse();
	IbkupiCommand::report_list_ = report_list_;
	createCommandList();
	createBaloiMaps();
	createRelayCommandList();
	createIbkupiParametersList();
	createParametersLists();
	get_message_to_baloi();
	get_message_from_baloi();

	msg_timer_.setInterval(500);
	connect(this, SIGNAL(commands(QObject *)), this, SLOT(msgCheck(QObject *)));

	connect(this, SIGNAL(startTimer()), &msg_timer_, SLOT(start()));
	connect(this, SIGNAL(stopTimer()), &msg_timer_, SLOT(stop()));
	connect(&msg_timer_, SIGNAL(timeout()), this, SLOT(msg_ping()));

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

void Ibkupi::createCommandList()
{
	QString name;
	IbkupiCommand temp;
	description first_report_discr;
	first_report_discr.report_kop_ = 0xA1;
	first_report_discr.max_wait_time_ = 30000;
	first_report_discr.check_data_ = 0;
	QList<description> tmp_description_list_1;
	tmp_description_list_1.append(first_report_discr);
	
	name = "Привести в исходное состояние";
	temp = IbkupiCommand(0, name, 0x01, QVariantList(), 0x00000001);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);
	
	name = "Сообщить текущее состояние";
	temp = IbkupiCommand(0, name, 0x02, QVariantList());
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Подключить канал МКО";
	temp = IbkupiCommand(0, name, 0x10, QVariantList(), 0x00000120);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Отключить канал МКО";
	temp = IbkupiCommand(0, name, 0x11, QVariantList(), 0x00000020, 0x00000100);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Передать сообщение по МКО";
	temp = IbkupiCommand(0, name, 0x12, QVariantList(), 0x80000020);
	description second_report_diskr;
	second_report_diskr.report_kop_ = 0xB0;
	second_report_diskr.max_wait_time_ = 30000;
	tmp_description_list_1.append(second_report_diskr);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	tmp_description_list_1.removeAt(1);
	command_types_[2].append(name);
	/*
	command_list_.insert("Передать сообщение по МКО из заданного файла", IbkupiCommand(0x13, "Выдано сообщение МКО", 0x00000220));
	command_list_.insert("Передать пакет сообщений по МКО", IbkupiCommand(0x14, "Выдан пакет сообщений МКО", 0x00000210));
	command_list_.insert("Передать пакет сообщений по МКО из заданного файл", IbkupiCommand(0x15, "Выдан пакет сообщений МКО", 0x00000210));
	*/
	name = "Выполнить релейную команду";
	temp = IbkupiCommand(0, name, 0x20, QVariantList(), 0x00000410);
	second_report_diskr.report_kop_ = 0xA2;
	tmp_description_list_1.append(second_report_diskr);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	tmp_description_list_1.removeAt(1);
	command_types_[0].append(name);

	name = "Начать выдачу секундных меток";
	temp = IbkupiCommand(0, name, 0x30, QVariantList(), 0x00000820);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Остановить выдачу секундных меток";
	temp = IbkupiCommand(0, name, 0x31, QVariantList(), 0x00000020, 0x00000800);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Начать приём Запрос 13";
	temp = IbkupiCommand(0, name, 0x32, QVariantList(), 0x00000020);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Остановить приём Запрос 13";
	temp = IbkupiCommand(0, name, 0x33, QVariantList(), 0x00000020, 0x00021000);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);
	
	name = "Загрузить данные ПИ8";
	temp = IbkupiCommand(0, name, 0x40, QVariantList(), 0x80000020);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[3].append(name);
	
	name = "Начать передачу ПИ8";
	temp = IbkupiCommand(0, name, 0x41, QVariantList(), 0x00000020);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Остановить передачу ПИ8";
	temp = IbkupiCommand(0, name, 0x42, QVariantList(), 0x00000020);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Состояние передачи ПИ8";
	temp = IbkupiCommand(0, name, 0x02, QVariantList(), 0x00000020, 0x00002000);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp); //sucsess когда ПИ8 откл
	command_types_[0].append(name);

	name = "Передать сообщение в БАЛОИ";
	temp = IbkupiCommand(0, name, 0x53, QVariantList(), 0x00011000);
	second_report_diskr.report_kop_ = 0xB2;
	tmp_description_list_1.append(second_report_diskr);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	tmp_description_list_1.removeAt(1);
	command_types_[1].append(name);

	name = "Обслуживание сигнала Запрос 13";
	temp = IbkupiCommand(0, name, 0x53, QVariantList(), 0x00001020);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[1].append(name);

	name = "Циклический опрос МКО";
	temp = IbkupiCommand(0, name, 0x53, QVariantList(), 0x00080100);
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);

	name = "Сообщить значение хранимого параметра";
	temp = IbkupiCommand(0, name, 0x54, QVariantList());
	tmp_description_list_1[0].report_kop_ = 0xB4;
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[0].append(name);
	
	name = "Установить значение хранимого параметра";
	temp = IbkupiCommand(0, name, 0x55, QVariantList(), 0x00000020);
	tmp_description_list_1[0].report_kop_ = 0xA1;
	temp.set_report_descripsion(tmp_description_list_1);
	command_list_.insert(name, temp);
	command_types_[4].append(name);

	//command_list_.insert("Установить значение хранимого параметра из файла", IbkupiCommand(0x56, "Состояние ИБКУПИ", 0x00000020));
}

void Ibkupi::createReportList()
{
	report_list_.insert("Состояние ИБКУПИ", 0xA1);
	report_list_.insert("Выдана релейная команда", 0xA2);
	report_list_.insert("Выдано сообщение МКО", 0xB0);
	report_list_.insert("Выдан пакет сообщений МКО", 0xB1);
	report_list_.insert("Квитанция БАЛОИ", 0xB2);
	report_list_.insert("Сообщение БАЛОИ", 0xB3);
	report_list_.insert("Значение параметра", 0xB4);
}

void Ibkupi::createReportListReverse()
{
	report_list_reverse_.insert(0xA1, "Состояние ИБКУПИ");
	report_list_reverse_.insert(0xA2, "Выдана релейная команда");
	report_list_reverse_.insert(0xB0, "Выдано сообщение МКО");
	report_list_reverse_.insert(0xB1, "Выдан пакет сообщений МКО");
	report_list_reverse_.insert(0xB2, "Квитанция БАЛОИ");
	report_list_reverse_.insert(0xB3, "Сообщение БАЛОИ");
	report_list_reverse_.insert(0xB4, "Значение параметра");
}

void Ibkupi::createBaloiMaps()
{
	message_to_baloi_list_.insert("Код СЕВ", 0x17C6);
	message_to_baloi_list_.insert("Предыдущее состояние изделя 15Э1827", 0x11C0);
	message_to_baloi_list_.insert("АОС исправна", 0x4796);
	message_to_baloi_list_.insert("Синхронизация с АОС установлена", 0x71B1);
	message_to_baloi_list_.insert("Синхронизация с АОС не установлена", 0x72B2);
	message_to_baloi_list_.insert("Квитанция на КПИ", 0x3CDD);
	message_to_baloi_list_.insert("Установить конфигурацию изделия 15Э1827", 0x12C3);
	message_to_baloi_list_.insert("Контроль изделия 15Э1827", 0x18C9);
	message_to_baloi_list_.insert("Канал 9,6 МТ к изделию 15Э1827 подключен", 0x77B7);
	message_to_baloi_list_.insert("Канал 9,6 МТ от изделия 15Э1827 отключен", 0x78B8);
	message_to_baloi_list_.insert("ИБЦ1", 0x1ECF);
	message_to_baloi_list_.insert("ИБЦ2", 0x22A3);
	message_to_baloi_list_.insert("Завершение работы", 0x3FDE);
	message_to_baloi_list_.insert("НСВ БПА АТ", 0x4293);
	message_to_baloi_list_.insert("САА установлена (2)", 0x27A6);
	message_to_baloi_list_.insert("САА установлена (3)", 0x28A9);
	message_to_baloi_list_.insert("САА не установлена", 0x2BAA);
	message_to_baloi_list_.insert("КОД ДБ", 0x2EAF);
	message_to_baloi_list_.insert("ДН установлена", 0x2DAC);
	message_to_baloi_list_.insert("Отказ БУФАР", 0x35D4);
	message_to_baloi_list_.insert("Готов к работе с БПА АТ", 0x36D7);
	message_to_baloi_list_.insert("Норма раскачки УТ", 0x30D1);
	message_to_baloi_list_.insert("Отказ раскачки УТ", 0x33D2);
	message_to_baloi_list_.insert("БПА АТ выключена", 0x4B9A);
	message_to_baloi_list_.insert("Продолжительность ожидания ресурса СЭС", 0x14C5);
	message_to_baloi_list_.insert("Отключить контроль интервалов", 0x6FEE);
	message_to_baloi_list_.insert("Включить контроль интервалов", 0x6CED);

	message_from_baloi_list_.insert("БВМ включена", 0xC011);
	message_from_baloi_list_.insert("Выдать код СЕВ", 0xC312);
	message_from_baloi_list_.insert("Состояние изделия 14З735", 0xA524);
	message_from_baloi_list_.insert("Запрос предыдущего состояния изделия 15Э1827", 0xC514);
	message_from_baloi_list_.insert("Запрос состояния АОС", 0xA021);
	message_from_baloi_list_.insert("Нет синхронизации с АОС", 0xCC1D);
	message_from_baloi_list_.insert("Запрос установки синхронизации с АОС", 0xB474);
	message_from_baloi_list_.insert("Текущее состояние изделия 15Э1827", 0xC918);
	message_from_baloi_list_.insert("Неисправна АПД МТ", 0xA627);
	message_from_baloi_list_.insert("Неисправна АПД Ат", 0xA928);
	message_from_baloi_list_.insert("Массив диагностической информации БВМ", 0x8D5C);
	message_from_baloi_list_.insert("Массив контрольной информации БВМ", 0xCF1E);
	message_from_baloi_list_.insert("КПИ", 0x8756);
	message_from_baloi_list_.insert("Новая конфигурация изделия 15Э1827 установлена", 0xC617);
	message_from_baloi_list_.insert("Новая конфигурация изделия 15Э1827 отвергнута", 0xCA1B);
	message_from_baloi_list_.insert("Контроль изделия 15Э1827 запрещен", 0xE160);
	message_from_baloi_list_.insert("Подключить канал 9,6 МТ к изделию 15Э1827", 0xB171);
	message_from_baloi_list_.insert("Отключить канал 9,6 МТ от изделия 15Э1827", 0xB272);
	message_from_baloi_list_.insert("Завершение работы проведено", 0x8B5A);
	message_from_baloi_list_.insert("НСВ подтверждено", 0xAA2B);
	message_from_baloi_list_.insert("НСВ не подтверждено", 0xAC2D);
	message_from_baloi_list_.insert("Нет обслуживания ИОК", 0xAF2E);
	message_from_baloi_list_.insert("Вкл. БПА АТ (2)", 0xD233);
	message_from_baloi_list_.insert("Вкл. БПА АТ (3)", 0xD435);
	message_from_baloi_list_.insert("НРО", 0xD736);
	message_from_baloi_list_.insert("Код Fск", 0xD839);
	message_from_baloi_list_.insert("Запрос кода ДБ", 0x9041);
	message_from_baloi_list_.insert("Ввести ДН", 0xDB3A);
	message_from_baloi_list_.insert("Включить ЛПЧ", 0xDE3F);
	message_from_baloi_list_.insert("Передача закончена", 0x9647);
	message_from_baloi_list_.insert("Выключить БПА АТ", 0xDD3C);
	message_from_baloi_list_.insert("Нет обмена информацией", 0x8455);
	message_from_baloi_list_.insert("Отказ БФС", 0x9948);
	message_from_baloi_list_.insert("Сменить конф. БФС", 0x9342);
	message_from_baloi_list_.insert("Сбой", 0x9A4B);
	message_from_baloi_list_.insert("Аппаратура АТ авария", 0x9C4D);
	message_from_baloi_list_.insert("Нет ответа на запрос", 0xD130);
	message_from_baloi_list_.insert("Выдать продолжительность ожидания ресурса ресурса СЭС", 0xA322);
	message_from_baloi_list_.insert("Контроль интервалов отключен", 0xE766);
	message_from_baloi_list_.insert("Контроль интервалов включен", 0xE465);

	baloi_requests_.append("Выдать код СЕВ");
	baloi_requests_.append("Запрос предыдущего состояния изделия 15Э1827");
	baloi_requests_.append("Запрос состояния АОС");
	baloi_requests_.append("Запрос кода ДБ");
}

QList<int> Ibkupi::get_message_to_baloi()
{
	QList<int> message_to_baloi_;
	message_to_baloi_.append(0x17C6);
	message_to_baloi_.append(0x11C0);
	message_to_baloi_.append(0x4796);
	message_to_baloi_.append(0x71B1);
	message_to_baloi_.append(0x72B2);
	message_to_baloi_.append(0x3CDD);
	message_to_baloi_.append(0x12C3);
	message_to_baloi_.append(0x18C9);
	message_to_baloi_.append(0x77B7);
	message_to_baloi_.append(0x78B8);
	message_to_baloi_.append(0x1ECF);
	message_to_baloi_.append(0x22A3);
	message_to_baloi_.append(0x3FDE);
	message_to_baloi_.append(0x4293);
	message_to_baloi_.append(0x27A6);
	message_to_baloi_.append(0x28A9);
	message_to_baloi_.append(0x2BAA);
	message_to_baloi_.append(0x2EAF);
	message_to_baloi_.append(0x2DAC);
	message_to_baloi_.append(0x35D4);
	message_to_baloi_.append(0x36D7);
	message_to_baloi_.append(0x30D1);
	message_to_baloi_.append(0x33D2);
	message_to_baloi_.append(0x4B9A);
	message_to_baloi_.append(0x14C5);
	message_to_baloi_.append(0x6FEE);
	message_to_baloi_.append(0x6CED);
	return message_to_baloi_;
}

QList<int> Ibkupi::get_message_from_baloi()
{
	QList<int> message_from_baloi_;
	message_from_baloi_.append(0xC011);
	message_from_baloi_.append(0xC312);
	message_from_baloi_.append(0xA524);
	message_from_baloi_.append(0xC514);
	message_from_baloi_.append(0xA021);
	message_from_baloi_.append(0xCC1D);
	message_from_baloi_.append(0xB474);
	message_from_baloi_.append(0xC918);
	message_from_baloi_.append(0xA627);
	message_from_baloi_.append(0xA928);
	message_from_baloi_.append(0x8D5C);
	message_from_baloi_.append(0xCF1E);
	message_from_baloi_.append(0x8756);
	message_from_baloi_.append(0xC617);
	message_from_baloi_.append(0xCA1B);
	message_from_baloi_.append(0xE160);
	message_from_baloi_.append(0xB171);
	message_from_baloi_.append(0xB272);
	message_from_baloi_.append(0x8B5A);
	message_from_baloi_.append(0xAA2B);
	message_from_baloi_.append(0xAC2D);
	message_from_baloi_.append(0xAF2E);
	message_from_baloi_.append(0xD233);
	message_from_baloi_.append(0xD435);
	message_from_baloi_.append(0xD736);
	message_from_baloi_.append(0xD839);
	message_from_baloi_.append(0x9041);
	message_from_baloi_.append(0xDB3A);
	message_from_baloi_.append(0xDE3F);
	message_from_baloi_.append(0x9647);
	message_from_baloi_.append(0xDD3C);
	message_from_baloi_.append(0x8455);
	message_from_baloi_.append(0x9948);
	message_from_baloi_.append(0x9342);
	message_from_baloi_.append(0x9A4B);
	message_from_baloi_.append(0x9C4D);
	message_from_baloi_.append(0xD130);
	message_from_baloi_.append(0xA322);
	message_from_baloi_.append(0xE766);
	message_from_baloi_.append(0xE465);
	return message_from_baloi_;
}

void Ibkupi::createRelayCommandList()
{
	relay_command_list_.insert("Включить БАЛОИ", 0x00); 
	relay_command_list_.insert("Отключить БАЛОИ", 0x01); 
	relay_command_list_.insert("Включить БАУ1", 0x02); 
	relay_command_list_.insert("Отключить БАУ1", 0x03); 
	relay_command_list_.insert("Включить БАУ2", 0x04); 
	relay_command_list_.insert("Отключить БАУ2", 0x05); 
	relay_command_list_.insert("Включить БАУ3", 0x06); 
	relay_command_list_.insert("Отключить БАУ3", 0x07); 
	/*
	relay_command_list_.insert("Включить БВМ А", 0x0E); 
	relay_command_list_.insert("Отключить БВМ А", 0x0F); 
	relay_command_list_.insert("Включить БВМ В", 0x10); 
	relay_command_list_.insert("Отключить БВМ В", 0x11); 
	relay_command_list_.insert("Включить БВМ С", 0x12); 
	relay_command_list_.insert("Отключить БВМ С", 0x13); 
	*/
	relay_command_list_.insert("Отключить БВМ АВС", 0x0F);
	relay_command_list_.insert("Включить БВМ АВ", 0x10);
	relay_command_list_.insert("Включить БВМ ВС", 0x11);
	relay_command_list_.insert("Включить БВМ АС", 0x12);
	relay_command_list_.insert("Включить БВМ АВС", 0x13);
}

void Ibkupi::createIbkupiParametersList()
{
	ibkupi_parameters_list_.insert(104, QList<quint16>());
	ibkupi_parameters_list_.insert(105, QList<quint16>());
}

void Ibkupi::createParametersLists()
{
	mko_line_list_.insert("О", 0);
	mko_line_list_.insert("Р", 1);

	relay_channel_list_.insert("ОР", 0);
	relay_channel_list_.insert("О", 1);
	relay_channel_list_.insert("Р", 2);

	sec_marks_channel_list_.insert("ОР", 0);
	sec_marks_channel_list_.insert("О", 1);
	sec_marks_channel_list_.insert("Р", 2);

	request13_channel_list_.insert("О", 1);
	request13_channel_list_.insert("Р", 2);

	answer_word_flags_.insert(0x400, "Ошибка в сообщении");
	answer_word_flags_.insert(0x200, "Передача ОС");
	answer_word_flags_.insert(0x100, "Запрос на обслуживание");
	answer_word_flags_.insert(0x10, "Принята групповая команда");
	answer_word_flags_.insert(0x8, "Абонент занят");
	answer_word_flags_.insert(0x4, "Неисправность абонента");
	answer_word_flags_.insert(0x2, "Принято управление интерфейсом");
	answer_word_flags_.insert(0x1, "Неисправность ОУ");

	f4commands_.insert("ИСХ", 8);
	f4commands_.insert("БЛКПРД", 4);
	f4commands_.insert("РБЛКПРД", 5);
	f4commands_.insert("ПОС", 2);
	f4commands_.insert("КШ",0);
	f4commands_.insert("САМОКОНТР", 3);

	temp_sens_sd_list_.insert("ВИП_БАУ", 11);
	temp_sens_sd_list_.insert("ЛБВ1", 12);
	temp_sens_sd_list_.insert("ЛБВ2", 12);
	temp_sens_sd_list_.insert("ЛБВ3", 13);
	temp_sens_sd_list_.insert("БАЛОИ", 13);
	
	temp_sens_byte_list_.insert("ВИП_БАУ", 1);
	temp_sens_byte_list_.insert("ЛБВ1", 1);
	temp_sens_byte_list_.insert("ЛБВ2", 2);
	temp_sens_byte_list_.insert("ЛБВ3", 1);
	temp_sens_byte_list_.insert("БАЛОИ", 2);
}

QString Ibkupi::receive()
{
	QDataStream socket_stream(this);
	socket_stream.setByteOrder(QDataStream::LittleEndian);
	socket_stream.setVersion(QDataStream::Qt_4_3);
	report_.clear();
	report_stream_.device()->seek(0);

	if(incoming_report_size_ == 0)
	{
		if(bytesAvailable() < sizeof(quint16))
			return "no data";
		socket_stream >> incoming_report_size_;
	}
	if(bytesAvailable() < incoming_report_size_)
	{
		return "no data";
	}
	report_ = this->read(incoming_report_size_);
	incoming_report_size_ = 0;
	if(report_.at(0) == ((char) 0xB3))
		return "message";
	else
		return "report";
}

int Ibkupi::processReport(KsusRackCommand * command)
{
	quint8 report_kop;
	report_stream_ >> report_kop;

	last_command_ = static_cast<IbkupiCommand *>(command);

	QList<description> reports = last_command_->getReportsDescription();
	description current_report = reports[last_command_->getStatus() - 1];
	if (report_kop != current_report.report_kop_)
	{
		toProtocol("Получено неверное донесение ИБКУПИ:");
		toProtocol(QString("Ожидалось - %1").arg(report_list_.key(current_report.report_kop_)));
		toProtocol(QString("Получено - %1").arg(report_list_.key(report_kop)));
		report_.clear();
		return ksus_rack_codes::error;
	}

	switch (report_kop)
	{
	case 0xA1: processIbkupiState(report_stream_);
		break;
	case 0xA2: processRelayCommandSent(report_stream_);
		break;
	case 0xB0: processMkoMessageSent(report_stream_, current_report.check_data_, current_report.check_data_);
		break;
	case 0xB1: processMkoMessagePaketSent(report_stream_);
		break;
	case 0xB2: processBaloiTicket(report_stream_);
		break;
	//case 0xB3: processBaloiMessage(report_stream_);
	//	break;
	case 0xB4: processParameterValue(report_stream_, last_command_->getArg()[2].toUInt());
		break;
	}
	
	if(report_check_ == ksus_rack_codes::success) // если текущее донесение успешно обработано и ждём ещё донесений, меняем статус
		if(last_command_->getReportsDescription().size() > last_command_->getStatus())
			return (last_command_->getStatus() + 1);
	return report_check_;
}

void Ibkupi::processIbkupiState(QDataStream &message_stream)
{
	message_stream >> ibkupi_state_;

	//IbkupiCommand * last_command_ = static_cast<IbkupiCommand *>(this->getCommandQueue().head());
	if (last_command_->getCheckField1() && check_field(last_command_->getCheckField1(), ibkupi_state_, true))
		if (last_command_->getCheckField2())
				if (check_field(last_command_->getCheckField2(), ibkupi_state_, false))
					report_check_ = ksus_rack_codes::success;
				else 
					report_check_ = ksus_rack_codes::error;
		else 
			report_check_ = ksus_rack_codes::success;
	else
		report_check_ = ksus_rack_codes::error;
}


void Ibkupi::processRelayCommandSent(QDataStream &message_stream)
{
	quint8 check;
	message_stream >> check;
	report_check_ = (check ? ksus_rack_codes::error : success);
}

void Ibkupi::processMkoMessageSent(QDataStream &message_stream, quint16 expected_command_word, quint8 index)
{
	quint16 command_word_sent;
	quint16 answer_word;
	message_stream >> command_word_sent >> answer_word;
	os_[index] = answer_word;

	if(command_word_sent != expected_command_word)
	{
		toProtocol("Отправленное КС не совпадает с заданным");
		toProtocol(QString("Заданное КС: 0x%1").arg(expected_command_word, 4, 16, QChar('0')));
		toProtocol(QString("Отправленное КС: 0x%1").arg(command_word_sent, 4, 16, QChar('0')));
		report_check_ = ksus_rack_codes::error;
	}
	else if(answer_word == 0xFFFF || answer_word == 0x0000) {
		toProtocol("Нет ОС");
		report_check_ = ksus_rack_codes::error;
	}
	else if(answer_word >> 11 != expected_command_word >> 11)
	{
		toProtocol("Поле адреса ОС не совпадает с полем адреса КС:");
		toProtocol(QString("Поле адреса КС: 0x%1").arg((expected_command_word >> 11), 4, 16, QChar('0')));
		toProtocol(QString("Поле адреса ОС: 0x%1").arg((answer_word >> 11), 4, 16, QChar('0')));
		report_check_ = ksus_rack_codes::error;
	}
	else if((quint16) (answer_word << 5))
	{
		toProtocol(QString("Получено ОС: 0x%1").arg(answer_word, 4, 16, QChar('0')));
		toProtocol("В ОС установлены признаки:");
		foreach(quint16 buf, answer_word_flags_.keys())
			if(buf & answer_word)
				toProtocol(answer_word_flags_.value(buf));
		report_check_ = ksus_rack_codes::error;
	}
	else
		report_check_ = success;
}

void Ibkupi::processMkoMessagePaketSent(QDataStream &message_stream)
{
	quint8 number;
	message_stream >> number;
	quint32 check;
	for(int i=0; i<number; i++) {
		message_stream >> check;
		report_check_ = (check ? success : ksus_rack_codes::error);
	}
}

void Ibkupi::processBaloiTicket(QDataStream &message_stream)
{
	quint16 message_code;
	quint16 crc;
	quint16 ticket;
	message_stream >> message_code >> crc >> ticket;
	if(ticket == 0x0011) {
		if(message_code == sent_baloi_message_)
			report_check_ = success;
		else
		{
			toProtocol("Код отправленного сообщения БАЛОИ не совпадает с ожидаемым");
			report_check_ = ksus_rack_codes::error;
		}
	}
	else
	{
		toProtocol("Получена отрицательная квитанция БАЛОИ");
		report_check_ = ksus_rack_codes::error;
	}
}
/*
void Ibkupi::processBaloiMessage(QDataStream &message_stream)
{
	quint16 crc;
	quint16 ticket;
	quint16 message_code;
	int msg_len = baloi_msg_block_size_ - 4;
	last_baloi_msg_.clear();
	
	message_stream >> crc >> ticket >> message_code;
	qDebug() << "message_code" << hex << message_code;
	message_stream.device()->seek(3);

	char *temp = new char[msg_len];
	message_stream.readRawData(temp, msg_len);
	last_baloi_msg_.append(temp, msg_len);
	delete[] temp;

	if(ticket == 0x0011)
	{
		if(message_code == expected_baloi_message_)
		{
			// Игнорируем повторные запросы БАЛОИ
			if(baloi_requests_.contains(message_from_baloi_list_.key(message_code)))
				ignored_baloi_messages_[4] = expected_baloi_message_;  
			report_check_ = SUCCESS;
		}
		else
		{
			message_list_.append("Код полученного сообщения БАЛОИ не совпадает с ожидаемым" );
			message_list_.append(QString("Код полученного сообщения: 0x%1").arg(message_code, 4, 16, QChar('0')));
			message_list_.append(QString("Код ожидаемого сообщения: 0x%1").arg(expected_baloi_message_, 4, 16, QChar('0')));
			report_check_ = DRIVER_ERROR;
		}
	}
	else
	{
		message_list_.append("Выдана отрицательная квитанция в БАЛОИ");
		report_check_ = DRIVER_ERROR;
	}
	expected_baloi_message_ = 0x0000;
}
*/
void Ibkupi::processParameterValue(QDataStream &message_stream, quint8 index)
{
	quint8 modifier;
	message_stream >> modifier;
	if(modifier)
	{
		qDebug() << "parameter value";
		quint16 shift;
		message_stream >> shift;
		quint16 parameter_length;
		quint16 block_length;
		message_stream >> parameter_length >> block_length;
		for(int i=0; i<block_length; i++)
			message_stream >> (ibkupi_parameters_list_[(quint16) modifier][i]);
	}
	else
	{
		qDebug() << "answer word";
		quint16 command_word;
		message_stream >> command_word;
		const quint16 data_words_number = command_word & 0x003F; // было 0x001F, что не давало считать 32 слова из АОС
		qDebug() << "data words number:" << data_words_number;
		quint16 buf;
		message_stream >> buf; // Считываем ответное слово
		mko_bufer_[index].clear();
		for(int i=0; i<data_words_number; i++) {
			message_stream >> buf;
			mko_bufer_[index].append(buf);
		}
	}
	report_check_ = success;
}

quint16 Ibkupi::makeMkoCommandWord(bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number)
{
	quint16 command_word = 0x0000;

	int i, j;
	for(i=0x8000, j=0x10; i>0x400; i/=2, j/=2)
		(address & j) ? command_word |= i : command_word &= ~i;

	read_mode ? command_word |= 0x400 : command_word &= ~0x400;

	for(i=0x200, j=0x10; i>0x10; i/=2, j/=2)
		(subaddress & j) ? command_word |= i : command_word &= ~i;

	for(i=0x10, j=0x10; i>0x0; i/=2, j/=2)
		(sd_number & j) ? command_word |= i : command_word &= ~i;

	return command_word;
}

QString Ibkupi::get_mko_bufer_str(quint8 index)
{
	QString str = "";
	QChar fill_ch = '0';

	for (int i = 0; i<mko_bufer_[index].length(); i++)
	{
		if(i && !(i % 4))
			str.append(" ");
		str.append(QString(" %1").arg(mko_bufer_[index][i].toInt(), 4, 16, fill_ch));
	}
	return str.toUpper();
}

bool Ibkupi::check_field(quint32 mask, quint32 state, bool mode)
{
	quint64 count;
	for (count = 1; count <= 0x80000000; count <<= 1)
	{
		quint32 mask_temp = mask & count;
		if (mask_temp)
		{
			quint32 res = (mask_temp & state);
			if(mode ? (!res) : res)
				return false;
		}
	}
	return true;
}

void Ibkupi::msg_ping()
{
	QVariantList arg;
	arg.append(true);
	arg.append(13);
	arg.append(1);
	arg.append(31);
	msg_command_ = addCommand("Передать сообщение по МКО", arg);
	//sendCommand("Передать сообщение по МКО", false, arg);
	//disconnect(&msg_timer_, SIGNAL(timeout()), this, SLOT(msg_ping()));
	//connect(&msg_timer_, SIGNAL(timeout()), this, SLOT(msgError()));
	//msg_timer_.setSingleShot(true);
	//msg_timer_.start(10000);
}

void Ibkupi::msgError()
{
	toProtocol("Ошибка при циклическом опросе");
}

void Ibkupi::msgCheck(QObject * ptr)
{
	KsusRackCommand * command = static_cast<KsusRackCommand *>(ptr);
	//qDebug() << "command:" << command->getName() << "status:" << command->getStatus();
	if(command == msg_command_)
	{
		if(command->getStatus() == ksus_rack_codes::success)
		{
			qDebug() << "msgCheck success" << timeStamp();
			//msg_timer_.stop();
			//disconnect(&msg_timer_, SIGNAL(timeout()), this, SLOT(msgError()));
			//connect(&msg_timer_, SIGNAL(timeout()), this, SLOT(msg_ping()));
			//msg_timer_.setSingleShot(false);
			//msg_timer_.start(500);
			msg_command_ = nullptr;
		}
		else if(command->getStatus() >= ksus_rack_codes::connection_error && command->getStatus() < ksus_rack_codes::new_command)
			msgError();
	}
}

KsusRackCommand * Ibkupi::makeCommand(quint16 number, QString name, QVariantList arg)
{
	if(!command_list_.contains(name))
		throw std::exception("Недопустимое название команды ИБКУПИ");
	
	IbkupiCommand * new_command = new IbkupiCommand(command_list_.value(name));
	new_command->setNumber(number);
	new_command->setArg(arg);
	quint8 kop = new_command->getKop();

	new_command->stream_ << quint16(0) << kop;

	// 01, 02, 10, 11, 20, 30, 31, 32, 33, 41, 42, 50, 51, 52, 53_3, 54
	if (kop == 0x20 || kop == 0x30 || kop == 0x32 || kop == 0x41 || kop == 0x53 || kop == 0x54)
		new_command->stream_ << quint8(arg[0].toUInt());
	if (kop == 0x20 || kop == 0x41 || kop == 0x53)
		new_command->stream_ << quint8(arg[1].toUInt());
	if (kop == 0x54)
		new_command->stream_ << quint16(arg[1].toUInt());
	
	// 13, 15, 53_1, 53_2, 56
	if (kop == 0x13 || kop == 0x15)
		new_command->stream_ << quint16(arg[0].toUInt());
	// Передать сообщение БАЛОИ
	if (kop == 0x53 && arg[0].toUInt() == 1)
		new_command->stream_ << quint8(arg[0].toUInt()) << quint8(arg[1].toUInt());
	if (kop == 0x53 && arg[0].toUInt() == 2)
		new_command->stream_ << quint8(arg[0].toUInt()) << quint8(arg[1].toUInt());
	if (kop == 0x56)
		new_command->stream_ << quint8(arg[0].toUInt()) << quint16(arg[1].toUInt());
	//if (filename != nullptr)
	//	last_command_.message_block_.append(filename);

	// 12
	if (kop == 0x12)
	{
		quint16 command_word = makeMkoCommandWord((bool)arg[0].toUInt(), (quint8)arg[1].toUInt(), (quint8)arg[2].toUInt(), (bool)arg[0].toUInt() ? (quint8)arg[3].toUInt() : arg[4].toList().size());
		new_command->stream_ << quint8(mko_line_) << quint16(command_word);
		if (!(bool)arg[0].toUInt())
		{
			foreach(QVariant buf, arg[4].toList())
				new_command->stream_ << (quint16)buf.toUInt();
		}
		new_command->set_descripsion_check_data(command_word);
	}

	// 14, 40
	if (kop == 0x14)
		new_command->stream_ << quint8(arg[0].toUInt()) << quint8(arg[1].toUInt());
	if (kop == 0x40)
		new_command->stream_ << quint16(arg[0].toUInt()) << quint16(arg[1].toUInt());
	if (kop == 0x14 || kop == 0x40)
	{
		QByteArray buf = arg[2].toByteArray();
		new_command->stream_.writeBytes(buf.data(), buf.size());
	}

	// 55
	if (kop == 0x55)
	{
		new_command->stream_ << quint8(arg[0].toUInt()) << quint16(arg[1].toUInt()) << quint16(0x0000) << quint16(arg[2].toUInt());

		foreach(QVariant buf, arg[3].toList())
			new_command->stream_ << (quint16)buf.toUInt();

		// Установка параметра 1 для дальнейшей отправки сообщения БАЛОИ
		if (arg[0].toUInt() == 1)
			sent_baloi_message_ = (quint16) (arg[3].toList()[0].toUInt());
	}

	new_command->stream_.device()->seek(0);
	new_command->stream_ << quint16(new_command->stream_.device()->size() - sizeof(quint16)); // пишем длину команды

	return new_command;
}

void Ibkupi::makeBaloiMessage(QList<quint16> &baloi_message, const quint16 message_code, const QVariantList &data_words)
{
	baloi_message.append(message_code); // Код сообщения
	baloi_message.append(data_words.size() * 2); // Длина текстовой части сообщения
	baloi_message.append(++baloi_rns_); // РНС

	if (baloi_message[0] == 0x17C6) { // Если отправляем код СЕВ
		baloi_message.append(makeCodeSev()); // вычисляем его
		baloi_message[1] = 6; // переписываем длину текстовой части
	}

	foreach(QVariant buf, data_words) // Добавляем текстовую часть сообщения, если есть
		baloi_message.append(buf.toUInt());
}

QList<quint16> Ibkupi::makeCodeSev()
{
	QList<quint16> code_sev;
	QDate date = QDate::currentDate();
	QTime time = QTime::currentTime();

	code_sev.append(0);
	code_sev[0] |= ((date.year() - 2000) << 10);
	code_sev[0] |= (date.month() << 6);
	code_sev[0] |= (date.day() << 1);
	code_sev[0] |= (time.hour() >> 4);

	code_sev.append(0);
	code_sev[1] |= (time.hour() << 12);
	code_sev[1] |= (time.minute() << 6);
	code_sev[1] |= time.second();

	code_sev.append(0);
	code_sev[2] |= time.msec();

	return code_sev;
}

void Ibkupi::disconnectedOnEntry()
{
	KsusRack::disconnectedOnEntry();
	msg_timer_.stop();
}