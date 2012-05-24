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
HWModule& KPRMModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{
	switchDevice(dep_name);
	(**this)->addr_map[dev_name] = rsrc;
	if(!dev_name.compare("КПРМ"))
		(**this)->init();
	return *this;
}

KPRMModuleDevice::KPRMModuleDevice(ViRsrc _addr): HWDevice()
{
	int err = 0;//В каркасе ошибок нету unkprm_init(_addr, 1, 1, &handler);
	if(err)
		throw KPRM_Err("модуль КПРМ: Ошибка инициализации", err);
	wanted_list << "ОЛС";
}

void KPRMModuleDevice::switch_devices()
{
	if (addr_map.find("ОЛС") == addr_map.end())
		KPRM_Err("ОЛС не назначен", 1);
	SOLSModule::Instance().switchDevice(addr_map["ОЛС"]);
}
void KPRMModuleDevice::init()
{
	switch_devices();
	(*SOLSModule::Instance())->kprm_init(LIT_FREQ);
}