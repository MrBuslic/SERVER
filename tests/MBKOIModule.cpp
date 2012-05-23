#include "MBASEModule.h"
#include <QTextCodec>
#include "MBKOIModule.h"
#include <unmbkoi.h>

#include <boost/format.hpp>

MBKOIModule::MBKOIModule()
{
	SMBASEModule::Instance().SearchMezonines<MBKOIModule, MBKOIModuleDevice>(*this);
}

int MBKOIModule::getModelCode()
{
	return UNMBKOI_MODEL_CODE;
}

void MBKOIModuleDevice::init()
{
	
}

void MBKOIModuleDevice::deinit()
{
	
}

bool MBKOIModule::selfTest(const QString& device)
{
	return true;
}

void MBKOIModule::connectExits(int out1, int out2)
{
	
}

void MBKOIModuleDevice::set_host(ViSession handle, QString _base_name)
{
	
}

void MBKOIModuleDevice::format_message(const char* msg, int err_code)
{

}
