#include "KPRMModule.h"
#include "OLSModule.h"


KPRMModule::KPRMModule()
{
	AddDevice<KPRMModuleDevice>("КПРМ", "0");
}

bool KPRMModule::selfTest(const QString& device)
{
	return true;
}
HWModule& KPRMModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	if(!dev_name.compare("КПРМ"))
		(**this)->init();
	return *this;
}

KPRMModuleDevice::KPRMModuleDevice(ViRsrc _addr): HWDevice()
{
	int err = 0;//В каркасе ошибок нету unkprm_init(_addr, 1, 1, &handler);
	if(err)
		throw KPRM_Err("модуль КПРМ: Ошибка инициализации", err);
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}

void KPRMModuleDevice::init()
{
	wanted_device<OLSModuleDevice>("ОЛС")->kprm_init(LIT_FREQ);
}