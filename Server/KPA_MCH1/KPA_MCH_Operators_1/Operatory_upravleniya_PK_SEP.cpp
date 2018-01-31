#include "application.h"

int MApplication::PODKLYUCHIT_PK_SEP()
{
	int res;
	if(pksep_.connectToRack())
		res = DRIVER_ERROR;
	else {
		res = pksep_.checkConnectedDevices();
		if(res) {
			showKsusRackMessages(pksep_);
			OTKLYUCHIT_PK_SEP();
			toProtocol("Соединение с ПК-СЭП разорвано");
		}
		else
			pksep_.set_pinging(true);
	}
	showKsusRackMessages(pksep_);
	return res;
}

int MApplication::OTKLYUCHIT_PK_SEP()
{
	int res = pksep_.disconnectFromRack();
	pksep_.set_pinging(false);
	showKsusRackMessages(pksep_);
	return res;
}

int MApplication::PODAT_PIT_SHA1140()
{
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;

	pksep_.set_pinging(false);
	int res = pksep_.sendPowerCommand(true);
	showKsusRackMessages(pksep_);
	pksep_.set_pinging(true);
	return res;
}

int MApplication::SNYAT_PIT_SHA1140()
{
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;

	pksep_.set_pinging(false);
	int res = pksep_.sendPowerCommand(false);
	showKsusRackMessages(pksep_);
	pksep_.set_pinging(true);
	return res;
}

int MApplication::IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE)
{
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;

	pksep_.set_pinging(false);
	int res;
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

	res = pksep_.sendConfigurationCommand(NAPRYAZHENIE, TOK, ZASHHITA_PO_TOKU, PERENAPRYAZHENIE);
	showKsusRackMessages(pksep_);
	pksep_.set_pinging(true);
	return res;
}

int MApplication::CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA)
{
	//emit changeSPStatus(QString("Напряжение: <font color=\"green\">%1</font>\nСила тока: <font color=\"green\">%2</font>").arg(27.2).arg(4.6));
	//return 0;
	IMYA_MASSIVA.clear();
	
	if(checkKsusRackConnection(pksep_))
		return LOGIC_ERROR;
		
	int res = pksep_.sendRequest();
	showKsusRackMessages(pksep_);
	
	QStringList sep_state = pksep_.get_new_state();
	sep_state.removeAll("True");

	for(int i=0; i<sep_state.size(); i++)
		IMYA_MASSIVA.append(sep_state[i]);
	return res;
}