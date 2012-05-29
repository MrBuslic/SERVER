#include "GSCHModule.h"

extern "C"
{
#include "mkpa.h"
}

GSCHModule::GSCHModule()
{
	AddDevice<GSCHModuleDevice>("ГСЧ", "0");
}

bool GSCHModule::selfTest(const QString& device)
{
	return true;
}
HWModule& GSCHModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	if(!dev_name.compare("ГСЧ"))
		(**this)->init();
	return *this;
}

GSCHModuleDevice::GSCHModuleDevice(ViRsrc _addr): HWDevice(), 
							upi_group (UPI_CHAN_1, UPI_CHAN_4, 1, false/*активный уровень 0*/)
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}

void GSCHModuleDevice::init()
{
	wanted_device<OLSModuleDevice>("ОЛС")->gsch_init();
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
	boost::shared_ptr<OLSModuleDevice>  ols_handler = wanted_device<OLSModuleDevice>("ОЛС");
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


