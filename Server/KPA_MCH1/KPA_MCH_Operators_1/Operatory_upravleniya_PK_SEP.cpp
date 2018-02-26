#include "application.h"

int MApplication::PODKLYUCHIT_PK_SEP()
{
	//int res;
	//if(pksep_.connectToRack())
	//	res = DRIVER_ERROR;
	//else {
	//	res = pksep_.checkConnectedDevices();
	//	if(res) {
	//		showKsusRackMessages(pksep_);
	//		OTKLYUCHIT_PK_SEP();
	//		toProtocol("Соединение с ПК-СЭП разорвано");
	//	}
	//}
	//showKsusRackMessages(pksep_);
	//return res;
	return 0;
}

int MApplication::OTKLYUCHIT_PK_SEP()
{
	pksep_.Stop_Ping_timer();
	/*int res = pksep_.disconnectFromRack();
	showKsusRackMessages(pksep_);
	return res;*/
	return 0;
}

int MApplication::PODAT_PIT_SHA1140()
{
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;
	/*pksep_.sendCommand("outp:stat 1");
	int res = pksep_.getReport();
	if (res)
	{
		toProtocol("Ошибка при получении состояния ПК-СЭП при подаче питания ША1140");
		showKsusRackMessages(pksep_);
		return res;
	}
	QStringList sep_new_state = pksep_.get_new_state();
	if (sep_new_state[4].toInt() == 0)
	{
		toProtocol("Ошибка ПК-СЭП при подаче питания ША1140");
		res = DRIVER_ERROR;
	}
	
	showKsusRackMessages(pksep_);
	return res;*/
}

int MApplication::SNYAT_PIT_SHA1140()
{
	if (checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;
	//pksep_.sendCommand("outp:stat 0");
	//int res = pksep_.getReport();
	//if (res)
	//{
	//	toProtocol("Ошибка при получении состояния ПК-СЭП при подаче питания ША1140");
	//	showKsusRackMessages(pksep_);
	//	return res;
	//}
	//QStringList sep_new_state = pksep_.get_new_state();
	//if (sep_new_state[4].toInt() == 1)
	//{
	//	toProtocol("Ошибка ПК-СЭП при подаче питания ША1140");
	//	res = DRIVER_ERROR;
	//}

	//showKsusRackMessages(pksep_);
	//return res;
}

int MApplication::IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE)
{
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;

	/*int res = 0;
	bool argument_error = false;
	if(NAPRYAZHENIE < 24.0 || NAPRYAZHENIE > 30.0) {
		toProtocol("Недопустимое значение аргумента НАПРЯЖЕНИЕ");
		argument_error = true;
	}
	if(TOK < 15 || TOK > 30) {
		toProtocol("Недопустимое значение аргумента ТОК");
		argument_error = true;
	}
	if(ZASHHITA_PO_TOKU != "ВКЛ" && ZASHHITA_PO_TOKU != "ВЫКЛ") {
		toProtocol("Недопустимое значение аргумента ЗАЩИТА_ПО_ТОКУ");
		argument_error = true;
	}
	if(PERENAPRYAZHENIE < 24.0 || PERENAPRYAZHENIE > 30.0) {
		toProtocol("Недопустимое значение аргумента ПЕРЕНАПРЯЖЕНИЕ");
		argument_error = true;
	}
	if(argument_error)
		return ARGUMENT_ERROR;

	QStringList configuration;
	configuration.append(QString::number(NAPRYAZHENIE, 'f', 1));
	configuration.append(QString::number(TOK));
	configuration[1].append(".0");
	configuration.append(ZASHHITA_PO_TOKU == "ВКЛ" ? "1" : "0");
	configuration.append(QString::number(PERENAPRYAZHENIE));
	configuration[3].append(".0");
	
	pksep_.sendCommand(QString(":chan1:volt ").append(configuration[0]));
	if (pksep_.getReport()) 
	{
		toProtocol("Ошибка при изменении напряжения в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	pksep_.sendCommand(QString(":chan1:curr ").append(configuration[1]));
	if (pksep_.getReport())
	{
		toProtocol("Ошибка при изменении тока в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	pksep_.sendCommand(QString(":chan1:prot:curr ").append(configuration[2]));
	if (pksep_.getReport())
	{
		toProtocol("Ошибка при изменении параметра защиты по току в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	pksep_.sendCommand(QString(":chan1:prot:volt ").append(configuration[3]));
	if (pksep_.getReport())
	{
		toProtocol("Ошибка при изменении параметра перенапряжения в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	res = pksep_.checkConfigurationCommand(configuration);
	showKsusRackMessages(pksep_);
	return res;*/
}

int MApplication::CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA)
{
	IMYA_MASSIVA.clear();
	
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;
	int res;
	/*pksep_.sendCommand("stat");
	res = pksep_.getReport();
		
	QStringList sep_state = pksep_.get_new_state();
	sep_state.removeAll("True");
	for(int i=0; i<sep_state.size(); i++)
		IMYA_MASSIVA.append(sep_state[i]);
	
	showKsusRackMessages(pksep_);*/
	return res;
}