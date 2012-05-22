#include "STUFFModule.h"
#include "ADSModule.h"
#include "OLSModule.h"

STUFFModule::STUFFModule()
{
	AddDevice<STUFFModuleDevice>("РБШ", "1");
	AddDevice<STUFFModuleDevice>("КУ и МКУ", "1");
	AddDevice<STUFFModuleDevice>("Z сигнал", "1");
	AddDevice<LKASTUFFModuleDevice>("АИ", "1");
	AddDevice<ADSSTUFFModuleDevice>("АДС128 №1", "1");
	AddDevice<ADSSTUFFModuleDevice>("АДС128 №2", "1");
	AddDevice<GSCHSTUFFModuleDevice>("ГСЧ", "1");
}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{
	if (dep_name.contains("АДС"))
		SADSModule::Instance().set_dev_num(dep_name.right(1).toInt(), rsrc);
	switchDevice(dep_name);
	(**this)->addr_map[dev_name] = rsrc;
	return *this;
}

void STUFFModuleDevice::switch_devices()
{
	if (addr_map.find("МФСК24") == addr_map.end())
		throw STUFF_Err("МФСК24 не назначен", 1);
	SMFSKModule::Instance().switchDevice(addr_map["МФСК24"]);
}

bool STUFFModule::rbsh_on()
{
	switchDevice("РБШ");	
	(**this)->switch_devices();
	(*SMFSKModule::Instance())->SetChannel(RBSH_CHAN);
	return true;
}

bool STUFFModule::rbsh_off()
{
	switchDevice("РБШ");	
	(**this)->switch_devices();
	(*SMFSKModule::Instance())->UnsetChannel(RBSH_CHAN);
	return true;
}

bool STUFFModule::selfTest(const QString &device)
{
	return true;
}

bool STUFFModule::MVKU_UKP_On(int mask)
{
	/*
	В маске важны младшие 4 бита, установка битов в которых соответствует каналам МФСК. 
	0..3 - 17..20 каналы.
	*/
	switchDevice("АИ");
	(**this)->switch_devices();
	mask &= 0x0F;  // фильтрация только младших битов
	mask = mask << (17+1); // отображение на 17 канал + сдвиг - номера каналов в битовой маске МФСК начинаются с 1
	(*SMFSKModule::Instance())->SetChannels(mask);
	return true;
};
	
bool STUFFModule::MVKU_UKP_Off()
{
	switchDevice("АИ");
	(**this)->switch_devices();
	(*SMFSKModule::Instance())->UnsetChannels((**this)->MVKU_Group);
	return true;
};

bool STUFFModule::MVKU_Poll()
{
	switchDevice("АИ");
	(**this)->switch_devices();
	return (*SMFSKModule::Instance())->PollChannels2((**this)->MVKU_Group);

}

void GSCHSTUFFModuleDevice::switch_devices()
{
	if (addr_map.find("ОЛС") == addr_map.end())
		throw STUFF_Err("ОЛС не назначен", 1);
	SOLSModule::Instance().switchDevice(addr_map["ОЛС"]);
}