#include "application.h"

int MApplication::VKLYUCHIT_IMIT_SP(QString ETALON, int VX, QVariantList VYX1) { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_SP() { return NOT_IMPLEMENTED; }; 
int MApplication::USTANOVIT_SCHBK(int SCHBK) { return NOT_IMPLEMENTED; }; 
int MApplication::VKLYUCHIT_IMIT_SCHBK() { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_SCHBK() { return NOT_IMPLEMENTED; }; 
int MApplication::USTANOVIT_IMIT_KVIT(QVariantList IMYA1) { return NOT_IMPLEMENTED; }; 
int MApplication::VKLYUCHIT_IMIT_KVIT() { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_KVIT() { return NOT_IMPLEMENTED; }; 
int MApplication::USTANOVIT_IMIT_INF_CBK(QString IMYA) { return NOT_IMPLEMENTED; }; 
int MApplication::VKLYUCHIT_IMIT_INF_CBK() { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_INF_CBK() { return NOT_IMPLEMENTED; }; 
int MApplication::VKLYUCHIT_IMIT_ZAMYK(QString SH, QString PR) { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_ZAMYK() { return NOT_IMPLEMENTED; }; 
int MApplication::VKLYUCHIT_IMIT_POMEX(int CHAST, double AMP, QString FORMA) { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_POMEX() { return NOT_IMPLEMENTED; }; 
int MApplication::PODAT_BS_UKP_LKA05(int KOD) 
{ 
	try
	{
		// 1)	Проверить состояние подачи питания на БКУПИ. TODO
		if ((*getModuleReference<KP50Module>())->check_allchan_state(true) != 3/*число каналов*/)
		{
			SNYAT_BS_UKP_LKA05();
			return NOT_IMPLEMENTED;
		}
		getModuleReference<STUFFModule>().MVKU_UKP_On(KOD);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}; 

int MApplication::SNYAT_BS_UKP_LKA05()
{ 
	try
	{
		getModuleReference<STUFFModule>().MVKU_UKP_Off();
		toProtocol("БС от УКП с ЛКА05 снято");
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}; 