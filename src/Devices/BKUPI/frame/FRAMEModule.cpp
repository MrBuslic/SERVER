#pragma warning (push, 0)
#include "FRAMEModule.h"
#include "OLSModule.h"
#pragma warning (pop)

FRAMEModule::FRAMEModule() : data_includer()
{
	AddDevice<FRAMEModuleDevice>("кадр", "0");
}

bool FRAMEModule::selfTest(const QString& device)
{
	return true;
}
HWModule& FRAMEModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	(**this)->init();
	return *this;
}

FRAMEModuleDevice::FRAMEModuleDevice(ViRsrc _addr): HWDevice(),
										frame_group	 (FRAME_T_1,	    FRAME_D_2,		frame_size,		true)
{
	t_width = 0.5*1e-6;
	d_width = 250;/*125мкс*/
	int err = 0;
	if(err)
		throw FRAME_Err("модуль имитации кадра: Ошибка инициализации", err);
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}

void FRAMEModuleDevice::init()
{
	ols()->frame_init(t_width);
	ols()->set_mask(frame_group.get_mask()[0]);
}

void FRAMEModuleDevice::deinit()
{

}

void FRAMEModuleDevice::set_channels(const Chan_group& chan_group)
{
	ols()->set_channels(chan_group);
}

void FRAMEModule::set_schbk(int SCHBK)
{
	data_includer.includeSCHBK(frame.get(), (BYTE*)(&SCHBK), 4);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_schbi(int SCHBI)
{
	data_includer.includeSCHBI(frame.get(), (BYTE*)(&SCHBI), 4);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_kvit(int _kvit)
{
	data_includer.includeKVIT(frame.get(), _kvit);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_inf(BYTE_ARRAY inf_cbk, int _len)
{
	data_includer.includeCBK(frame.get(), inf_cbk.get(), _len);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_sp(BYTE_ARRAY sp, int _len)
{
	data_includer.includeSP(frame.get(), sp.get(), _len);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::init_frame(BYTE_ARRAY _frame)
{
	frame = _frame;
}
void FRAMEModule::set_psp(BYTE_ARRAY _psp)
{
	psp = _psp;
}
void FRAMEModule::add_psp()
{

}


void FRAMEModuleDevice::modify_frame(BYTE_ARRAY _frame)
{

}