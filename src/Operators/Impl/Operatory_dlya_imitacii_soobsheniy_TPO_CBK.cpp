#include "application.h"

int MApplication::PODKLYUCHIT_IMIT_TPO_impl()
{
	tpo_imitator = boost::shared_ptr<TPO_Imitator>(new TPO_Imitator);
	tpo_imitator->set_omnibus_handler(*getModuleReference<OMNIBUSModule>());
	tpo_imitator->turn_on();
	tpo_imitator->start();
	getModuleReference<OMNIBUSModule>().setInterrupter(tpo_imitator.get());
	return SUCCESS;
}
int MApplication::OTKLYUCHIT_IMIT_TPO_impl()
{
	if (tpo_imitator == boost::shared_ptr<TPO_Imitator>())
	{
		toProtocol("Имитатор уже выключен");
		return SUCCESS;
	}
	tpo_imitator->turn_off();
	getModuleReference<OMNIBUSModule>().setInterrupter(&getModuleReference<FOIModule>());
	tpo_imitator = boost::shared_ptr<TPO_Imitator>();
	return SUCCESS;
}
int MApplication::ZAPUSTIT_IMIT_TPO_impl()
{
	if (tpo_imitator == boost::shared_ptr<TPO_Imitator>())
		throw std::exception("Сначала включите имитатор");
	tpo_imitator->start_program();
	return SUCCESS;
}
int MApplication::ZADAT_DANNYE_IMIT_TPO_impl(int PODADR, QVariantList SD1)
{
	if (tpo_imitator == boost::shared_ptr<TPO_Imitator>())
		throw std::exception("Сначала включите имитатор");
	tpo_imitator->add_data(Imit(1, PODADR, SD1));
	return SUCCESS;
}

int MApplication::ZADAT_PAUZA_IMIT_TPO_impl(int PAUZA)
{
	if (tpo_imitator == boost::shared_ptr<TPO_Imitator>())
		throw std::exception("Сначала включите имитатор");
	tpo_imitator->add_data(Imit(0, 0, QVariantList() << PAUZA));
	return SUCCESS;
}

int MApplication::ZADAT_PRERYV_IMIT_TPO_impl()
{
	if (tpo_imitator == boost::shared_ptr<TPO_Imitator>())
		throw std::exception("Сначала включите имитатор");
	tpo_imitator->add_data(Imit(2, 0, QVariantList()));
	return SUCCESS;
}

int MApplication::OCHISTIT_IMIT_TPO_impl()
{
	if (tpo_imitator == boost::shared_ptr<TPO_Imitator>())
		throw std::exception("Сначала включите имитатор");
	tpo_imitator->clear_data();
	return SUCCESS;
}

