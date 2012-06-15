#include "PSModule.h"

const QString ps_addr = "192.168.0.205";
const int ps_port = 10001;

const QString ag_addr = "192.168.0.105";
const int ag_port = 5024;

bool PSModuleDevice::ps_is_on_res = false;
double PSModuleDevice::ps_get_volt_res = 0.0;
double PSModuleDevice::ps_get_curr_res = 0.0;
bool PSModuleDevice::selftest_res = false;

PSModuleDevice::PSModuleDevice(char * _add_str, QString _addr, int _port) : HWDevice(), addr(_addr), port(_port)
{
}

void PSModuleDevice::PS_ON()
{
}
void PSModuleDevice::PS_OFF()
{
}
void PSModuleDevice::PS_SET_VOLT(double _volt)
{
}
void PSModuleDevice::PS_SET_CURR(double _curr)
{
}
bool PSModuleDevice::selfTest()
{
	return selftest_res;
}
bool PSModuleDevice::PS_IS_ON()
{
	return ps_is_on_res;
}
double PSModuleDevice::PS_GET_VOLT()
{
	return ps_get_volt_res;
}

double PSModuleDevice::PS_GET_CURR()
{
	return ps_get_curr_res;
}

PSModule::PSModule()
{
#ifdef SECOND_SERVER
	AddDevice<SorensenDevice>("ИП Sorensen XTR 40-21", "");
	AddDevice<AgilentDevice>("ИП Agilent N6700", ", (@2)");
#endif
}

bool PSModule::selfTest(const QString& device)
{
	try
	{
		bool res = (**this)->selfTest();
		err_msg = QString("%1 протестирован успешно").arg(device);
		return true;
	}
	catch (std::exception& err)
	{
		err_msg = err.what();
		return false;
	}
}

SorensenDevice::SorensenDevice(char* _addr) : PSModuleDevice(_addr, ps_addr, ps_port)
{
}
AgilentDevice::AgilentDevice(char* _addr) : PSModuleDevice(_addr, ag_addr, ag_port)
{
}
