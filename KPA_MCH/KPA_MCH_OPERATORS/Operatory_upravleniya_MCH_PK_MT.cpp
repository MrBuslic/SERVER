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

int MApplication::NACHALO_RABOTY_PK_MT_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	int res;
	pkmt_.sendCommand("Начало работы");
	res = pkmt_.getReport();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAVERSHENIE_RABOTY_PK_MT_impl()
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	int res;
	pkmt_.sendCommand("Завершение работы");
	res = pkmt_.getReport();
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAGRUZIT_REZHIMY_IMSS_PR_impl(int NOMER_IMSS, double CHASTOTA_PRD, double SKOROST_GS_PRD, double CHASTOTA_PRM, double SKOROST_GS_PRM, QString DEKODER) 
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	bool argument_error = false;
	if(NOMER_IMSS < 1 || NOMER_IMSS > 3) {
		toProtocol("Недопустимое значение аргумента Номер ИМСС");
		argument_error = true;
	}
	if(CHASTOTA_PRD < 7937 || CHASTOTA_PRD > 7973) {
		toProtocol("Недопустимое значение аргумента Частота ПРД");
		argument_error = true;
	}
	if(!pkmt_.get_gs_speed_pr().contains(SKOROST_GS_PRD)) {
		toProtocol("Недопустимое значение аргумента Скорость ГС ПРД");
		argument_error = true;
	}
	if(CHASTOTA_PRM < 7497 || CHASTOTA_PRM > 7533) {
		toProtocol("Недопустимое значение аргумента Частота ПРМ");
		argument_error = true;
	}
	if(!pkmt_.get_gs_speed_pr().contains(SKOROST_GS_PRM)) {
		toProtocol("Недопустимое значение аргумента Скорость ГС ПРМ");
		argument_error = true;
	}
	if(!pkmt_.get_decoder().contains(DEKODER)) {
		toProtocol("Недопустимое значение аргумента Декодер");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	pkmt_.sendCommand("Загрузить режимы ИМСС", NOMER_IMSS, CHASTOTA_PRD, SKOROST_GS_PRD, CHASTOTA_PRM, SKOROST_GS_PRM, DEKODER);
	res = pkmt_.getReport();
	if(!res)
		res = pkmt_.checkImssConfiguration(true);
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::ZAGRUZIT_REZHIMY_IMSS_OSB_impl(int NOMER_IMSS, int NOMER_LIN, int SKOROST_GS, QString REZHIM_PR, double CHASTOTA_SHPS, int KLYUCH_SHPS, QString STRUKTURA_SHPS)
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
	if(!pkmt_.get_gs_speed_osb().contains(SKOROST_GS)) {
		toProtocol("Недопустимое значение аргумента Скорость ГС");
		argument_error = true;
	}
	if(!pkmt_.get_receive_mode_osb().contains(REZHIM_PR)) {
		toProtocol("Недопустимое значение аргумента Режим ПР");
		argument_error = true;
	}
	if(!pkmt_.get_clock_speed_shps().contains(CHASTOTA_SHPS)) {
		toProtocol("Недопустимое значение аргумента Частота ШПС");
		argument_error = true;
	}
	if(KLYUCH_SHPS < 1 || KLYUCH_SHPS > 16) {
		toProtocol("Недопустимое значение аргумента Ключ ШПС");
		argument_error = true;
	}
	if(!pkmt_.get_shps_struct().contains(STRUKTURA_SHPS)) {
		toProtocol("Недопустимое значение аргумента Структура ШПС");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	int res;
	pkmt_.sendCommand("Загрузить режимы ИМСС", NOMER_IMSS, NOMER_LIN, SKOROST_GS, REZHIM_PR, CHASTOTA_SHPS, KLYUCH_SHPS, STRUKTURA_SHPS);
	res = pkmt_.getReport();
	if(!res)
		res = pkmt_.checkImssConfiguration(false);
	showKsusRackMessages(pkmt_);
	return res;
}

int MApplication::OTKLYUCHIT_IMSS_impl(int NOMER_IMSS)
{
	if(checkKsusRackConnection(pkmt_))
		return LOGIC_ERROR;

	if(NOMER_IMSS < 1 || NOMER_IMSS > 3) {
		toProtocol("Недопустимое значение аргумента Номер ИМСС");
		return ARGUMENT_ERROR;
	}

	int res;
	pkmt_.sendCommand("Загрузить режимы ИМСС", NOMER_IMSS);
	res = pkmt_.getReport();
	if(!res)
		res = pkmt_.checkImssConfiguration(true);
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

		if(channel.size() < 7) {
			toProtocol(QString("%1 канал: недостаточно аргументов").arg(i+1));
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