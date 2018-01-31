#include "STUFFModule.h"
#include "OLSModule.h"
#include "BKOIOLSModule.h"
#include <QSettings>
#include <QApplication>

STUFFModule::STUFFModule()
{
	AddDevice<STUFFModuleDevice>("РК", "1");
	AddDevice<OLSSTUFFModuleDevice>("БКОИ прием", "1");
}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	try
	{
		if (dep_name.contains("прием"))
		{
			SBKOIOLSModule::Instance().set_read_dev(_dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость для приема %1 %2").arg(dep_name).arg(dev_name));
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


void STUFFModuleDevice::init(){}
void STUFFModuleDevice::deinit(){}