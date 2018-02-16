#include "application.h"

int MApplication::PODKLYUCHIT_PK_MT()
{
	int res = pkmt_.connectToRack();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::OTKLYUCHIT_PK_MT()
{
	int res = pkmt_.disconnectFromRack();
	showKsusRackMessages(pkmt_);
	return res;
}
/*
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
*/
// Done
int MApplication::USTANOVIT_REZHIMY_IMSS_PR(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1;

	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемый ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 5)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 5").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[1].toInt() < -18 || imss[1].toInt() > 18)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Смещение частоты ПРД, допустимый диапазон от -18 до +18").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_speed_gs_prd().contains(imss[2].toFloat()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС ПРД").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[3].toInt() < -18 || imss[3].toInt() > 18)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Смещение частоты ПРМ, допустимый диапазон от -18 до +18").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_speed_gs_prm().contains(imss[4].toFloat()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС ПРМ").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}
	/*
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
	*/
	int res;
	QList<float> prd_etalon_list;
	QList<float> prm_etalon_list;
	for (int i = 0; i<arg.size(); i++)
	{
		// Добавление необходимых параметров для формирования команды
		QVariantList tmp_arg_list;
		tmp_arg_list.insert(0, 0x00);
		tmp_arg_list.append(arg[i].toList());
		// Преобразование смещений частот в абсолютные значения. Почему раньше смещение было UInt?
		float tmp_prd_frq = tmp_arg_list[2].toFloat() + freq_table_.value("f2");
		tmp_arg_list[2] = tmp_prd_frq;
		prd_etalon_list.append(tmp_prd_frq);
		float tmp_prm_frq = tmp_arg_list[4].toFloat() + freq_table_.value("f1");
		tmp_arg_list[4] = tmp_prm_frq;
		prm_etalon_list.append(tmp_prm_frq);
		
		pkmt_.sendCommand("Загрузить режимы ИМСС", tmp_arg_list);
		res = pkmt_.getReport();
		if (res)
			toProtocol(QString("%1 настраиваемый ИМСС: ошибка команды загрузки режима ИМСС").arg(i + 1));
	}
	//Проверка установленных частот ПРМ и ПРД
	pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
	res = pkmt_.getReport();
	if (res)
	{
		toProtocol("Ошибка при получении состояния МЧ ПК-МТ для проверки частот ПР");
		showKsusRackMessages(pkmt_);
		return res;
	}
	QByteArray tmp_state_array = pkmt_.get_PK_MT_state();
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList arg_tmp = arg[i].toList();
		int prd_pos = 20 + ((arg_tmp[0].toInt() - 1) * 10);
		int prm_pos = 24 + ((arg_tmp[0].toInt() - 1) * 10);
		QByteArray tmp_frq_ar = tmp_state_array.mid(prd_pos, 3);
		QString tmp_frq_str;
		quint8 d1 = (tmp_frq_ar[2] & 0xF0) >> 4;
		quint8 d2 = tmp_frq_ar[2] & 0x0F;
		quint8 d3 = (tmp_frq_ar[1] & 0xF0) >> 4;
		quint8 d4 = tmp_frq_ar[1] & 0x0F;
		quint8 d5 = (tmp_frq_ar[0] & 0xF0) >> 4;
		quint8 d6 = tmp_frq_ar[0] & 0x0F;
		tmp_frq_str.append(QString::number(d1));
		tmp_frq_str.append(QString::number(d2));
		tmp_frq_str.append(QString::number(d3));
		tmp_frq_str.append(QString::number(d4));
		tmp_frq_str.append(".");
		tmp_frq_str.append(QString::number(d5));
		tmp_frq_str.append(QString::number(d6));
		float tmp_frq = tmp_frq_str.toFloat();
		if (tmp_frq != prd_etalon_list[i])
		{
			res = DRIVER_ERROR;
			toProtocol(QString("Ошибка установки частоты ПРД на ИМСС %1").arg(i + 1));
			break;
		}
		else
		{
			tmp_frq_ar = tmp_state_array.mid(prm_pos, 3);
			d1 = (tmp_frq_ar[2] & 0xF0) >> 4;
			d2 = tmp_frq_ar[2] & 0x0F;
			d3 = (tmp_frq_ar[1] & 0xF0) >> 4;
			d4 = tmp_frq_ar[1] & 0x0F;
			d5 = (tmp_frq_ar[0] & 0xF0) >> 4;
			d6 = tmp_frq_ar[0] & 0x0F;
			tmp_frq_str.clear();
			tmp_frq_str.append(QString::number(d1));
			tmp_frq_str.append(QString::number(d2));
			tmp_frq_str.append(QString::number(d3));
			tmp_frq_str.append(QString::number(d4));
			tmp_frq_str.append(".");
			tmp_frq_str.append(QString::number(d5));
			tmp_frq_str.append(QString::number(d6));
			tmp_frq = tmp_frq_str.toFloat();
			if (tmp_frq != prm_etalon_list[i])
			{
				res = DRIVER_ERROR;
				toProtocol(QString("Ошибка установки частоты ПРМ на ИМСС %1").arg(i + 1));
				break;
			}
		}
	}
	/*Sleep(1000);
	pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
	int check_res = pkmt_.getReport();
	if (check_res)
	{
	toProtocol("Проверка установки режима ИМСС ПР: ошибка получения состояния МЧ ПК-МТ");
	return LOGIC_ERROR;
	}*/

	//res = pkmt_.checkImssConfiguration(arg, 0x00, 100);

	showKsusRackMessages(pkmt_);
	return res;
}
// Done
int MApplication::USTANOVIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1;
	/*
	if(checkOsbArg(arg))
	return ARGUMENT_ERROR;
	*/

	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 7)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 7").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[1].toUInt() < 1 || imss[1].toUInt() > 46)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер линейки, допустимые значения 1-46").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_recive_gs_speed().contains(imss[2].toInt()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС, допустимые значения 60, 300").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_receive_mode_osb().contains(imss[3].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Режим ПР, допустимые значения Узкополосный, Широкополосный").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_clock_speed_shps().contains(imss[4].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Частота ШПС, допустимый значения 4.8, 19.2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_struct_shps_prm().contains(imss[5].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Структура ШПС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_key_shps_prm().contains(imss[6].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Ключ ШПС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	int res;
	for (int i = 0; i<arg.size(); i++)
	{
		QVariantList list;
		list.insert(0, 0x01);
		list.append(arg[i].toList());
		//arg[i] = list;
		pkmt_.sendCommand("Загрузить режимы ИМСС", list);
		res = pkmt_.getReport();
		if (res)
			break;
		//Sleep(500);
	}

	showKsusRackMessages(pkmt_);
	return res;
}
/// Проверка удержания синхронизма
/*
int MApplication::PROVERIT_REZHIMY_IMSS_OSB_impl(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1, int VREMYA_OZHIDANIYA)
{
if (checkKsusRackConnection(pkmt_))
return LOGIC_ERROR;

QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1;

//if(checkOsbArg(arg))
//	return ARGUMENT_ERROR;

if (arg.size() > 3)
{
toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
return ARGUMENT_ERROR;
}
for (int i = 0; i < arg.size(); i++)
{
QVariantList imss = arg[i].toList();
if (imss.size() != 6)
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 6").arg(i + 1));
return ARGUMENT_ERROR;
}
if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
return ARGUMENT_ERROR;
}
if (imss[1].toUInt() < 1 || imss[1].toUInt() > 46)
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер линейки, допустимые значения 1-46").arg(i + 1));
return ARGUMENT_ERROR;
}
if (!pkmt_.get_recive_gs_speed().contains(imss[2].toInt()))
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Скорость ГС, допустимые значения 60, 300").arg(i + 1));
return ARGUMENT_ERROR;
}
if (!pkmt_.get_receive_mode_osb().contains(imss[3].toString()))
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Режим ПР, допустимые значения Узкополосный, Широкополосный").arg(i + 1));
return ARGUMENT_ERROR;
}
if (!pkmt_.get_clock_speed_shps().contains(imss[4].toString()))
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Частота ШПС, допустимый значения 4.8, 19.2").arg(i + 1));
return ARGUMENT_ERROR;
}
if (!pkmt_.get_struct_shps_prm().contains(imss[5].toString()))
{
toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Структура ШПС").arg(i + 1));
return ARGUMENT_ERROR;
}
}

if(VREMYA_OZHIDANIYA < 0 || VREMYA_OZHIDANIYA > 600)
{
toProtocol("Недопустимое значение аргумента Время ожидания");
return ARGUMENT_ERROR;
}

//for(int i=0; i<arg.size(); i++)
//{
//	QVariantList list = arg[i].toList();
//	list.insert(1, 0x01);
//	arg[i] = list;
//}

pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
int check_res = pkmt_.getReport();
if (check_res)
{
toProtocol("Проверка установки режима ИМСС ОСБ: ошибка получения состояния МЧ ПК-МТ");
return LOGIC_ERROR;
}

int res = pkmt_.checkImssConfiguration(arg, 0x01, VREMYA_OZHIDANIYA);
showKsusRackMessages(pkmt_);
return res;
}
*/

/*
int MApplication::ZAGRUZIT_REZHIMY_IMSS_OSB_impl(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1, int VREMYA_OZHIDANIYA)
{
if (checkKsusRackConnection(pkmt_))
return LOGIC_ERROR;

QVariantList arg = NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1;

if(int res = USTANOVIT_REZHIMY_IMSS_OSB(arg))
return res;

return PROVERIT_REZHIMY_IMSS_OSB(arg, 300);
}
*/

int MApplication::OTKLYUCHIT_IMSS(QVariantList NOMER_IMSS1) // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1;

	bool argument_error = false;
	QList<quint8> imss_numbers;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во отключаемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();

		if (imss_number < 1 || imss_number > 3)
		{
			toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			argument_error = true;
		}
		else
		{
			if (i && imss_numbers.contains(imss_number))
			{
				toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
				toProtocol(QString("%1 отключаемый ИМСС: номер ИМСС совпадает с уже заданным ранее").arg(i + 1));
				argument_error = true;
				break;
			}
			else
				imss_numbers << imss_number;
		}
	}
	if (argument_error)
		return ARGUMENT_ERROR;

	int res;
	for (int i = 0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();
		QVariantList parameters;
		parameters << 0x03 << imss_number;
		arg[i] = QVariant(parameters);
		pkmt_.sendCommand("Загрузить режимы ИМСС", parameters);
		res = pkmt_.getReport();
		if (res)
			break;
	}

	/*if(res)
	{
	Sleep(1000);
	pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
	int check_res = pkmt_.getReport();
	if (check_res)
	{
	toProtocol("Проверка установки режима ИМСС не используется: ошибка получения состояния МЧ ПК-МТ");
	return LOGIC_ERROR;
	}
	res = pkmt_.checkImssConfiguration(arg, 0x03, 100);
	}*/

	showKsusRackMessages(pkmt_);
	return res;
}
// Done
int MApplication::ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1;

	bool argument_error = false;
	if (arg.size() > 9)
	{
		toProtocol("Недопустимое количество каналов, не более 9");
		argument_error = true;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList channel = arg[i].toList();

		if (channel.size() > 5)
		{
			toProtocol(QString("%1 канал: недопустимое количество аргументов, должно быть 5").arg(i + 1));
			argument_error = true;
		}
		if (!pkmt_.get_channel_type().contains(channel[0].toString()))
		{
			toProtocol(QString("%1 канал: недопустимое значение аргумента Тип канала").arg(i + 1));
			argument_error = true;
		}
		if (channel[1].toUInt() < 1 || channel[1].toUInt() > 3)
		{
			toProtocol(QString("%1 канал: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			argument_error = true;
		}
	}
	if (argument_error)
		return ARGUMENT_ERROR;

	pkmt_.sendCommand("Загрузить данные каналов", arg);
	int res = pkmt_.getReport();

	/*if(res)
	{
	//pkmt_.sendCommand("Передать информацию о каналах");
	//res = pkmt_.getReport();
	pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
	pkmt_.getReport();
	//res = pkmt_.processChannelsData;
	}*/

	showKsusRackMessages(pkmt_);
	return res;
}

/*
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

int MApplication::NACHAT_PRIEM_PI8_impl()
{
if(checkKsusRackConnection(pkmt_))
return LOGIC_ERROR;

return NOT_IMPLEMENTED;
}

int MApplication::ZAVERSHIT_PRIEM_PI8_impl()
{
if(checkKsusRackConnection(pkmt_))
return LOGIC_ERROR;

return NOT_IMPLEMENTED;
}
*/

int MApplication::USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList NOMER_IMSS1)  // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1;

	bool argument_error = false;
	QList<quint8> imss_numbers;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во отключаемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();

		if (imss_number < 1 || imss_number > 3)
		{
			toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			argument_error = true;
		}
		else
		{
			if (i && imss_numbers.contains(imss_number))
			{
				toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
				toProtocol(QString("%1 отключаемый ИМСС: номер ИМСС совпадает с уже заданным ранее").arg(i + 1));
				argument_error = true;
				break;
			}
			else
				imss_numbers << imss_number;
		}
	}
	if (argument_error)
		return ARGUMENT_ERROR;

	int res;
	for (int i = 0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();
		QVariantList parameters;
		parameters << 0x02 << imss_number;
		arg[i] = QVariant(parameters);
		pkmt_.sendCommand("Загрузить режимы ИМСС", parameters);
		res = pkmt_.getReport();
		if (res)
			break;
	}

	/*if (res)
	{
	Sleep(5000);
	pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
	int check_res = pkmt_.getReport();
	if (check_res)
	{
	toProtocol("Проверка установки режима ИМСС не используется: ошибка получения состояния МЧ ПК-МТ");
	return LOGIC_ERROR;
	}
	res = pkmt_.checkImssConfiguration(arg, 0x02, 100);
	}*/

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1;

	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемый ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 5)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 5").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[4].toList().size() > 255)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Каналы").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	int res = 0;
	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Начать комплексную проверку", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	QVariantList arg = NOMER_IMSS1;

	bool argument_error = false;
	QList<quint8> imss_numbers;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во отключаемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();

		if (imss_number < 1 || imss_number > 3)
		{
			toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			argument_error = true;
		}
		else
		{
			if (i && imss_numbers.contains(imss_number))
			{
				toProtocol(QString("%1 отключаемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
				toProtocol(QString("%1 отключаемый ИМСС: номер ИМСС совпадает с уже заданным ранее").arg(i + 1));
				argument_error = true;
				break;
			}
			else
				imss_numbers << imss_number;
		}
	}
	if (argument_error)
		return ARGUMENT_ERROR;

	int res;
	for (int i = 0; i<arg.size(); i++)
	{
		quint8 imss_number = arg[i].toUInt();
		QVariantList param; 
		param << imss_number;
		pkmt_.sendCommand("Остановить комплексную проверку", param);
		res = pkmt_.getReport();
		//if (res)
		//	break;
	}

	showKsusRackMessages(pkmt_);
	return res;
}

/*
int MApplication::POLUCHIT_REZULTATY_KOMPLEKSNOJ_PROVERKI(QVariantList& IMYA_MASSIVA, int VREMYA_OZHIDANIYA) //Done, проверить
{
	IMYA_MASSIVA.clear();
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res = 0;
	QString buf_string;

	pkmt_.sendCommand("Получить от МЧ ПК-МТ текстовое сообщение");
	res = pkmt_.getReport();
	if (res)
	{
		toProtocol("Ошибка при получении текстового сообщения МЧ ПК-МТ");
		showKsusRackMessages(pkmt_);
		return res;
	}

	buf_string = pkmt_.get_last_text_message();
	foreach(QString buf, buf_string.split(";", QString::SkipEmptyParts))
		IMYA_MASSIVA.append(buf.toUInt());

	showKsusRackMessages(pkmt_);
	return res;
}
*/
int MApplication::POLUCHIT_SOST_PK_MT(QVariantList& IMYA_MASSIVA)
{
	IMYA_MASSIVA.clear();
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res = 0;
	pkmt_.sendCommand("Передать информацию о состоянии МЧ ПК-МТ");
	res = pkmt_.getReport();
	if (res)
	{
		toProtocol("Ошибка при получении состояния МЧ ПК-МТ");
		showKsusRackMessages(pkmt_);
		return res;
	}

	QVariantList buf_list;
	QByteArray buf_array = pkmt_.get_PK_MT_state();
	for (int i = 0; i < buf_array.size(); i++)
	{
		quint8 buf_byte = buf_array[i];
		buf_list.append(buf_byte);
	}
	IMYA_MASSIVA = buf_list;

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::USTANOVIT_DLINU_TESTA(QVariantList NOMER_IMSS1_DLINA_TESTA1) // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res;

	QVariantList arg = NOMER_IMSS1_DLINA_TESTA1;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_test_length().contains(imss[1].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Длина теста").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Установить длину теста", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::USTANOVIT_TIP_IDCK(QVariantList NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1) // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res;

	QVariantList arg = NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИДЦК").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_sequence_type().contains(imss[1].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Тип последовательности").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Установить параметры ИДЦК", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1) // Done
{
	// крэш клиента при вводе параметра затухания, вещественное число
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res;

	QVariantList arg = NOMER_IMSS1_VELICHINA_ZATUXANIYA1;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[1].toFloat() > 31.5)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Величина затухания").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Установить затухание на выходе ИМСС", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1) // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res;

	QVariantList arg = NOMER_IMSS1_VELICHINA_ZATUXANIYA1;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во отключаемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[1].toUInt() > 45)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Величина затухания").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Установить затухание на выходе БПР 0917-70", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1) // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res;

	QVariantList arg = NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_ref_signal_state().contains(imss[1].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Состояние опорного сигнала").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Управление опорным сигналом БПЧ ПРД", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1) // Done
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res;

	QVariantList arg = NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1;
	if (arg.size() > 3)
	{
		toProtocol("Максимальное кол-во настраиваемых ИМСС - 3");
		return ARGUMENT_ERROR;
	}
	for (int i = 0; i < arg.size(); i++)
	{
		QVariantList imss = arg[i].toList();
		if (imss.size() != 2)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое количество аргументов, должно быть 2").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (imss[0].toUInt() < 1 || imss[0].toUInt() > 3)
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Номер ИМСС").arg(i + 1));
			return ARGUMENT_ERROR;
		}
		if (!pkmt_.get_ref_signal_state().contains(imss[1].toString()))
		{
			toProtocol(QString("%1 настраиваемый ИМСС: недопустимое значение аргумента Состояние опорного сигнала").arg(i + 1));
			return ARGUMENT_ERROR;
		}
	}

	for (int i = 0; i < arg.size(); i++)
	{
		pkmt_.sendCommand("Управление опорным сигналом БПР 0917-70", arg[i].toList());
		res = pkmt_.getReport();
		if (res)
			break;
	}
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::POLUCHIT_DANNYE_PI8(QString IMYA_FAJLA, QString REZHIM_ZAPISI, int PERIODICHNOST_OPROSA)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res = 0;
	QMap <QString, bool> PI8_write_mode_map;
	PI8_write_mode_map.insert("перезапись", false);
	PI8_write_mode_map.insert("дозапись", true);
	pkmt_.Set_PI8_write_mode(PI8_write_mode_map.value(REZHIM_ZAPISI));
	pkmt_.Set_PI8_timer_interval(PERIODICHNOST_OPROSA * 1000);
		
	pkmt_.Set_PI8_full_file_name(QCoreApplication::applicationDirPath() + QString("/ПИ8/%1.bin").arg(IMYA_FAJLA));
	pkmt_.startTimer();

	/*
	int res = 0;
	pkmt_.sendCommand("Получить данные ПИ8");
	res = pkmt_.getReport(9000);

	QByteArray pi8_data;
	pi8_data = pkmt_.get_last_PI8_data();
	//toProtocol(pi8_data);
	QString full_file_name = QCoreApplication::applicationDirPath() + QString("/%1.bin").arg(IMYA_FAJLA);
	QFile file_pi8(full_file_name);
	if (!file_pi8.open(QIODevice::WriteOnly))
	{
		toProtocol("Ошибка открытия файла для данных ПИ8");
		return ARGUMENT_ERROR;
	}
	file_pi8.write(pi8_data);
	file_pi8.close();
	*/
	
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::OSTANOVIT_PRIYOM_DANNYX_PI8()
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res = 0;

	pkmt_.stopPTimer();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::OTKLYUCHIT_PEVM_PK_MT()
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	pkmt_.sendCommand("Выключить ПЭВМ МЧ ПК-МТ");
	int res = pkmt_.getReport();

	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::USTANOVIT_CHASTOTU_BPR(int CHASTOTA_BPR)
{
	if (checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;
	int res = 0;
	if (CHASTOTA_BPR < 900000 || CHASTOTA_BPR > 1700000)
	{
		toProtocol("Недопустимое значение частоты БПР");
		return ARGUMENT_ERROR;
	}
	QVariantList arg;
	arg.append(CHASTOTA_BPR);
	pkmt_.sendCommand("Управление частотой БПР 0917-70", arg);
	res = pkmt_.getReport();
	showKsusRackMessages(pkmt_);
	return res;
}