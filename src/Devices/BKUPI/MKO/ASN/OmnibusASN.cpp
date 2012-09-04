#include "OmnibusASN.h"
#include <QApplication>
OmnibusASN::OmnibusASN()
{
	omnibus_handler = (*SOMNIBUSModule::Instance());
	connect(&ASN_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));
}
bool OmnibusASN::waitASN(int timeout)
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent(omnibus_handler->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	bool success_flag = false;

	abonent->clear_listeners(OMNIBUSModuleDevice::DYN_STOP);
	boost::shared_ptr<ASNMonitor> asn_mon(new ASNMonitor());
	abonent->add_listener(OMNIBUSModuleDevice::DYN_STOP, asn_mon);
	reset();
	time_ended = false;
	try
	{
	
		ASN_timeout.start(timeout);
	
		while(!asn_mon->get_finished())
		{
			abonent->read_data(OMNIBUSModuleDevice::DYN_STOP);
			QApplication::processEvents();
			if(time_ended)
			{
				break;
			}
		}
		ASN_timeout.stop();

		success_flag = asn_mon->get_successfull();
		processed = asn_mon->get_processed();
		missed = asn_mon->get_missed();
		excess = asn_mon->get_excess();

		if (success_flag)
			msg = QString("Успешно обработано %1 прерываний").arg(processed);
		else
			msg = QString("Ошибка при обработке прерываний: обработано %1, пропущено %2, лишних %3").arg(processed).arg(missed).arg(excess);
	}
	catch (std::exception &err)
	{
		msg = err.what();
		abonent->clear_listeners(OMNIBUSModuleDevice::DYN_STOP);
		omnibus_handler->addDefaultListener<Verifyer>(omnibus_handler->getSourceChannel(), OMNIBUSModuleDevice::DYN_STOP);
		ASN_timeout.stop();
	}
	return success_flag;

}

void OmnibusASN::reset()
{	
	processed = 0;
	missed = 0;
	excess = 0;
}
