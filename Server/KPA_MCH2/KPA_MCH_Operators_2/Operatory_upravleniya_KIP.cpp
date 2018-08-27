#include "application.h"
#include "QtCore/qmath.h"

int MApplication::PODKLYUCHIT_PRIBOR(QString IMYA_PRIBORA)
{
	if (!instruments_map_.contains(IMYA_PRIBORA))
	{
		toProtocol(QString("Ошибка подключения прибора \"1%\", прибора с таким именем нет в списке").arg(IMYA_PRIBORA));
		return ksus_rack_codes::error;
	}
	return instruments_map_.value(IMYA_PRIBORA)->sendCommand("connect");
}

int MApplication::OTKLYUCHIT_PRIBOR(QString IMYA_PRIBORA)
{
	if (!instruments_map_.contains(IMYA_PRIBORA))
	{
		toProtocol(QString("Ошибка отключения прибора \"1%\", прибора с таким именем нет в списке").arg(IMYA_PRIBORA));
		return ksus_rack_codes::error;
	}
	return instruments_map_.value(IMYA_PRIBORA)->sendCommand("disconnect");
}

int MApplication::DOBAVIT_PRIBOR(QString IMYA_PRIBORA, QString SETEVOJ_ADRES, int PORT)
{
	return addInstrument(IMYA_PRIBORA, SETEVOJ_ADRES, PORT);
}

int MApplication::UDALIT_PRIBOR(QString IMYA_PRIBORA)
{
	if (!instruments_map_.contains(IMYA_PRIBORA))
	{
		toProtocol(QString("Ошибка удаления прибора \"1%\", прибора с таким именем нет в списке").arg(IMYA_PRIBORA));
		return ksus_rack_codes::error;
	}
	return removeInstrument(IMYA_PRIBORA);
}

int MApplication::ZAGRUZIT_KOMANDU(QString IMYA_PRIBORA, QString KOMANDA, int VREMYA_OZHIDANIYA)
{
	if (instruments_map_.contains(IMYA_PRIBORA))
	{
		bool need_report_;
		if (KOMANDA.contains("?"))
			need_report_ = true;
		else
			need_report_ = false;
		QVariantList arg;
		arg.insert(0, KOMANDA);
		int res = instruments_map_.value(IMYA_PRIBORA)->sendCommand(KOMANDA, arg, 0, false, need_report_, VREMYA_OZHIDANIYA * 1000);
		return res;
	}
	else
	{
		toProtocol(QString("Ошибка отправки команды \"1%\", прибора с таким именем нет в списке").arg(IMYA_PRIBORA));
		return ksus_rack_codes::error;
	}
}

int MApplication::POLUCHIT_SOOBSHHENIE(QString IMYA_PRIBORA, QVariantList& IMYA_STROKI)
{
	if (!instruments_map_.contains(IMYA_PRIBORA))
	{
		toProtocol(QString("Ошибка отправки команды \"1%\", прибора с таким именем нет в списке").arg(IMYA_PRIBORA));
		return ksus_rack_codes::error;
	}
	IMYA_STROKI.clear();
	IMYA_STROKI.append(instruments_map_.value(IMYA_PRIBORA)->get_message());
	return ksus_rack_codes::success;
}

int MApplication::USTANOVIT_MARKER(QString IMYA_PRIBORA, int NOMER_MARKERA, double SMESHHENIE_CHASTOTY, int CENTRALNAYA_CHASTOTA)
{
	if (!instruments_map_.contains(IMYA_PRIBORA))
	{
		toProtocol(QString("Ошибка отправки команды \"1%\", прибора с таким именем нет в списке").arg(IMYA_PRIBORA));
		return ksus_rack_codes::error;
	}

	QString marker_command = QString(":CALC:MARK%1:MODE POS").arg(QString::number(NOMER_MARKERA));
	QVariantList arg;
	arg.insert(0, marker_command);
	int res = instruments_map_.value(IMYA_PRIBORA)->sendCommand(marker_command, arg, 0, false, false, 30000);
	if (res)
		return res;
	instruments_map_.value(IMYA_PRIBORA)->smartSleep(500);
	marker_command.clear();
	marker_command = QString(":CALC:MARK%1:STAT ON").arg(QString::number(NOMER_MARKERA));
	arg.insert(0, marker_command);
	res = instruments_map_.value(IMYA_PRIBORA)->sendCommand(marker_command, arg, 0, false, false, 30000);
	if (res)
		return res;
	instruments_map_.value(IMYA_PRIBORA)->smartSleep(500);
	double marker_freq = instruments_map_.value(IMYA_PRIBORA)->get_freq(CENTRALNAYA_CHASTOTA) + SMESHHENIE_CHASTOTY;
	marker_command.clear();
	marker_command = QString(":CALC:MARK%1:X %2MHz").arg(QString::number(NOMER_MARKERA)).arg(QString::number(marker_freq));
	arg.insert(0, marker_command);
	res = instruments_map_.value(IMYA_PRIBORA)->sendCommand(marker_command, arg, 0, false, false, 30000);
	return res;
}

//int MApplication::IZMERIT_MOSHHNOST(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int POLOSA, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM)
//{
//	bool argument_error = false;
//	if(TRAKT != "МТ" && TRAKT != "АТ")	
//	{
//		toProtocol("Недопустимое значение аргумента ТРАКТ");
//		argument_error = true;
//	}
//	if(!freq_table_.contains(CHASTOTA))	
//	{
//		toProtocol("Недопустимое значение аргумента ЧАСТОТА");
//		argument_error = true;
//	}
//	if(SMESHHENIE < 0 || SMESHHENIE > 1000)	
//	{
//		toProtocol("Недопустимое значение аргумента СМЕЩЕНИЕ");
//		argument_error = true;
//	}
//	if(POLOSA < 1 || POLOSA > 400)	
//	{
//		toProtocol("Недопустимое значение аргумента ПОЛОСА");
//		argument_error = true;
//	}
//	if(ATTENYUACIYA < 0 || ATTENYUACIYA > 70)	
//	{
//		toProtocol("Недопустимое значение аргумента АТТЕНЮАЦИЯ");
//		argument_error = true;
//	}
//	if(KOL_VO_IZMERENIJ < 1 || KOL_VO_IZMERENIJ > 500)	
//	{
//		toProtocol("Недопустимое значение аргумента КОЛ_ВО_ИЗМЕРЕНИЙ");
//		argument_error = true;
//	}
//	if(!unit_list_.contains(EDINICA_IZM))	
//	{
//		toProtocol("Недопустимое значение аргумента ЕДИНИЦА_ИЗМ");
//		argument_error = true;
//	}
//	if(argument_error)
//		return ARGUMENT_ERROR;
//
//	E4440A * e4440a = nullptr;
//	if(TRAKT == "МТ")
//		e4440a = &e4440a_m_;
//	else
//		e4440a = &e4440a_a_;
//
//	toProtocol("Настройка анализатора спектра...");
//	// Блокировка клавиш управления анализатором спектра
//	if(e4440a->sendCommand("syst:klock 1", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка единиц измерения
//	if(e4440a->sendCommand(QString("unit:pow %1").arg(unit_list_.value(EDINICA_IZM)), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Включение анализатора спектра в режим измерения мощности
//	if(e4440a->sendCommand("conf:chp", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка количества измерений для усреднения
//	if(e4440a->sendCommand(QString("chp:aver:count %1").arg(KOL_VO_IZMERENIJ), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Включение режима непрерывных измерений
//	if(e4440a->sendCommand("init:cont on", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка центральной частоты измерения
//	if(e4440a->sendCommand(QString("freq:cent %1 mhz").arg(freq_table_.value(CHASTOTA) + SMESHHENIE), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//	
//	// Установка полосы измерений
//	if(e4440a->sendCommand(QString("chp:band:int %1 mhz").arg(POLOSA), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка входного аттенюатора АС на указанное значение
//	if(e4440a->sendCommand(QString("pow:att %1").arg(ATTENYUACIYA), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	toProtocol("Измерение мощности...");
//	// Снятие измеряемой величины
//	if(e4440a->sendCommand("fetch:chp:chp?", true, 500000))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	double result = e4440a->get_message().toDouble();
//	if(unit_list_.value(EDINICA_IZM) == "w")
//	{
//		result *= qPow(10, ZATUXANIE/10);
//		if(EDINICA_IZM == "мВт")
//			result *= 1000;
//	}
//	else if(unit_list_.value(EDINICA_IZM) == "dbm")
//	{
//		result += ZATUXANIE;
//		if(EDINICA_IZM == "дБ")
//			result -= 30;
//	}
//
//	QString result_str = QString::number(result, 'g', 4);
//
//	toProtocol("Установка анализатора спектра в исходное состояние...");
//	// Отключение режима измерения мощности
//	if(e4440a->sendCommand("conf:san", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка ширины полосы - 400 МГц
//	if(e4440a->sendCommand("freq:span 400 mhz", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	if(e4440a->sendCommand("sens:det:func aver", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Отключение блокировки клавиш управления анализатором спектра
//	if(e4440a->sendCommand("syst:klock 0", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	//showKsusRackMessages(*e4440a);
//	IMYA_PEREM = result_str.toDouble();
//
//	return SUCCESS;
//}
//
//int MApplication::IZMERIT_UROVEN(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM)
//{
//	bool argument_error = false;
//	if(TRAKT != "МТ" && TRAKT != "АТ")	
//	{
//		toProtocol("Недопустимое значение аргумента ТРАКТ");
//		argument_error = true;
//	}
//	if(!freq_table_.contains(CHASTOTA))	
//	{
//		toProtocol("Недопустимое значение аргумента ЧАСТОТА");
//		argument_error = true;
//	}
//	if(SMESHHENIE < 0 || SMESHHENIE > 1000)	
//	{
//		toProtocol("Недопустимое значение аргумента СМЕЩЕНИЕ");
//		argument_error = true;
//	}
//	if(ATTENYUACIYA < 0 || ATTENYUACIYA > 70)	
//	{
//		toProtocol("Недопустимое значение аргумента АТТЕНЮАЦИЯ");
//		argument_error = true;
//	}
//	if(KOL_VO_IZMERENIJ < 1 || KOL_VO_IZMERENIJ > 500)	
//	{
//		toProtocol("Недопустимое значение аргумента КОЛ_ВО_ИЗМЕРЕНИЙ");
//		argument_error = true;
//	}
//	if(!unit_list_.contains(EDINICA_IZM))	
//	{
//		toProtocol("Недопустимое значение аргумента ЕДИНИЦА_ИЗМ");
//		argument_error = true;
//	}
//	if(argument_error)
//		return ARGUMENT_ERROR;
//
//	E4440A * e4440a = nullptr;
//	if(TRAKT == "МТ")
//		e4440a = &e4440a_m_;
//	else
//		e4440a = &e4440a_a_;
//
//	toProtocol("Настройка анализатора спектра...");
//	// Блокировка клавиш управления анализатором спектра
//	if(e4440a->sendCommand("syst:klock 1", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка единиц измерения
//	if(e4440a->sendCommand(QString("unit:pow %1").arg(unit_list_.value(EDINICA_IZM)), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Включение 1ого маркера
//	if(e4440a->sendCommand("calc:mark1:mode pos", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Включение режима непрерывных измерений
//	if(e4440a->sendCommand("init:cont on", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка центральной частоты измерения
//	if(e4440a->sendCommand(QString("calc:mark1:x %1 mhz").arg(freq_table_.value(CHASTOTA) + SMESHHENIE), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка входного аттенюатора АС на указанное значение
//	if(e4440a->sendCommand(QString("pow:att %1").arg(ATTENYUACIYA), false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	toProtocol("Измерение уровня сигнала...");
//	double result = 0;
//	for(int i=0; i<KOL_VO_IZMERENIJ; i++)
//	{
//		// Снятие измеряемой величины
//		if(e4440a->sendCommand("calc:mark1:y?", true, 500000))
//		{
//			//showKsusRackMessages(*e4440a);
//			return DRIVER_ERROR;
//		}
//		result += e4440a->get_message().toDouble();
//	}
//	result /= KOL_VO_IZMERENIJ;
//
//	if(unit_list_.value(EDINICA_IZM) == "w")
//	{
//		result *= qPow(10, ZATUXANIE/10);
//		if(EDINICA_IZM == "мВт")
//			result *= 1000;
//	}
//	else if(unit_list_.value(EDINICA_IZM) == "dbm")
//	{
//		result += ZATUXANIE;
//		if(EDINICA_IZM == "дБ")
//			result -= 30;
//	}
//
//	QString result_str = QString::number(result, 'g', 4);
//
//	toProtocol("Установка анализатора спектра в исходное состояние...");
//	// Отключение маркера
//	if(e4440a->sendCommand("calc:mark:aoff", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Установка ширины полосы - 400 МГц
//	if(e4440a->sendCommand("freq:span 400 mhz", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Включение усреднения отображаемых значений
//	if(e4440a->sendCommand("sens:det:func aver", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	// Отключение блокировки клавиш управления анализатором спектра
//	if(e4440a->sendCommand("syst:klock 0", false))
//	{
//		//showKsusRackMessages(*e4440a);
//		return DRIVER_ERROR;
//	}
//
//	//showKsusRackMessages(*e4440a);
//	IMYA_PEREM = result_str.toDouble();
//
//	return SUCCESS;
//}