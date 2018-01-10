#include "USUWRITEModule.h"

#pragma warning (push, 0)



#include <QMessageBox>
#pragma warning (pop)



bool USUWRITEModule::selfTest(const QString& device)
{
	return true;
}

HWModule& USUWRITEModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	try
	{
		(**this)->set_Adr(dev_name, _dev);
		SSignalClass::Instance().toLog(QString("Установлена зависимость %1 %2").arg(dep_name).arg(dev_name));
		(**this)->init();
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what());
	}
	return *this;
}

QString USUWRITEModule::getNamePrefix()
{
	return "УСУ_запись";
}

void USUWRITEModule::RenewDevices()
{

}

USUWRITEModule::USUWRITEModule()
{
	AddDevice<USUWRITEModuleDevice>("УСУ_запись", "0");
}