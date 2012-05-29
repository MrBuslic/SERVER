#include "MBASEModule.h"
#include <QTextCodec>
#include "MDSModule.h"
#include <boost/format.hpp>
#include  <unmds32.h>
int MDSModuleDevice::telemetry_test = 0;

MDSModule::MDSModule()
{
	SMBASEModule::Instance().SearchMezonines<MDSModule, MDSModuleDevice>(*this);
	add_dep("ЦБК,ЛКА 14Р733");
	add_dep("ЛКА 14Р732,ОНА");
}

void MDSModuleDevice::init()
{

}

void MDSModuleDevice::deinit()
{

}

int MDSModule::getModelCode()
{
	return UNMDS32_MODEL_CODE;
}

bool MDSModule::selfTest(const QString& device)
{
	bool res = false;
	return res;
}

unsigned int MDSModuleDevice::GetTelemetry(const unsigned int mask)
{
	return telemetry_test;
}

bool MDSModule::checkCBKtelemetry()
{
	return ((**this)->GetTelemetry(0xFF) != 0xFF);
}

void MDSModuleDevice::set_host(ViSession handle, QString _base_name)
{
}

void MDSModuleDevice::format_message(const char* msg, int err_code)
{
}