#include "application.h"
int MApplication::PODKLYUCHIT_IMIT_SPO_BU_impl()
{
	if (bu_imitator->is_on())
	{
		toProtocol("Имитатор уже включен");
		return SUCCESS;
	}
	bu_imitator->turn_on();
	if (!bu_imitator->isRunning())
		bu_imitator->start();
	getModuleReference<OMNIBUSModuleBU>().setInterrupter(bu_imitator.get());
	return SUCCESS;
}
int MApplication::OTKLYUCHIT_IMIT_SPO_BU_impl()
{
	if (!bu_imitator->is_on())
	{
		toProtocol("Имитатор уже выключен");
		return SUCCESS;
	}
	bu_imitator->turn_off();
	getModuleReference<OMNIBUSModuleBU>().setInterrupter(&getModuleReference<FOIModule>());
	return SUCCESS;
}
int MApplication::ZAPUSTIT_IMIT_SPO_BU_impl()
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->start_program();
	return SUCCESS;
}
int MApplication::ZADAT_CHTENIE_IMIT_SPO_BU_impl(int ADR, int PODADR, int CHISLO_SD){return NOT_IMPLEMENTED;}
int MApplication::ZADAT_DANNYE_IMIT_SPO_BU_impl(int ADR, int PODADR, QVariantList SD1){return NOT_IMPLEMENTED;}
int MApplication::ZADAT_PAUZA_IMIT_SPO_BU_impl(int PAUZA){return NOT_IMPLEMENTED;}
int MApplication::ZADAT_PRERYV_IMIT_SPO_BU_impl(){return NOT_IMPLEMENTED;}
int MApplication::OCHISTIT_IMIT_SPO_BU_impl(){return NOT_IMPLEMENTED;}

