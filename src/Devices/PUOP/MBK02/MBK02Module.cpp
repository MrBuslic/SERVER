#include "MBK02Module.h"
#include "general.h"

SINGLETON_DEF(MBK02Module);

bool MBK02Module::selfTest(const QString& device)
{
	return true;
}
#include <QMessageBox>

HWModule& MBK02Module::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{

	try
	{
		(**this)->set_Adr(dev_name, _dev);
		(**this)->init();
	}
	catch (std::exception& err)
	{
		SErrorLog::Instance().writeln(err.what()); 
	}
	return *this;
}

bool MBK02Module::switch_on()
{
	return false;
}
bool MBK02Module::switch_off()
{
	return false;
}
