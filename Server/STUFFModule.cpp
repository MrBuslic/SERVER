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
	AddDevice<OSCSTUFFModuleDevice>("БКОИ", "1");
	AddDevice<OSCSTUFFModuleDevice>("СМ", "1");
	AddDevice<MDSSTUFFModuleDevice>("ОНА", "1");
	AddDevice<MT8K4LSTUFFModuleDevice>("Термодатчики", "1");
	AddDevice<MT8K4LSTUFFModuleDevice>("Нагреватели", "1");
}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	if (dep_name.contains("АДС"))
		SADSModule::Instance().set_dev_num(dep_name.right(1).toInt(), _dev);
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
	mask = mask << (17+1); // отображение на 17 канал + сдвиг - номера каналов в битовой маске МФСК начинаются с 1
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

