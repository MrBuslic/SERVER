#include "STUFFModule.h"
#include "OLSModule.h"
#include "BKOIOLSModule.h"
#include <QSettings>
#include <QApplication>

STUFFModule::STUFFModule()
{
	AddDevice<OLSModuleDevice>("БКОИ ШПК 1", "1");
	AddDevice<OLSModuleDevice>("БКОИ УПК 1", "1");
	AddDevice<OLSModuleDevice>("БКОИ прием", "1");
}

HWModule& STUFFModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	try
	{
		if (dep_name.contains("ШПК"))
		{
			SBKOIOLSModule::Instance().set_dev_num_shpk(dep_name.right(1).toInt() - 1, _dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость для имитации ШПК %1 %2").arg(dep_name).arg(dev_name));
		}
		else
		if (dep_name.contains("УПК"))
		{
			SBKOIOLSModule::Instance().set_dev_num_upk(dep_name.right(1).toInt() - 1, _dev);
			SSignalClass::Instance().toLog(QString("Установлена зависимость для имитации УПК %1 %2").arg(dep_name).arg(dev_name));
		}
		else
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