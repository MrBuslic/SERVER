#include "application.h"
#include "BKOIReceiver.h"

int MApplication::VYGRUZKA_PRIYOM_USU(QString REZHIM, QString IMYA)
{
	USUModuleDevice* usu_dev = (*getModuleReference<USUModule>());
	QFileInfo info(IMYA);
	QString filename = info.fileName();
	QString dir = info.absolutePath();
	if (REZHIM != "ТЕСТ_ИНФ")
	{
		bkoi_receiver.setMode(REZHIM);
		bkoi_receiver.setFramesPath(dir);
		bkoi_receiver.startReadFrames(1);
		usu_dev->savetofile_data(dir + "/OLS_FRAMES/" + filename);
	}
	else
		usu_dev->savetofile_data(IMYA);
	return SUCCESS;
}
int MApplication::ZAPUSK_PRIYOM_USU(int KOD, QString RAZR, int GLUB)
{
	USUModuleDevice* usu_dev = (*getModuleReference<USUModule>());
	///UNCOMMENT
	//usu_dev->set_code_usu(KOD);

	bool danet;
	if (RAZR == "8")
		danet = false;
	else if (RAZR == "16")
		danet = true;
	else
	LOG_AND_RETURN("Неверная разрядность", ARGUMENT_ERROR);

	usu_dev->read_data(GLUB, danet);
	return SUCCESS;
}

int MApplication::ZAPIS_KADR_USU(QString RAZR, QString IMYA)
{
	USUWRITEModuleDevice* usu_dev = (*getModuleReference<USUWRITEModule>());
	usu_dev->set_data(RAZR == "16", IMYA);
	return SUCCESS;
}