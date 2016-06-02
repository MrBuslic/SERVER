#include "application.h"

int MApplication::PODKLYUCHIT_PK_MT_impl()
{
	int res = pkmt_.connectToRack();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::OTKLYUCHIT_PK_MT_impl()
{
	int res = pkmt_.disconnectFromRack();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::NACHAT_RABOTU_PK_MT_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	pkmt_.sendCommand("Начало работы");
	int res = pkmt_.getReport();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAVERSHIT_RABOTU_PK_MT_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	int res;
	pkmt_.sendCommand("Завершение работы");
	res = pkmt_.getReport();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAGRUZIT_REZHIMY_IMSS_PR_impl(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1_DEKODER1) 
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1_DEKODER1;

	bool argument_error = false;
	QList<quint8> imss_numbers;
	if(arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for(int i=0; i<arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();

		if(imss.size() != 6)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 6").arg(i+1));
			argument_error = true;
			continue;
		}
		if(imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i+1));
			argument_error = true;
		}
		else
		{
			if(i && imss_numbers.contains(imss[0].toUInt()))
			{
				toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i+1));
				toProtocol(QString("%1 настраиваемый ИМСС: номер ИМСС совпадает с уже заданным ранее").arg(i+1));
				argument_error = true;
				break;
			}
			else
				imss_numbers << imss[0].toUInt();
		}
		if(imss[1].toInt() < -18 || imss[1].toInt() > 18)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Смещение частоты ПРД").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_gs_speed_pr().contains(imss[2].toReal()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС ПРД").arg(i+1));
			argument_error = true;
		}
		if(imss[3].toInt() < -18 || imss[3].toInt() > 18)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Смещение частоты ПРМ").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_gs_speed_pr().contains(imss[4].toReal()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС ПРМ").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_decoder().contains(imss[5].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Декодер").arg(i+1));
			argument_error = true;
		}
	}
	if(argument_error)
		return ARGUMENT_ERROR;
	
	int res;

	
	for(int i=0; i<arg.size(); i++)
	{
		// Добавление необходимых параметров для формирования команды
		QVariantList list = arg[i].toList();
		list.insert(1, 0x00);
		// Преобразование смещений частот в абсолютные значения
		list[2] = list[2].toUInt() + freq_table_.value("f2");
		list[4] = list[4].toUInt() + freq_table_.value("f1");
		arg[i] = list;
		pkmt_.sendCommand("Загрузить режимы ИМСС", arg[i].toList());
		res = pkmt_.getReport();
		if(res)
			break;
	}

	if(!res)
	{
		Sleep(5000);
		res = pkmt_.checkImssConfiguration(arg, true);
		showKsusRackMessages(pkmt_);
	}

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::USTANOVIT_REZHIMY_IMSS_OSB_impl(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1;

	if(checkOsbArg(arg))
		return ARGUMENT_ERROR;

	int res;
	for(int i=0; i<arg.size(); i++)
	{
		QVariantList list = arg[i].toList();
		list.insert(1, 0x01);
		pkmt_.sendCommand("Загрузить режимы ИМСС", list);
		res = pkmt_.getReport();
		if(res)
			break;
	}

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::PROVERIT_REZHIMY_IMSS_OSB_impl(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1, int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1;

	if(checkOsbArg(arg))
		return ARGUMENT_ERROR;

	if(VREMYA_OZHIDANIYA < 0 || VREMYA_OZHIDANIYA > 300)
	{
		toProtocol("Недопустимое значение аргумента Время ожидания");
		return ARGUMENT_ERROR;
	}

	for(int i=0; i<arg.size(); i++)
	{
		QVariantList list = arg[i].toList();
		list.insert(1, 0x01);
		arg[i] = list;
	}
	int res = pkmt_.checkImssConfiguration(arg, false, VREMYA_OZHIDANIYA);
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAGRUZIT_REZHIMY_IMSS_OSB_impl(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1;

	if(int res = USTANOVIT_REZHIMY_IMSS_OSB(arg))
		return res;

	return PROVERIT_REZHIMY_IMSS_OSB(arg, 300);
}

int MApplication::OTKLYUCHIT_IMSS_impl(QVariantList NOMER_IMSS1)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1;

	bool argument_error = false;
	QList<quint8> imss_numbers;
	if(arg.size() > 3)
	{
		toProtocol("Максимальное кол-во отключаемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for(int i=0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();

		if(imss_number < 1 || imss_number > 3)
		{
			toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i+1));
			argument_error = true;
		}
		else
		{
			if(i && imss_numbers.contains(imss_number))
			{
				toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i+1));
				toProtocol(QString("%1 отключаемый ИМСС: номер ИМСС совпадает с уже заданным ранее").arg(i+1));
				argument_error = true;
				break;
			}
			else
				imss_numbers << imss_number;
		}
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	for(int i=0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();
		QVariantList parameters;
		parameters << imss_number << 0x02;
		arg[i] = QVariant(parameters);
		pkmt_.sendCommand("Загрузить режимы ИМСС", parameters);
		res = pkmt_.getReport();
		if(res)
			break;
	}
	if(!res)
	{
		Sleep(5000);
		res = pkmt_.checkImssConfiguration(arg, true);
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAGRUZIT_DANNYE_KANALOV_impl(QVariantList TIP_KANALA1_NOMER_IMSS1_SKOROST1_ADRES_X1_ADRES_Y1_ADRES_Z1_TIP_SIGNALA1)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = TIP_KANALA1_NOMER_IMSS1_SKOROST1_ADRES_X1_ADRES_Y1_ADRES_Z1_TIP_SIGNALA1;

	bool argument_error = false;
	for(int i=0; i<arg.size(); i++) {
		QVariantList channel = arg[i].toList();

		if(channel.size() != 7) {
			toProtocol(QString("%1 канал: недопустимое количество аргументов, должно быть 7").arg(i+1));
			argument_error = true;
			continue;
		}
		if(!pkmt_.get_channel_type().contains(channel[0].toString())) {
			toProtocol(QString("%1 канал: недопустимое значение аргумента Тип канала").arg(i+1));
			argument_error = true;
		}
		if(channel[1].toUInt() < 1 || channel[1].toUInt() > 3) {
			toProtocol(QString("%1 канал: недопустимое значение аргумента Номер ИМСС").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_signal_speed().contains(channel[2].toReal())) {
			toProtocol(QString("%1 канал: недопустимое значение аргумента Скорость").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_signal_type().contains(channel[6].toString())) {
			toProtocol(QString("%1 канал: недопустимое значение аргумента Тип сигнала").arg(i+1));
			argument_error = true;
		}
	}

	if(argument_error)
		return ARGUMENT_ERROR;

	pkmt_.sendCommand("Загрузить данные каналов", arg);
	int res = pkmt_.getReport();
	if(!res) {
		pkmt_.sendCommand("Передать информацию о каналах");
		res = pkmt_.getReport();
	}

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::NACHAT_SEANS_PK_MT_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	pkmt_.sendCommand("Начать сеанс");
	int res = pkmt_.getReport();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAVERSHIT_SEANS_PK_MT_impl(int& KOL_VO_OSHIBOK)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	pkmt_.sendCommand("Завершить сеанс");
	int res = pkmt_.getReport();
	if(!res) {
		pkmt_.sendCommand("Отчёт о качестве связи");
		res = pkmt_.getReport();
		KOL_VO_OSHIBOK = pkmt_.get_error_number();
	}

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::NACHAT_SEANS_SXOS_impl(int NOMER_SXOS)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList parameters;
	parameters << NOMER_SXOS;
	pkmt_.sendCommand("Начать сеанс связи по СхОС", parameters);
	int res = pkmt_.getReport();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAPUSTIT_PROVERKU_CHAST_LIN_impl(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	if(checkFreqArg(NOMER_IMSS, NOMER_LIN))
		return ARGUMENT_ERROR;	

	QVariantList parameters;
	parameters << NOMER_IMSS << NOMER_LIN << ADRES_X << ADRES_Y << ADRES_Z;
	pkmt_.sendCommand("Начать комплексную проверку частотной линейки", parameters);
	int res = pkmt_.getReport();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::POLUCHIT_REZULTATY_CHAST_LIN_impl(QVariantList& IMYA_MASSIVA, int VREMYA_OZHIDANIYA)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	if(VREMYA_OZHIDANIYA < 0 || VREMYA_OZHIDANIYA > 900)
	{
		toProtocol("Недопустимое значение аргумента Время ожидания");
		return ARGUMENT_ERROR;
	}

	int res = pkmt_.checkFrequencyBar(VREMYA_OZHIDANIYA);
	IMYA_MASSIVA = pkmt_.get_frequency_check_result();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::PROVERKA_CHAST_LIN_impl(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z, QVariantList& IMYA_MASSIVA)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	if(int res = ZAPUSTIT_PROVERKU_CHAST_LIN(NOMER_IMSS, NOMER_LIN, ADRES_X, ADRES_Y, ADRES_Z))
		return res;

	return POLUCHIT_REZULTATY_CHAST_LIN(IMYA_MASSIVA, 900);
}

int MApplication::NACHAT_PRIEM_IK8_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	return NOT_IMPLEMENTED;
}

int MApplication::ZAVERSHIT_PRIEM_IK8_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	return NOT_IMPLEMENTED;
}