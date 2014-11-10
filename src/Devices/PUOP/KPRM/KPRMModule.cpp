#pragma warning (push, 0)
#include "KPRMModule.h"
#include "OLSModule.h"
#pragma warning (pop)

#include <bitset>

KPRMModule::KPRMModule()
{
	AddDevice<KPRMModuleDevice>("КПРМ", "0");
	// FIXME: Oleg: boost::assign
	vhod_ant["МНА_минус_У"] = MNA_MINUS_U;
	vhod_ant["МНА_плюс_У"] = MNA_PLUS_U;
	vhod_ant["ОНА"] = ONA;
	
	rezh_arr["ПИ15"] =  CHAN_LIST() << PI15 << PSP1 << PSP2;
	rezh_arr["ВТФ"] = CHAN_LIST() << VTF << PSP1 << PSP2;
	rezh_arr["ПИ8_1_1"] = CHAN_LIST() << FM1 << PSP1 << PSP2;
	rezh_arr["ПИ8_1_2"] = CHAN_LIST() << FM1 << PSP2;
	rezh_arr["ПИ8_1_3"] = CHAN_LIST() << FM1 << PSP1;
	rezh_arr["ПИ8_1_4"] = CHAN_LIST() << FM1;
	rezh_arr["ПИ8_2_1"] = CHAN_LIST() << FM2 << PSP1 << PSP2;
	rezh_arr["ПИ8_2_2"] = CHAN_LIST() << FM2 << PSP2;
	rezh_arr["ПИ8_2_3"] = CHAN_LIST() << FM2 << PSP1;
	rezh_arr["ПИ8_2_4"] = CHAN_LIST() << FM2;
	rezh_arr["ИМ"] = CHAN_LIST() << IM << PSP1 << PSP2;
}

bool KPRMModule::selfTest(const QString& device)
{
	return true;
}
HWModule& KPRMModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	(**this)->init();
	return *this;
}

KPRMModuleDevice::KPRMModuleDevice(ViRsrc _addr): HWDevice(),
										ant_group	 (MNA_MINUS_U,	    RES_ANT,		1,		false),
										freq_group	 (FREQ_CLOCK,	    FREQ_ENABLE,	50,		true),
										rezh_group	 (PI15,				RES_REZH,		1,		false)
{
	int err = 0;// FIXME: Oleg: В каркасе ошибок нету unkprm_init(_addr, 1, 1, &handler);
	if(err)
		throw KPRM_Err("модуль КПРМ: Ошибка инициализации", err);
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}

void KPRMModuleDevice::init()
{
	ols()->kprm_init(LIT_FREQ*1e-6);
	ols()->set_mask(ant_group.get_mask()[0] | rezh_group.get_mask()[0] | freq_group.get_mask()[0]);
}

void KPRMModuleDevice::deinit()
{

}

bool KPRMModule::toggle_ant(QString ANT)
{
	switchDevice("КПРМ");
	return (**this)->toggle_ant(CHAN_LIST() << vhod_ant[ANT]);
}

bool KPRMModule::toggle_rezh(QString REZH)
{
	switchDevice("КПРМ");
	return (**this)->toggle_rezh(CHAN_LIST() << rezh_arr[REZH]);
}

bool KPRMModule::set_kprm_freq(int code_0)
{
	switchDevice("КПРМ");
	(**this)->set_kprm_freq(code_0);
	return true;
}

void KPRMModuleDevice::set_kprm_freq(int code_0)
{
	int n = 0;
	std::bitset<24> bit_code(code_0);
	unsigned int test_code = bit_code.to_ulong();
	const int max_i = 23;
	for (int i=0; i<=max_i; i++)
	{
		CHAN_LIST chan_list;
		//if(code_0 & (1 << (23-i)))
		if(bit_code[max_i - i])
			chan_list.push_back(FREQ_DATA);
		freq_group.set_channels(chan_list, n);
		add_channels(freq_group, n++);

		chan_list.push_back(FREQ_CLOCK);
		freq_group.set_channels(chan_list, n);
		add_channels(freq_group, n++);
	}

	CHAN_LIST chan_list;
	freq_group.set_channels(chan_list, n);
	add_channels(freq_group, n++);

	chan_list.push_back(FREQ_ENABLE);
	freq_group.set_channels(chan_list, n);
	add_channels(freq_group, n++);
	
	set_channels(freq_group);
}

bool KPRMModuleDevice::toggle_ant(const CHAN_LIST& channels)
{
	ant_group.set_channels(channels);
	ant_group.add_channels_mask(rezh_group.get_data()[0]&rezh_group.get_mask()[0]);
	set_channels(ant_group);

	return true;
}

bool KPRMModuleDevice::toggle_rezh(const CHAN_LIST& channels)
{
	rezh_group.set_channels(channels);
	rezh_group.add_channels_mask(ant_group.get_data()[0]&ant_group.get_mask()[0]);
	set_channels(rezh_group);

	return true;
}

void KPRMModuleDevice::add_channels(Chan_group& _group, int n)
{
	_group.set_channels_mask(_group.get_data()[n]&_group.get_mask()[n], n);
	_group.add_channels_mask(ant_group.get_data()[0]&ant_group.get_mask()[0], n);
	_group.add_channels_mask(rezh_group.get_data()[0]&rezh_group.get_mask()[0], n);
}

void KPRMModuleDevice::set_channels(const Chan_group& chan_group)
{
	ols()->set_channels(chan_group);
}

void KPRMModuleDevice::format_message(const char* msg, int err_code)
{
	// FIXME: Oleg: get error descr
	char tmp[max_buf_size] = {0};
	//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
	throw KPRM_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}
