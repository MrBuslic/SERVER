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

	int res;
	pkmt_.sendCommand("Начало работы");
	res = pkmt_.getReport();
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
		QVariantList imss = arg[i].toList();
		pkmt_.sendCommand("Загрузить режимы ИМСС", imss[0].toUInt(), freq_table_.value("f2") + imss[1].toUInt(), imss[2].toReal(), freq_table_.value("f1") + imss[3].toUInt(), imss[4].toReal(), imss[5].toString());
		res = pkmt_.getReport();
		if(res)
			break;
	}
	if(!res)
	{
		res = pkmt_.checkImssConfiguration(true);
		showKsusRackMessages(pkmt_);
		if(res && (arg.size() > 1))
		{
			for(int i=0; i<3; i++)
			{
				if(!pkmt_.get_imss_config_()[i].sent_.isEmpty() && !pkmt_.get_imss_config_()[i].result)
					toProtocol(QString("Ошибка при настройке ИМСС №%1").arg(i+1));
			}
		}
	}
	showKsusRackMessages(pkmt_);
	pkmt_.clearImssConf();
	return res;
}

int MApplication::ZAGRUZIT_REZHIMY_IMSS_OSB_impl(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1;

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

		if(imss.size() != 7)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 7").arg(i+1));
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
		if(imss[1].toUInt() < 1 || imss[1].toUInt() > 46)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер линейки").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_gs_speed_osb().contains(imss[2].toUInt()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_receive_mode_osb().contains(imss[3].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Режим приема").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_clock_speed_shps().contains(imss[4].toReal()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Частота ШПС").arg(i+1));
			argument_error = true;
		}
		if(imss[5].toUInt() < 1 || imss[5].toUInt() > 16)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Ключ ШПС").arg(i+1));
			argument_error = true;
		}
		if(!pkmt_.get_shps_struct().contains(imss[6].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Структура ШПС").arg(i+1));
			argument_error = true;
		}
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	for(int i=0; i<arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		pkmt_.sendCommand("Загрузить режимы ИМСС", imss[0].toUInt(), imss[1].toUInt(), imss[2].toUInt(), imss[3].toString(), imss[4].toReal(), imss[5].toUInt(), imss[6].toString());
		res = pkmt_.getReport();
		if(res)
			break;
	}
	if(!res)
	{
		res = pkmt_.checkImssConfiguration(false);
		showKsusRackMessages(pkmt_);
		if(res && (arg.size() > 1))
		{
			for(int i=0; i<3; i++)
			{
				if(!pkmt_.get_imss_config_()[i].sent_.isEmpty() && !pkmt_.get_imss_config_()[i].result)
					toProtocol(QString("Ошибка при настройке ИМСС №%1").arg(i+1));
			}
		}
	}
	showKsusRackMessages(pkmt_);
	pkmt_.clearImssConf();
	return res;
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
		pkmt_.sendCommand("Загрузить режимы ИМСС", imss_number);
		res = pkmt_.getReport();
		if(res)
			break;
	}
	if(!res)
	{
		res = pkmt_.checkImssConfiguration(true);
		showKsusRackMessages(pkmt_);
		if(res && (arg.size() > 1))
		{
			for(int i=0; i<3; i++)
			{
				if(!pkmt_.get_imss_config_()[i].sent_.isEmpty() && !pkmt_.get_imss_config_()[i].result)
					toProtocol(QString("Ошибка при отключении ИМСС №%1").arg(i+1));
			}
		}
	}
	showKsusRackMessages(pkmt_);
	pkmt_.clearImssConf();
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

	int res;
	pkmt_.sendCommand("Загрузить данные каналов", arg);
	res = pkmt_.getReport();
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

	int res;
	pkmt_.sendCommand("Начать сеанс");
	res = pkmt_.getReport();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAVERSHIT_SEANS_PK_MT_impl(int& KOL_VO_OSHIBOK)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	int res;
	pkmt_.sendCommand("Завершить сеанс");
	res = pkmt_.getReport();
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

	int res;
	pkmt_.sendCommand("Начать сеанс связи по СхОС", NOMER_SXOS);
	res = pkmt_.getReport();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::PROVERKA_CHAST_LIN_impl(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z, QVariantList& IMYA_MASSIVA)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	bool argument_error = false;
	if(NOMER_IMSS < 1 || NOMER_IMSS > 3) {
		toProtocol("Недопустимое значение аргумента Номер ИМСС");
		argument_error = true;
	}
	if(NOMER_LIN < 1 || NOMER_LIN > 46) {
		toProtocol("Недопустимое значение аргумента Номер линейки");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	pkmt_.sendCommand("Начать комплексную проверку частотной линейки", NOMER_IMSS, NOMER_LIN, ADRES_X, ADRES_Y, ADRES_Z);
	res = pkmt_.getReport();
	if(!res) {
		res = pkmt_.checkFrequencyBar();
		IMYA_MASSIVA = pkmt_.get_frequency_check_result();
	}
	showKsusRackMessages(pkmt_);
	return res;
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