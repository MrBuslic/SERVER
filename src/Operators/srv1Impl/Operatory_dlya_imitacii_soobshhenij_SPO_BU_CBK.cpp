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
	getModuleReference<OMNIBUSModule>().setInterrupter(bu_imitator.get());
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
	getModuleReference<OMNIBUSModule>().setInterrupter(&getModuleReference<FOIModule>());
	return SUCCESS;
}

int MApplication::ZAPUSTIT_IMIT_SPO_BU_impl()
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->start_program();
	return SUCCESS;
}

int MApplication::ZADAT_CHTENIE_IMIT_SPO_BU_impl(int ADR, int PODADR, int CHISLO_SD)
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->add_data(BU_Imit(BU_READ_DATA, ADR, PODADR, QVariantList() << CHISLO_SD));
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_SPO_BU_impl(int ADR, int PODADR, QVariantList SD1)
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->add_data(BU_Imit(BU_WRITE_DATA, ADR, PODADR, SD1));
	return SUCCESS;
}

int MApplication::ZADAT_PAUZA_IMIT_SPO_BU_impl(int PAUZA)
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->add_data(BU_Imit(BU_PAUSE, 0, 0, QVariantList() << PAUZA));
	return SUCCESS;
}

int MApplication::ZADAT_PRERYV_IMIT_SPO_BU_impl()
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->add_data(BU_Imit(BU_INTERRUPT, 0, 0, QVariantList()));
	return SUCCESS;
}

int MApplication::OCHISTIT_IMIT_SPO_BU_impl()
{
	if (!bu_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	bu_imitator->clear_data();
	return SUCCESS;
}

