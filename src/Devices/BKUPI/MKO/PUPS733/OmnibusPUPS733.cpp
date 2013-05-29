#include "OmnibusPUPS733.h"
#include "BaseListeners.hpp"
#include "PUPS733Listener.hpp"
#include "MKPA_MKOSender.hpp"

OmnibusPUPS733::OmnibusPUPS733(OMNIBUSModule* omniModule) : pups(-1)
{
	omnibus_handler = omniModule;
}
void OmnibusPUPS733::clearMsgs()
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto rec = (**omnibus_handler)->getDefaultListener<BaseReciever>(OMNIBUSModule::RESPONSE_DATA);
	pups_listener = boost::shared_ptr<PUPS733Verifyer>(new PUPS733Verifyer(3000, rec));
	abonent->clearBlockingListeners();
	abonent->setBlockingListener(OMNIBUSModule::RESPONSE, /*boost::shared_static_cast<PUPS733Listener, Listener>(*/pups_listener/*)*/, 3000);
	abonent->reset_listeners();
}

void OmnibusPUPS733::restore()
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");


	abonent->clearBlockingListeners();
}

bool OmnibusPUPS733::waitPUPS(int timeout) // FIXME(Oleg): timeout???
{
	pups = -1;
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent((**omnibus_handler)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	omnibus_handler->Listen(abonent, boost::shared_ptr<BaseSaver>(new PUPS_MKOReader(this)));

	abonent->removeLastActiveListener(OMNIBUSModule::RESPONSE);

	return false;
}

