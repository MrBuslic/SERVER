#include "application.h"

int MApplication::PODKLYUCHIT_PK_SEP()
{
//	int res = pksep_.sendCommand("connect", true);
	QVariantList arg_temp;
	arg_temp.append("connect"); //Эта и предыдущая строчки добавлены, чтобы проект собирался
	int res = sep_.sendCommand("connect", arg_temp, true);

	QVariantList arg;
	arg.append("stat");
//	if (pksep_.sendCommand("stat", true, arg))
	if (sep_.sendCommand("stat", arg, true))
		toProtocol("Ошибка запроса состояния ПК-СЭП");
//	res = pksep_.checkConnectedDevices();
	res = sep_.checkConnectedDevices();
	if(res)
	{
		OTKLYUCHIT_PK_SEP();
		toProtocol("Соединение с ПК-СЭП разорвано");
	}
	
	return res;
}

int MApplication::OTKLYUCHIT_PK_SEP()
{
//	return pksep_.sendCommand("disconnect", true);;
	QVariantList arg_temp;
	arg_temp.append("connect"); //Эта и предыдущая строчки добавлены, чтобы проект собирался
	return sep_.sendCommand("disconnect", arg_temp, true);
}

int MApplication::PODAT_PIT_SHA1140()
{
//	if (checkKsusRackConnection(pksep_))
	if(checkKsusRackConnection(sep_))
		return LOGIC_ERROR;
	QVariantList arg;
	arg.append("outp:stat 1");
//	int res = pksep_.sendCommand("outp:stat 1", true, arg);
	int res = sep_.sendCommand("outp:stat 1", arg, true);
	arg.clear();
	arg.append("stat");
	if (sep_.sendCommand("stat", arg, true))
//	if (pksep_.sendCommand("stat", true, arg))
		toProtocol("Ошибка запроса состояния ПК-СЭП");
	
	QStringList sep_new_state = sep_.get_new_state();
//	QStringList sep_new_state = pksep_.get_new_state();
	if (sep_new_state[4].toInt() == 0)
	{
		toProtocol("Ошибка ПК-СЭП при подаче питания ша1140");
		res = DRIVER_ERROR;
	}
	return res;
}

int MApplication::SNYAT_PIT_SHA1140()
{
	if (checkKsusRackConnection(sep_))
//	if (checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;
	QVariantList arg;
	arg.append("outp:stat 0");
//	int res = pksep_.sendCommand("outp:stat 0", true, arg);
	int res = sep_.sendCommand("outp:stat 0", arg, true);
	if (res)
	{
		toProtocol("Ошибка при получении состояния ПК-СЭП при подаче питания ША1140");
		return res;
	}
	QStringList sep_new_state = sep_.get_new_state();
//	QStringList sep_new_state = pksep_.get_new_state();
	if (sep_new_state[4].toInt() == 1)
	{
		toProtocol("Ошибка ПК-СЭП при подаче питания ША1140");
		res = DRIVER_ERROR;
	}
	return res;
}

int MApplication::IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE)
{
	//if (checkKsusRackConnection(pksep_))
	if(checkKsusRackConnection(sep_))
		return LOGIC_ERROR;

	int res = 0;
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
	
	QVariantList arg;
	arg.insert(0, QString(":chan1:volt ").append(configuration[0]));
//	if (pksep_.sendCommand(QString(":chan1:volt ").append(configuration[0]), true, arg))
	if (sep_.sendCommand(QString(":chan1:volt ").append(configuration[0]), arg, true))
	{
		toProtocol("Ошибка при изменении напряжения в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	arg.insert(0, QString(":chan1:curr ").append(configuration[1]));
	if (sep_.sendCommand(QString(":chan1:curr ").append(configuration[1]), arg, true))
//	if (pksep_.sendCommand(QString(":chan1:curr ").append(configuration[1]), true, arg))
	{
		toProtocol("Ошибка при изменении тока в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	arg.insert(0, QString(":chan1:prot:curr ").append(configuration[2]));
	if (sep_.sendCommand(QString(":chan1:prot:curr ").append(configuration[2]), arg, true))
//	if (pksep_.sendCommand(QString(":chan1:prot:curr ").append(configuration[2]), true, arg))
	{
		toProtocol("Ошибка при изменении параметра защиты по току в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
	arg.insert(0, QString(":chan1:prot:volt ").append(configuration[3]));
	if (sep_.sendCommand(QString(":chan1:prot:volt ").append(configuration[3]), arg, true))
//	if (pksep_.sendCommand(QString(":chan1:prot:volt ").append(configuration[3]), true, arg))
	{
		toProtocol("Ошибка при изменении параметра перенапряжения в конфигурации ПК-СЭП");
		return DRIVER_ERROR;
	}
//	res = pksep_.checkConfigurationCommand(configuration);
	res = sep_.checkConfigurationCommand(configuration);
	return res;
}

int MApplication::CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA)
{
	IMYA_MASSIVA.clear();
	
	if (checkKsusRackConnection(sep_))
//	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;
	QVariantList arg;
	arg.append("stat");
//	int res = pksep_.sendCommand("stat", true, arg);
	int res = sep_.sendCommand("stat", arg, true);
	
	QStringList sep_state = sep_.get_new_state();
//	QStringList sep_state = pksep_.get_new_state();
	sep_state.removeAll("True");
	for(int i=0; i<sep_state.size(); i++)
		IMYA_MASSIVA.append(sep_state[i]);

	return res;
}