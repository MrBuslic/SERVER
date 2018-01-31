#include "USUModule.h"

#pragma warning (push, 0)



#include <QMessageBox>
#pragma warning (pop)

SINGLETON_DEF(USUModule);


bool USUModule::selfTest(const QString& device)
{
	return true;
}

HWModule& USUModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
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

QString USUModule::getNamePrefix()
{
	return "УСУ_прием";
}

void USUModule::RenewDevices()
{

}

USUModule::USUModule()
{
	AddDevice<USUModuleDevice>("УСУ_прием", "0");
}