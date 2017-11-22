#include "application.h"
#include "BKOIOLSModule.h"
int MApplication::ZAPUSK_PRIYOM_BKOI(QString REZHIM, int KADROV)
{
	SBKOIOLSModule::Instance().set_read_params(KADROV, (REZHIM == "ПИ15"));
	frmcount = KADROV;
	bkoi_receiver.setMode(REZHIM);
	
	return SUCCESS;
}
int MApplication::VYGRUZKA_PRIYOM_BKOI(QString IMYA)
{
	IMYA.replace(QString("/"), QString("\\"));
	if (bkoi_receiver.isRunning())
	{
		toProtocol("Приём кадров не окончен.");
		return LOGIC_ERROR;
	}
	bkoi_receiver.startReadFrames(frmcount);
	SBKOIOLSModule::Instance().save_bkoi_from_ols(IMYA);
	//запускать функцию старта записи кадров

	return SUCCESS;
}
