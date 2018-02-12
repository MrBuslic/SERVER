#include "application.h"

int MApplication::PODKLYUCHIT_IBKUPI()
{
	int res = ibkupi_.connectToRack();
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::OTKLYUCHIT_IBKUPI()
{
	int res = ibkupi_.disconnectFromRack();
	ibkupi_.set_command_counter(0);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::PRIVESTI_IBKUPI_V_ISX()
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Привести в исходное состояние");
	ibkupi_.smartSleep(5000);
	res = ibkupi_.getReportForComm(sent_command);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::PODKLYUCHIT_MKO_IBKUPI()
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Подключить канал МКО");
	res = ibkupi_.getReportForComm(sent_command);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::OTKLYUCHIT_MKO_IBKUPI()
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Отключить канал МКО");
	res = ibkupi_.getReportForComm(sent_command);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	if(!ibkupi_.get_mko_line_list().contains(LINIYA)) {
		toProtocol("Недопустимое значение аргумента ЛИНИЯ");
		return ARGUMENT_ERROR;
	}

	ibkupi_.set_mko_line(ibkupi_.get_mko_line_list().value(LINIYA));
	return SUCCESS;
}

int MApplication::ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	
	bool argument_error = false;
	if(A < 0 || A > 31) {
		toProtocol("Недопустимое значение аргумента А");
		argument_error = true;
	}
	if(P_A < 1 || P_A > 31) {
		toProtocol("Недопустимое значение аргумента П_А");
		argument_error = true;
	}
	if(SD1.size() > 32) {
		toProtocol("Превышено максимальное количество слов данных");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	IbkupiCommand sent_command;
	QList<quint16> data_words;
	foreach(QVariant buf, SD1)
		data_words.append(buf.toUInt());
	sent_command = ibkupi_.sendCommand("Передать сообщение по МКО", false, A, P_A, data_words.size(), data_words);
	res = ibkupi_.getReportForComm(sent_command);
	/*
	if(!res)
	{
		res = ibkupi_.getReport("Выдано сообщение МКО", commNum, 10000, ibkupi_.makeMkoCommandWord(false, A, P_A, data_words.size()));
		//if(!res)
			//toProtocol(QString("Линия МКО:%1 КС:%2 СД:%3").arg(ibkupi_.get_mko_line_str(), ibkupi_.makeMkoCommandWord(false, A, P_A, data_words.size())));
	}*/
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::CHTENIE_AB_TPO(int A, int P_A, int CHSD)
{
	//if(checkKsusRackConnection(ibkupi_))
	//	return LOGIC_ERROR;
	
	bool argument_error = false;
	if(A < 0 || A > 31) {
		toProtocol("Недопустимое значение аргумента А");
		argument_error = true;
	}
	if(P_A < 1 || P_A > 31) {
		toProtocol("Недопустимое значение аргумента П_А");
		argument_error = true;
	}
	if(CHSD < 1 || CHSD > 32) {
		toProtocol("Недопустимое значение аргумента ЧСД");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	IbkupiCommand sent_command;
	quint16 command_word = ibkupi_.makeMkoCommandWord(true, A, P_A, CHSD);
	sent_command = ibkupi_.sendCommand("Передать сообщение по МКО", true, A, P_A, CHSD);
	res = ibkupi_.getReportForComm(sent_command);
	/*
	if(!res)
		res = ibkupi_.getReport("Выдано сообщение МКО", 10000, command_word);
	if(!res)
	{
		ibkupi_.sendCommand("Сообщить значение хранимого параметра", 0, command_word);
		res = ibkupi_.getReport("Значение параметра", 5000);
		if(!res)
			toProtocol(QString("СД:%1").arg(ibkupi_.get_mko_bufer_str()));
	}*/
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::VYDAT_OU_TPO(QString IMYA, int A)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	bool argument_error = false;
	if(!ibkupi_.get_f4commands_list().contains(IMYA)) {
		toProtocol("Недопустимое значение аргумента ИМЯ");
		argument_error = true;
	}
	if(A < 0 || A > 31) {
		toProtocol("Недопустимое значение аргумента А");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	IbkupiCommand sent_command;
	quint16 command_word = ibkupi_.makeMkoCommandWord(true, A, 0, ibkupi_.get_f4commands_list().value(IMYA));
	sent_command = ibkupi_.sendCommand("Передать сообщение по МКО", true, A, 0, ibkupi_.get_f4commands_list().value(IMYA));
	res = ibkupi_.getReportForComm(sent_command);
	/*
	if(!res)
		res = ibkupi_.getReport("Выдано сообщение МКО", 10000, command_word);
	*/
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::VYDAT_KU_S(QString IMYA, QString VYX)	
{
	//if(checkKsusRackConnection(ibkupi_))
	//	return LOGIC_ERROR;

	bool argument_error = false;
	if(!ibkupi_.get_relay_command_list().contains(IMYA)) {
		toProtocol("Недопустимое значение аргумента ИМЯ");
		argument_error = true;
	}
	if(!ibkupi_.get_relay_channel_list().contains(VYX)) {
		toProtocol("Недопустимое значение аргумента ВЫХ");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Выполнить релейную команду", ibkupi_.get_relay_channel_list().value(VYX), ibkupi_.get_relay_command_list().value(IMYA));
	res = ibkupi_.getReportForComm(sent_command);
	/*
	if(!res)
		res = ibkupi_.getReport("Выдана релейная команда", 10000);
	*/
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::NACHAT_VYDACHU_SEK_METOK(QString KANAL)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	ibkupi_.start_timer();
	/*
	if(!ibkupi_.get_sec_marks_channel_list().contains(KANAL)) {
		toProtocol("Недопустимое значение аргумента КАНАЛ");
		return ARGUMENT_ERROR;
	}
	*/
	int res = 0;
	/*ibkupi_.sendCommand("Начать выдачу секундных меток", ibkupi_.get_sec_marks_channel_list().value(KANAL));
	res = ibkupi_.getReport("Состояние ИБКУПИ");
	showKsusRackMessages(ibkupi_);
	*/
	return res;
}

int MApplication::OSTANOVIT_VYDACHU_SEK_METOK()
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	ibkupi_.stop_timer();
	int res = 0;
	/*ibkupi_.sendCommand("Остановить выдачу секундных меток");
	res = ibkupi_.getReport("Состояние ИБКУПИ");
	showKsusRackMessages(ibkupi_);*/
	return res;
}

int MApplication::NACHAT_PRIEM_ZAPROS_13(QString KANAL)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res;
	IbkupiCommand sent_command;
	quint8 channel = 0x0;
	if (KANAL == "Основной")
		channel = 0x1;
	else 
		if (KANAL == "Резервный")
			channel = 0x2;
		else
		{
			return ARGUMENT_ERROR;
			toProtocol("Неверно задан тип канала");
		}
	
	sent_command = ibkupi_.sendCommand("Начать приём Запрос 13", channel);
	res = ibkupi_.getReportForComm(sent_command, 13000);
	if (res)
	{
		return LOGIC_ERROR;
		toProtocol("Ошибка включения приёма Запроса 13");
	}
	//ibkupi_.smartSleep(3000);
	sent_command = ibkupi_.sendCommand("Обслуживание сигнала Запрос 13", 2, nullptr, 0);
	res = ibkupi_.getReportForComm(sent_command, 13000);
	
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::OSTANOVIT_PRIEM_ZAPROS_13()
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Остановить приём Запрос 13");
	res = ibkupi_.getReportForComm(sent_command, 13000);
	ibkupi_.smartSleep(15000);
	/*if(!res) {
		ibkupi_.sendCommand("Привести в исходное состояние");
		res = ibkupi_.getReport("Состояние ИБКУПИ");
	}*/
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::PEREDAT_SOOBSHH_BALOI(int KOD_SOOBSHHENIYA, QVariantList SD1)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	bool argument_error = false;
	
	if (!ibkupi_.get_message_to_baloi().contains(KOD_SOOBSHHENIYA))
		{
			toProtocol("Недопустимое значение аргумента КОД СООБЩЕНИЯ");
			argument_error = true;
		}
	if(SD1.size() > 47) {
		toProtocol("Превышено максимальное количество слов данных");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;
		
	int res;
	IbkupiCommand sent_command;
	QList<quint16> baloi_message;
	ibkupi_.makeBaloiMessage(baloi_message, KOD_SOOBSHHENIYA, SD1);
	sent_command = ibkupi_.sendCommand("Установить значение хранимого параметра", 1, baloi_message.size() * 2, baloi_message.size() * 2, baloi_message);
	res = ibkupi_.getReportForComm(sent_command, 10000);
	if(!res) {
		//ibkupi_.smartSleep(100);
		sent_command = ibkupi_.sendCommand("Передать сообщение в БАЛОИ", 1, nullptr, 0);
		res = ibkupi_.getReportForComm(sent_command, 10000);
		/*
		if(!res)
			res = ibkupi_.getReport("Квитанция БАЛОИ", 10000);
		*/
	}

	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::PRINYAT_SOOBSHH_BALOI(int KOD_SOOBSHHENIYA, int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	bool argument_error = false;
	if (!ibkupi_.get_message_from_baloi().contains(KOD_SOOBSHHENIYA))
	{
		toProtocol("Недопустимое значение аргумента КОД СООБЩЕНИЯ");
		argument_error = true;
	}
	/*if(!ibkupi_.get_message_from_baloi_list().contains(SOOBSHHENIE)) {
		toProtocol("Недопустимое значение аргумента СООБЩЕНИЕ");	
		argument_error = true;
	}*/
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	res = ibkupi_.getReport("Сообщение БАЛОИ", VREMYA_OZHIDANIYA*1000, KOD_SOOBSHHENIYA);
	//if(!res && (SOOBSHHENIE == "Состояние изделия 14З735" || SOOBSHHENIE == "Текущее состояние изделия 15Э1827")) {
	//	ibkupi_.sendCommand("Сообщить значение хранимого параметра", SOOBSHHENIE == "Состояние изделия 14З735" ? 104 : 105,(quint32) 0);
	//	res = ibkupi_.getReport("Значение параметра", 10000);
	//}
	//ibkupi_.set_expected_baloi_message(0x0000);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::VKLYUCHIT_CIKL_OPROS()
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Циклический опрос МКО", 3);
	res = ibkupi_.getReportForComm(sent_command);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::ZAGRUZIT_DANNYE_PI8(QString NAZVANIE_FAJLA)
{
	if (checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;

	int res = LOGIC_ERROR;
	IbkupiCommand sent_command;
	QByteArray pi8_data;
	QString full_file_name = QCoreApplication::applicationDirPath() + QString("/ПИ8/%1.bin").arg(NAZVANIE_FAJLA);
	QFile file_pi8(full_file_name);
	if (!file_pi8.open(QIODevice::ReadOnly))
	{
		toProtocol("Ошибка открытия файла данных ПИ8");
		return ARGUMENT_ERROR;
	}
	pi8_data = file_pi8.readAll();
	/*QDataStream pi8_data_stream(&file_pi8);
	pi8_data_stream.setByteOrder(QDataStream::LittleEndian);
	pi8_data_stream.setVersion(QDataStream::Qt_4_3);
	pi8_data_stream >> pi8_data;*/
	for (int i = 0; i < 40; i++)
	{
		byte byte_ = 0x0;
		pi8_data.append(byte_);
	}
	int pi8_data_max = pi8_data.size();
	if (pi8_data_max > 8208)
	{
		toProtocol("Ошибка, файл данных ПИ8 превышает размер 8208 байт");
		return LOGIC_ERROR;
	}
	for (int pos = 0; pos < pi8_data_max; pos += 495)
	{
		QByteArray temp = pi8_data.mid(pos, 495);
		for(int i = 0; i < temp.size(); i++)
		{
			quint8 buf = 0;
			for(int k = 1, l = 0x80; k <= 0x80; k <<= 1, l >>= 1)
			{
				if(temp[i] & k)
					buf |= l;
			}
			temp[i] = buf;
		}
		sent_command = ibkupi_.sendCommand("Загрузить данные ПИ8", pos, temp.size(), temp);
		ibkupi_.smartSleep(2000);
		res = ibkupi_.getReportForComm(sent_command);
		if (res)
			break;
	}

	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::NACHAT_PEREDACHU_PI8(QString REZHIM_VYDACHI, QVariantList NOMER_KANALA1_KODY_UPRAVLENIYA1)
{
	if (checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	
	QMap<QString, quint8> channel_mode_map;
	channel_mode_map["Отключен"] = 0x0;
	channel_mode_map["Информация"] = 0x2;
	channel_mode_map["Инверсная_информация"] = 0x3;
	channel_mode_map["Логическая_1"] = 0x1;
	QMap<QString, quint8> transfer_mode_map;
	transfer_mode_map["Однократная"] = 0x01;
	transfer_mode_map["Непрерывная"] = 0x00;
	int res;
	IbkupiCommand sent_command;
	quint8 transfer_mode = transfer_mode_map.value(REZHIM_VYDACHI);
	quint8 channel_mode = 0x0;
	QVariantList arg_list = NOMER_KANALA1_KODY_UPRAVLENIYA1;
	if (checkPI8Arg(transfer_mode, arg_list))
		return ARGUMENT_ERROR;
		
	for (int i = 0; i < arg_list.size(); i++)
	{
		QVariantList buf_list = arg_list[i].toList();
		quint8 buf = channel_mode_map.value(buf_list[1].toString());
		buf = buf << (buf_list[0].toUInt() - 1) * 2;
		channel_mode = channel_mode | buf;
	}

	sent_command = ibkupi_.sendCommand("Начать передачу ПИ8", transfer_mode, channel_mode);
	res = ibkupi_.getReportForComm(sent_command);
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::OSTANOVIT_PEREDACHU_PI8()
{
	if (checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	
	int res;
	IbkupiCommand sent_command;
	sent_command = ibkupi_.sendCommand("Остановить передачу ПИ8");
	res = ibkupi_.getReportForComm(sent_command);
	/*if (!res)
	{
		ibkupi_.sendCommand("Привести в исходное состояние");
		res = ibkupi_.getReport("Состояние ИБКУПИ");
	}*/
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::OZHIDANIE_OKONCHANIYA_PI8(int VREMYA_OZHIDANIYA)
{
	if (checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	int res;
	//было
	//DWORD ibkupi_.smartSleep_time = VREMYA_OZHIDANIYA * 1000;
	//for (DWORD i = 0; i <= ibkupi_.smartSleep_time; i + 5000)
	//{
	//	ibkupi_.smartSleep(i);
	//предлагаю так
	for (DWORD i = 0; i <= VREMYA_OZHIDANIYA; i++)
	{
		ibkupi_.smartSleep(1000);
		//res = ibkupi_.getReport("Состояние передачи ПИ8");
		if (res)
			break;
	}
	showKsusRackMessages(ibkupi_);
	return res;
}

int MApplication::VYDAT_DIR(QVariantList KS1, QVariantList SD1, int VREMYA_OZHIDANIYA)
{
	ibkupi_.start_timer();
	return 0;
}

int MApplication::ZHDAT_SOOBSHH_CBK(int KOD_SOOBSHHENIYA, QString INFO, int PODADRES, int VREMYA_OZHIDANIYA)
{
	return 0;
}
