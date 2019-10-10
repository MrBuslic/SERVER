#include "STUFFModule.h"
#include "OLSModule.h"
#include <QSettings>

STUFFModule::STUFFModule()
{
	AddDevice<STUFFModuleDevice>("КУ", "1");
	SErrorLog::Instance().writeln("конструктор STUFF прошел");
}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{

	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	return *this;
}

bool STUFFModule::rbsh_on()
{
	switchDevice("РБШ");	
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->SetChannel(RBSH_CHAN);
	return true;
}

bool STUFFModule::rbsh_off()
{
	switchDevice("РБШ");	
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->UnsetChannel(RBSH_CHAN);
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
	mask &= 0x0F;  // фильтрация только младших битов
	mask = mask << (17-1); // отображение на 17 канал + сдвиг - номера каналов в битовой маске МФСК начинаются с 1
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->SetChannels(mask);

	return true;
};
	
bool STUFFModule::MVKU_UKP_Off()
{
	switchDevice("АИ");
	(**this)->wanted_device<MFSKModuleDevice>("МФСК24")->UnsetChannels((**this)->MVKU_Group);
	return true;
};

bool STUFFModule::MVKU_Poll()
{
	switchDevice("АИ");
	return (**this)->wanted_device<MFSKModuleDevice>("МФСК24")->PollChannels2((**this)->MVKU_Group);
}


void STUFFModuleDevice::init(){}
void STUFFModuleDevice::deinit(){}