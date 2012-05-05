#include "KPRMModule.h"
#include "OLSModule.h"

enum OLS2_SPEED
{
	LOW  = 714,
	MID  = 500,
	FAST = 167,
	LIT  = 5
};

KPRMModule::KPRMModule()
{
	AddDevice<KPRMModuleDevice>("КПРМ", "0");
}

bool KPRMModule::selfTest(const QString& device)
{
	/*bool res = false;

	if(!switchDevice(device))
		return false;
	try
	{
		char tmp_str[KPRMModuleDevice::max_buf_size];

		ViInt16 test_res;

		err_msg = device;
		if(unkprm_self_test((**this)->handler, &test_res, tmp_str))
		{
			QTextCodec* codec = QTextCodec::codecForName("CP1251");
			err_msg += codec->toUnicode(tmp_str);
			return false;
		}

		unkprm_reset((**this)->handler);

		err_msg += ": протестирован успешно";

		return true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;*/
	return true;
}
HWModule& KPRMModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{
	switchDevice(dep_name);
	(**this)->addr_map[dev_name] = rsrc;
	if(!dev_name.compare("КПРМ"))
		(**this)->init();
	return *this;
}

KPRMModuleDevice::KPRMModuleDevice(ViRsrc _addr): HWDevice()
{
	int err = 0;//В каркасе ошибок нету unkprm_init(_addr, 1, 1, &handler);
	if(err)
		throw KPRM_Err("модуль КПРМ: Ошибка инициализации", err);
	wanted_list << "ОЛС";
}

void KPRMModuleDevice::switch_devices()
{
	if (addr_map.find("ОЛС") == addr_map.end())
		KPRM_Err("ОЛС не назначен", 1);
	SOLSModule::Instance().switchDevice(addr_map["ОЛС"]);
}
void KPRMModuleDevice::init()
{
	switch_devices();
	(*SOLSModule::Instance())->kprm_init(FAST);
}