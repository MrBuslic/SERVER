#include "STUFFModule.h"
#include "ADSModule.h"
#include "OLSModule.h"
#include "FRAMEModule.h"
#include "BKOIOLSModule.h"
#include <QSettings>

STUFFModule::STUFFModule()
{
	AddDevice<STUFFModuleDevice>("КУ и МКУ", "1");
	AddDevice<STUFFModuleDevice>("АИ", "1");
	AddDevice<STUFFModuleDevice>("РК", "1");
	AddDevice<STUFFModuleDevice>("МШМ", "1");
	AddDevice<STUFFModuleDevice>("ПШМ", "1");
	AddDevice<ADSSTUFFModuleDevice>("АДС128 №1", "1");
	AddDevice<ADSSTUFFModuleDevice>("АДС128 №2", "1");
	AddDevice<OLSSTUFFModuleDevice>("кадр1", "1");
	AddDevice<OLSSTUFFModuleDevice>("кадр2", "1");
	AddDevice<OLSSTUFFModuleDevice>("ШПК1", "1");
	AddDevice<OLSSTUFFModuleDevice>("ШПК2", "1");
	AddDevice<OLSSTUFFModuleDevice>("ШПК3", "1");
	AddDevice<OLSSTUFFModuleDevice>("ШПК4", "1");
	AddDevice<OLSSTUFFModuleDevice>("УПК1", "1");
	AddDevice<OLSSTUFFModuleDevice>("УПК2", "1");
	AddDevice<OLSSTUFFModuleDevice>("УПК3", "1");
	AddDevice<OLSSTUFFModuleDevice>("УПК4", "1");

}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	try
	{

		if (dep_name.contains("АДС"))
		{
			SADSModule::Instance().set_dev_num(dep_name.right(1).toInt(), _dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость для АДС %1 %2").arg(dep_name).arg(dev_name));
		}
		else
		if (dep_name.contains("кадр"))
		{
			SFRAMEModule::Instance().set_dev_num(dep_name.right(1).toInt()-1, _dev);
		SSignalClass::Instance().toLog(QString("Установлена зависимость для кадра %1 %2").arg(dep_name).arg(dev_name));
		}
		else
		if (dep_name.contains("ШПК"))
		{
			SBKOI_FrameModule::Instance().set_dev_num_shpk(dep_name.right(1).toInt()-1, _dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость для имитации ШПК %1 %2").arg(dep_name).arg(dev_name));
		}
		else
		if (dep_name.contains("УПК"))
		{
			SBKOI_FrameModule::Instance().set_dev_num_upk(dep_name.right(1).toInt()-1, _dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость для имитации УПК %1 %2").arg(dep_name).arg(dev_name));
		}
		else
		{
			switchDevice(dep_name);
			(**this)->set_Adr(dev_name, _dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость %1 %2").arg(dep_name).arg(dev_name));
		}
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what()); 
	}
	return *this;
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