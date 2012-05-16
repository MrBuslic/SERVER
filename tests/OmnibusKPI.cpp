#include "OmnibusKPI.h"

OmnibusKPI::OmnibusKPI()
{
	omnibus_handler = (*SOMNIBUSModule::Instance());
}
void OmnibusKPI::clearMsgsKpi()
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent(omnibus_handler->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");
	abonent->clear_msg_list(OMNIBUSModuleDevice::R732_RESP);
	abonent->clear_msg_list(OMNIBUSModuleDevice::R732_RESP_DATA);
	abonent->clear_msg_list(OMNIBUSModuleDevice::SCHBK);
}
QVariantList OmnibusKPI::readSubaddrKPI(int subaddr)
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent(omnibus_handler->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");
	boost::shared_ptr<Reciever> rec = omnibus_handler->getDefaultListener<Reciever>(subaddr);
	boost::shared_ptr<KPIMonitor> ver = omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP);
	rec->clear_counter();
	abonent->read_data(subaddr);
	
	op_result = ver->form_error(rec->get_data(), rec->data_crc());
	if(ver->has_error())
		throw std::exception(op_result.toStdString().c_str());

	return rec->get_data();
}
bool OmnibusKPI::waitKPI(int timeout)
{
	OMNI_Abonent* abonent = omnibus_handler->getDefaultAbonent(omnibus_handler->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	boost::shared_ptr<KPIMonitor> kpi_mon = omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP);
	kpi_mon->clearKPIReceived();
	time_ended = false;
	kpi_mon->reset_kpi();
	QTimer KPI_timeout;
	connect(&KPI_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));//todo передавать время ожидания ответа
	KPI_timeout.start(timeout);
	
	while(1)
	{
		if (abonent->read_data(OMNIBUSModuleDevice::R732_RESP))
		{	
			if(kpi_mon->getKPIReceived()&&kpi_mon->data_expected())
			{
				kpi = readSubaddrKPI(OMNIBUSModuleDevice::R732_RESP_DATA);
			}
			if(kpi_mon->getPUPSReceived()&&kpi_mon->data_expected())
			{
				pups = readSubaddrKPI(OMNIBUSModuleDevice::R732_RESP_DATA)[0].toInt();
			}
			if(kpi_mon->getSCHBKReceived()&&kpi_mon->data_expected())
			{
				schbk = readSubaddrKPI(OMNIBUSModuleDevice::SCHBK)[0].toInt();
				/*
				boost::scoped_array<BYTE> tmp_arr(new BYTE[tmp.count()]);
				for (int i = 0; i< tmp.count(); i++)
					tmp_arr[i] = tmp.at(i).toInt();
				*/
				///PrepareSCHBK(tmp_arr.get());
			}
		}
		QApplication::processEvents();

		if(time_ended)
		{
			KPI_timeout.stop();
			break;
		}
	}
	bool success_flag = (kpi_mon->getPUPSReceived())|(kpi_mon->getKPIReceived())|(kpi_mon->getSCHBKReceived());
	if (!success_flag)
		throw std::exception("Нет сообщений от ЦБК");
	return success_flag;

}

bool OmnibusKPI::getKPIReceived()
{
	return omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP)->getKPIReceived();
}
void OmnibusKPI::clearKPIReceived()
{
	omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP)->clearKPIReceived();
}
int OmnibusKPI::getPUPS()
{
	return pups;
}
void OmnibusKPI::setPUPS(int _pups)
{	
	pups = _pups;
}
void OmnibusKPI::setSCHBK(int _schbk)
{	
	schbk = _schbk;
}
int OmnibusKPI::getSCHBK()
{
	return schbk;
}
QVariantList OmnibusKPI::getKPI()
{
	return kpi;
}
void OmnibusKPI::setKPI(QVariantList _kpi)
{
	kpi = _kpi;
}
bool OmnibusKPI::getPUPSReceived()
{
	return omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP)->getPUPSReceived();
}

bool OmnibusKPI::getSCHBKReceived()
{
	return omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP)->getSCHBKReceived();
}
void OmnibusKPI::clearPUPSReceived()
{
	omnibus_handler->getDefaultListener<KPIMonitor>(OMNIBUSModuleDevice::R732_RESP)->clearPUPSReceived();
}
void OmnibusKPI::reset_kpi()
{	
	pups = 0xFF;
	kpi.clear();
	pups_flag = false;
	kpi_received = false;
}
