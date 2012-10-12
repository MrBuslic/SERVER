#include "OmnibusKPI.h"
#include "BaseListeners.hpp"
#include "KPIListeners.hpp"
#include "MKPA_MKOSender.hpp"

OmnibusKPI::OmnibusKPI(OMNIBUSModule* omniModule) : got_schbk(false)
{
	omnibus_handler = omniModule;
}
void OmnibusKPI::clearMsgsKpi()
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto rec = (**omnibus_handler)->getDefaultListener<BaseReciever>(OMNIBUSModule::R732_RESP_DATA);
	abonent->setBlockingListener(OMNIBUSModule::R732_RESP_DATA, rec, rec->getTimeout());

	auto ver = (**omnibus_handler)->getDefaultListener<KPIVerifyer>(OMNIBUSModule::R732_RESP);
	abonent->setBlockingListener(OMNIBUSModule::R732_RESP, ver, ver->getTimeout());

	abonent->reset_listeners();
}
bool OmnibusKPI::waitKPI(int timeout)
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	omnibus_handler->Listen(abonent, boost::shared_ptr<BaseSaver>(new KPI_MKOReader(this)));

	return false;
}
