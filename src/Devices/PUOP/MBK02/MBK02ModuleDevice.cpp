#include "MBK02ModuleDevice.h"
#include <bitset>
MBK02ModuleDevice::MBK02ModuleDevice(ViRsrc _addr) :	HWDevice()
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}
void MBK02ModuleDevice::set_channels(const Chan_group& chan_group)
{
	ols()->set_channels(chan_group);
}
void MBK02ModuleDevice::init()
{
	ols()->mbk02_init(MBK_MID*1e-6);
	//ols()->set_mask(ant_group.get_mask()[0] | power_group.get_mask()[0] | freq_group.get_mask()[0] | kpi_group.get_mask()[0]);
}
void MBK02ModuleDevice::format_message(const char* msg, int err_code) const
{
	char tmp[max_buf_size];
//	unols_error_message (handler, err_code, tmp);
	throw MBK02_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}
bool MBK02ModuleDevice::set_input_freq(float _freq)
{
	const double min_razr = 1e-6;
	float freq = ols()->set_ols_freq(_freq);
	cur_ols_freq = freq;
	return (((_freq*min_razr) - min_razr) <= freq) && ((_freq*min_razr) + min_razr) >= freq;
}


float MBK02ModuleDevice::get_input_freq()
{
	return ols()->get_ols_freq();
}
