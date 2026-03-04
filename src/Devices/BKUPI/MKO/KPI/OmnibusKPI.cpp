#include "OmnibusKPI.h"
#ifndef MBK02_SERVER

#include "BaseListeners.hpp"
#include "KPIListeners.hpp"
#include "MKPA_MKOSender.hpp"
#include "IRQListener.hpp"

OmnibusKPI::OmnibusKPI(OMNIBUSModule* omniModule) : got_schbk(false)
{
	omnibus_handler = omniModule;
	//пупс 2/17/15 10 слово 0xc08 + пупс
	//счбк  запись 2/21/2
}
#else
OmnibusKPI::OmnibusKPI()
{
}
#endif

void OmnibusKPI::clearMsgsKpi()
{
#ifndef MBK02_SERVER
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto ver = (**omnibus_handler)->getDefaultListener<KPIVerifyer>(OMNIBUSModule::R732_RESP);
	auto rec = ver->get_Reciever();

	abonent->setBlockingListener(OMNIBUSModule::R732_RESP_DATA, rec, rec->getTimeout());
	abonent->setBlockingListener(OMNIBUSModule::R732_RESP, ver, ver->getTimeout());

	abonent->reset_listeners();
#endif
}
bool OmnibusKPI::waitKPI(int timeout)
{
#ifndef MBK02_SERVER
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	omnibus_handler->Listen(abonent, boost::shared_ptr<BaseSaver>(new KPI_MKOReader(this)));
#endif
	return false;
}

void OmnibusKPI::setNoWaitListener(int timeout)
{
#ifndef MBK02_SERVER
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	abonent->setBlockingListener(OMNIBUSModule::RESPONSE, boost::shared_ptr<Waiter>(new Waiter(timeout)), timeout);
#endif
}