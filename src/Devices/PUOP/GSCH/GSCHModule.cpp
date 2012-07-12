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
	ols()->gsch_init();
	ols()->set_mask(upi_group.get_mask()[0]);
}

void GSCHModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
	throw GSCH_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}

bool GSCHModuleDevice::check_gsch(int chan, unsigned int tick_count, bool full_ctrl)
{
	bool res = true;
	upi_group.set_channels(CHAN_LIST() << (UPI_CHAN_1+ (chan-1) ) );//включение только одного канала в группе
	ols()->set_channels(upi_group);
	boost::shared_array<BYTE> arr(new BYTE[tick_count*4*4]);
	for (int i = 0; i < 4; ++i)
	{
		boost::shared_array<BYTE> tmp_arr(new BYTE[tick_count*4*2]);
		ols()->read_channels(tick_count, tmp_arr.get());
		SSignalClass::Instance().toLog(QString("1 число 0х%1%2%3%4%5%6%7%8").arg(tmp_arr.get()[0], 1, 16).arg(tmp_arr.get()[1], 1, 16).arg(tmp_arr.get()[2], 1, 16).arg(tmp_arr.get()[3], 1, 16).arg(tmp_arr.get()[4], 1, 16).arg(tmp_arr.get()[5], 1, 16).arg(tmp_arr.get()[6], 1, 16).arg(tmp_arr.get()[7], 1, 16));
		SSignalClass::Instance().toLog(QString("2 число 0х%1%2%3%4%5%6%7%8").arg(tmp_arr.get()[8], 1, 16).arg(tmp_arr.get()[9], 1, 16).arg(tmp_arr.get()[10], 1, 16).arg(tmp_arr.get()[11], 1, 16).arg(tmp_arr.get()[12], 1, 16).arg(tmp_arr.get()[13], 1, 16).arg(tmp_arr.get()[14], 1, 16).arg(tmp_arr.get()[15], 1, 16));
		std::copy(tmp_arr.get(), tmp_arr.get()+tick_count*4, arr.get()+i*tick_count*4);
	}
	if(full_ctrl)
		res  = (StatCtrl(arr.get()) == 5);
	else
		res = !std::find_if(arr.get(), arr.get() + (tick_count * 4 * 4), [](BYTE val){return (val != 0x1);});

	upi_group.set_channels(CHAN_LIST());//обнуление всей группы
	ols()->set_channels(upi_group);

	return res;
}


