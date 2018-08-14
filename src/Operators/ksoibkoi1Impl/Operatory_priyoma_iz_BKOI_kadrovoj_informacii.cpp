#include "application.h"
#include "BKOIOLSModule.h"
int MApplication::ZAPUSK_PRIYOM_BKOI(QString REZHIM, int KADROV)
{
	SBKOIOLSModule::Instance().set_read_params(KADROV, (REZHIM == "ПИ15"));
	frmcount = KADROV;
	bkoi_receiver.setMode(REZHIM);
	
	return SUCCESS;
}

int MApplication::REZHIM_PRIYOM_BKOI(QString REZHIM)
{
	bkoi_receiver.setMode(REZHIM);
	return SUCCESS;
}
int MApplication::VYGRUZKA_PRIYOM_BKOI(QString IMYA)
{
	IMYA.replace(QString("/"), QString("\\"));
	bkoi_receiver.setFramesPath(IMYA);
	if (!IMYA.endsWith("\\"))
		IMYA += "\\";
	SBKOIOLSModule::Instance().wait_frames_read();
	bkoi_receiver.startReadFrames(frmcount);
	SBKOIOLSModule::Instance().save_bkoi_from_ols(IMYA+BKOIReceiver::ols_frames_path+"\\");
	//запускать функцию старта записи кадров

	return SUCCESS;
}

