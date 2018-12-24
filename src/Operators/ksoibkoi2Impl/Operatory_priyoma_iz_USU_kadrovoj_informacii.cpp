#include "application.h"
#include "BKOIReceiver.h"


int MApplication::ZAPUSK_PRIYOM_USU(int KOD, QString RAZR, int GLUB, QString IMYA)
{
	USUModuleDevice* usu_dev = (*getModuleReference<USUModule>());
	
	usu_dev->set_code_usu(KOD);

	bool danet;
	if (RAZR == "8")
		danet = false;
	else if (RAZR == "16")
		danet = true;
	else
	LOG_AND_RETURN("Неверная разрядность", ARGUMENT_ERROR);

	usu_dev->read_data(IMYA, GLUB, danet);
	return SUCCESS;
}

int MApplication::ZAPIS_KADR_USU(QString RAZR, QString IMYA)
{
	USUWRITEModuleDevice* usu_dev = (*getModuleReference<USUWRITEModule>());
	usu_dev->set_data(RAZR == "16", IMYA);
	return SUCCESS;
}