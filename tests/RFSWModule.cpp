#include <QApplication>
#include "../RFSWModule.h"
#include <QTextCodec>
#include <unrfsw.h>

RFSWModuleDevice::RFSWModuleDevice(ViRsrc _addr) : HWDevice(), addr(_addr)
{
	
}

RFSWModuleDevice::~RFSWModuleDevice()
{

}

void RFSWModuleDevice::format_message(const char* msg, int err_code)
{

}

RFSWModule::RFSWModule()
{
	SearchDevices<RFSWModuleDevice>("RFSW", UNRFSW_MODEL_CODE);
}

void RFSWModule::switchPort(int chan, int output)
{

}

bool RFSWModule::selfTest(const QString& device)
{
	bool res = false;

	return res;
}
