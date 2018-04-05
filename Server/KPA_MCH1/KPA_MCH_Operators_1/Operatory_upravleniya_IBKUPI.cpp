#include "application.h"

int MApplication::PODKLYUCHIT_IBKUPI()
{
	return ibkupi_.sendCommand("connect", true);
}

int MApplication::OTKLYUCHIT_IBKUPI()
{
	return ibkupi_.sendCommand("disconnect", true);
}

int MApplication::PRIVESTI_IBKUPI_V_ISX()
{
	return ibkupi_.sendCommand("Привести в исходное состояние", true);
}

int MApplication::PODKLYUCHIT_MKO_IBKUPI()
{
	return ibkupi_.sendCommand("Подключить канал МКО", true);
}

int MApplication::OTKLYUCHIT_MKO_IBKUPI()
{
	return ibkupi_.sendCommand("Отключить канал МКО", true);
}

int MApplication::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	if(!ibkupi_.get_mko_line_list().contains(LINIYA))
	{
		toProtocol("Недопустимое значение аргумента ЛИНИЯ");
		return ARGUMENT_ERROR;
	}

	ibkupi_.set_mko_line(ibkupi_.get_mko_line_list().value(LINIYA));
	return SUCCESS;
}

int MApplication::ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1)
{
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

	QVariantList arg;
	arg.append(false);
	arg.append(A);
	arg.append(P_A);
	arg.append(QVariant(SD1));
	arg.append(0); // индекс буфера ОС в ИБКУПИ

	return ibkupi_.sendCommand("Передать сообщение по МКО", true, arg);
}

int MApplication::CHTENIE_AB_TPO(int A, int P_A, int CHSD)
{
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

	QVariantList arg;
	arg.append(true);
	arg.append(A);
	arg.append(P_A);
	arg.append(CHSD);
	arg.append(0); // индекс буфера ОС в ИБКУПИ

	ibkupi_.sendCommand("Передать сообщение по МКО", false, arg, true);

	arg.clear();
	arg.append(0);
	arg.append(ibkupi_.makeMkoCommandWord(true, A, P_A, CHSD));
	arg.append(0); // индекс буфера МКО в ИБКУПИ
	return ibkupi_.sendCommand("Сообщить значение хранимого параметра", true, arg);
}

int MApplication::VYDAT_OU_TPO(QString IMYA, int A)
{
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

	QVariantList arg;
	arg.append(true);
	arg.append(A);
	arg.append(0);
	arg.append(ibkupi_.get_f4commands_list().value(IMYA));
	arg.append(0); // индекс буфера ОС в ИБКУПИ
	return ibkupi_.sendCommand("Передать сообщение по МКО", true, arg);
}

int MApplication::VYDAT_KU_S(QString IMYA, QString VYX)	
{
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

	QVariantList arg;
	arg.append(ibkupi_.get_relay_channel_list().value(VYX));
	arg.append(ibkupi_.get_relay_command_list().value(IMYA));

	return ibkupi_.sendCommand("Выполнить релейную команду", true, arg);
}

int MApplication::NACHAT_VYDACHU_SEK_METOK(QString KANAL)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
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
	int res = 0;

	QVariantList arg;
	QVariantList buf;

	buf.append(true);
	buf.append(12);
	buf.append(17);
	buf.append(14);
	buf.append(0); // индекс буфера ОС в ИБКУПИ
	arg.append(QVariant(buf));
	buf.clear();

	buf.append(true);
	buf.append(21);
	buf.append(14);
	buf.append(7);
	buf.append(0); // индекс буфера ОС в ИБКУПИ
	arg.append(QVariant(buf));
	buf.clear();

	buf.append(true);
	buf.append(13);
	buf.append(1);
	buf.append(31);
	buf.append(0); // индекс буфера ОС в ИБКУПИ
	arg.append(QVariant(buf));
	buf.clear();

	QVariantList sd;
	sd.append(0xABBA);
	buf.append(false);
	buf.append(12);
	buf.append(13);
	buf.append(QVariant(sd));
	buf.append(0); // индекс буфера ОС в ИБКУПИ
	arg.append(QVariant(buf));
	buf.clear();

	res = ibkupi_.sendCommand("Передать пакет сообщений по МКО", true, arg);
	
	//arg.clear();
	//arg.append(0);
	//arg.append(ibkupi_.makeMkoCommandWord(true, A, P_A, CHSD));
	//arg.append(0); // индекс буфера МКО в ИБКУПИ
	//return ibkupi_.sendCommand("Сообщить значение хранимого параметра", true, arg);

	/*ibkupi_.sendCommand("Остановить выдачу секундных меток");
	res = ibkupi_.getReport("Состояние ИБКУПИ");
	showKsusRackMessages(ibkupi_);*/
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

		QVariantList arg;
		arg.append(quint16(pos));
		arg.append(quint16(temp.size()));
		arg.append(temp);
		ibkupi_.setPI8dataToIbkupi(temp);
		res = ibkupi_.sendCommand("Загрузить данные ПИ8", true, arg);
		ibkupi_.smartSleep(2000); // надо ли?
		if(res)
			break;
	}
	return res;
}

int MApplication::NACHAT_PEREDACHU_PI8(QString REZHIM_VYDACHI, QVariantList NOMER_KANALA1_KODY_UPRAVLENIYA1)
{
	if(checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	
	QMap<QString, quint8> channel_mode_map;
	channel_mode_map["Отключен"] = 0x0;
	channel_mode_map["Информация"] = 0x2;
	channel_mode_map["Инверсная_информация"] = 0x3;
	channel_mode_map["Логическая_1"] = 0x1;
	QMap<QString, quint8> transfer_mode_map;
	transfer_mode_map["Однократная"] = 0x01;
	transfer_mode_map["Непрерывная"] = 0x00;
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

	QVariantList arg;
	arg.append(transfer_mode);
	arg.append(channel_mode);
	return ibkupi_.sendCommand("Начать передачу ПИ8", true, arg); 
}

int MApplication::OSTANOVIT_PEREDACHU_PI8()
{
	if (checkKsusRackConnection(ibkupi_))
		return LOGIC_ERROR;
	
	return ibkupi_.sendCommand("Остановить передачу ПИ8", true);
}

int MApplication::VYDAT_DIR(QVariantList KS1, QVariantList SD1, int VREMYA_OZHIDANIYA)
{
	QList<quint16> KS;
	QList<quint16> SD;
	QVariantListToQUIntList(KS1, &KS);
	QVariantListToQUIntList(SD1, &SD);
	return icbk_.sendDirective(KS, SD, VREMYA_OZHIDANIYA);
}

int MApplication::ZHDAT_SOOBSHHENIE_CBK(int KOD_SOOBSHHENIYA, QString INFO, int PODADRES, int VREMYA_OZHIDANIYA)
{
	QList<quint16> KS;
	KS.append(0x0001);
	QList<quint16> SD;
	return icbk_.sendDirective(KS, SD, VREMYA_OZHIDANIYA);
}

int MApplication::RAZRESHIT_PRERYV(QVariantList N1)
{
	return SUCCESS;
}