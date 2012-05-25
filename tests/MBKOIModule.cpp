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

void MBKOIModuleDevice::setDataLength(int length)
{
   
};

void MBKOIModuleDevice::loadData(const QVariantList& data, int dataOffset)
{
   
};

void MBKOIModuleDevice::setInfoOutputMode(bool ch1, bool ch2, bool ch3)
{
    
};

void MBKOIModuleDevice::setTransChannel(CHANNEL_TRANS_MODE mode)
{
    
};

void MBKOIModuleDevice::configSync(CHANNEL_TRANS_MODE ch1mode, CHANNEL_TRANS_MODE ch2mode, CHANNEL_TRANS_MODE ch3mode)
{
    
};