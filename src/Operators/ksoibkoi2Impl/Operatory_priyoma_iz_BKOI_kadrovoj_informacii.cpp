#include "application.h"
#include "BKOIOLSModule.h"
int MApplication::ZAPUSK_PRIYOM_BKOI(QString REZHIM, int KADROV)
{
	SBKOIOLSModule::Instance().set_read_params(KADROV, (REZHIM == "ПИ15"));
	frmcount = KADROV;
	
	
	return SUCCESS;
}
int MApplication::VYGRUZKA_PRIYOM_BKOI(QString IMYA)
{
	if (bkoi_receiver.isRunning())
	{
		return LOGIC_ERROR;
		toProtocol("Приём кадров не окончен.");
	}
	    bkoi_receiver.startReadFrames(frmcount);
		SBKOIOLSModule::Instance().save_bkoi_from_ols(IMYA);
	//запускать функцию старта записи кадров

	return SUCCESS;
}
