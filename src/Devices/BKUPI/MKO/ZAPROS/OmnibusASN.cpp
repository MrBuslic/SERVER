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
	abonent->clear_msg_list(OMNIBUSModuleDevice::DYN_DATA);
	boost::shared_ptr<Reciever> rec = omnibus_handler->getDefaultListener<Reciever>(OMNIBUSModuleDevice::DYN_DATA);
	time_ended = false;
	try
	{
	
		ASN_timeout.start(timeout);
	
		while(!asn_mon->get_finished())
		{
			abonent->read_data(OMNIBUSModuleDevice::DYN_STOP);
			QApplication::processEvents();
			if(time_ended)
				throw std::exception("Время ожидания истекло, сообщений не получено");
		}
		ASN_timeout.stop();

		abonent->read_data(OMNIBUSModuleDevice::DYN_DATA);
		if (!rec->get_msgs_received())
			throw std::exception("Данные не получены");

		QVariantList words = rec->get_data();
		
		processed = words[0].toInt();
		if ((words[1].toInt() != 0) || (words[2].toInt() != 0))
		{
			success_flag = false;
			missed = words[1].toInt();
			excess = words[2].toInt();
		}
		else
			success_flag = true;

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

	if (word_count != 1)
		throw std::exception((boost::format("Ошибка ТПО. При обработке сообщений о контроле запроса 0 пришло %i слов, а должно быть 1-но") % word_count).str().c_str());

	if (words[0] & 0x8000)
		throw std::exception(QString("Ошибка при контроле запроса 0: 0x%1").arg(words[0]).toLocal8Bit().data());

	if (words[0] == 3/*секундная метка*/)
		return;

	if (words[0] == 0x46/*успешно завершено*/)
		finished = true;
	else
		SSignalClass::Instance().toProtocol(QString("Неизвестное сообщение при контроле запроса 0: 0x%1").arg(words[0], 4, 16, QChar('0')));

}

