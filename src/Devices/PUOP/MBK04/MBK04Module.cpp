#include "MBK04Module.h"


bool MBK04Module::selfTest(const QString& device)
{
  return true;
}

HWModule& MBK04Module::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	try
	{
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what()); 
	}
	return *this;
}



void MBK04Module::RenewDevices()
{

}

QString MBK04Module::getNamePrefix()
{
	return "МБК04";
}

MBK04Module::MBK04Module()
{
	AddDevice<MBK04ModuleDevice>("МБК04", "0");
}