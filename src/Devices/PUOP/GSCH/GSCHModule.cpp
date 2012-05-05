#include "GSCHModule.h"

extern "C"
{
#include "kpi/mkpa.h"
}

GSCHModule::GSCHModule()
{
	AddDevice<GSCHModuleDevice>("ГСЧ", "0");
}

bool GSCHModule::selfTest(const QString& device)
{
	return true;
}
HWModule& GSCHModule::CreateDep(QString dep_name, QString dev_name, QString rsrc)
{
	switchDevice(dep_name);
	(**this)->addr_map[dev_name] = rsrc;
	if(!dev_name.compare("ГСЧ"))
		(**this)->init();
	return *this;
}

GSCHModuleDevice::GSCHModuleDevice(ViRsrc _addr): HWDevice(), 
							upi_group (UPI_CHAN_1, UPI_CHAN_4, 1, false/*активный уровень 0*/)
{
	wanted_list << "ОЛС";
}

void GSCHModuleDevice::switch_devices()
{
	if (addr_map.find("ОЛС") == addr_map.end())
		GSCH_Err("ОЛС не назначен", 1);
	SOLSModule::Instance().switchDevice(addr_map["ОЛС"]);
}

void GSCHModuleDevice::init()
{
	switch_devices();
	(*SOLSModule::Instance())->gsch_init();
}

void GSCHModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
	throw GSCH_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}

bool GSCHModuleDevice::check_gsch(int chan)
{
	bool res = true;
	switch_devices();
	OLSModuleDevice*  ols_handler = *SOLSModule::Instance();
	upi_group.set_channels(CHAN_LIST() << (UPI_CHAN_1+ (chan-1) ) );//включение только одного канала в группе
	ols_handler->set_channels(upi_group);
	BYTE* arr = new BYTE[TICK_COUNT*4*4];
	for (int i=0; i<4; i++)
	{
		BYTE* tmp_arr = ols_handler->read_channels(TICK_COUNT);
		std::copy(tmp_arr, tmp_arr+TICK_COUNT, arr+i*TICK_COUNT*4);
		delete[] tmp_arr;
	}

	res  = (StatCtrl(arr) == 5);

	upi_group.set_channels(CHAN_LIST());//обнуление всей группы
	ols_handler->set_channels(upi_group);

	return res;
}


