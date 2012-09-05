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


void ASNMonitor::receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
{
	if(word_count < 1)
		throw std::exception((boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str().c_str());

	if ((word_count == 2)||(word_count > 3))
		throw std::exception((boost::format("Ошибка ТПО. При обработке сообщений о контроле запроса 0 пришло %i слов, а должно быть 1 или 3") % word_count).str().c_str());

	if (words[0] & 0x8000)
		throw std::exception(QString("Ошибка при контроле запроса 0: 0x%1").arg(words[0]).toLocal8Bit().data());

	if (word_count == 3)
	{
		processed = words[0];
		if ((words[1] != 0) || (words[2] != 0))
		{
			successfull = false;
			missed = words[1];
			excess = words[2];
		}
		finished = true;
	}
	else
		if (words[0] != 3/*секундная метка*/)
			SSignalClass::Instance().toProtocol(QString("Неизвестное сообщение при контроле запроса 0: 0x%1").arg(words[0], 4, 16, QChar('0')));

}

