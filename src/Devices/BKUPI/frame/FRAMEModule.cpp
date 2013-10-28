#pragma warning (push, 0)
#include "FRAMEModule.h"
#include "OLSModule.h"
#include <bitset>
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
			frame_group	 (FRAME_T_1,	    FRAME_D_2,		FRAME_SIZE*d_width,		true)
{
	//inf 35 36 | 1 2   ti  37 38 | 3 4
	t_width = (125*1e-6)/d_width;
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
	ols()->set_channels(chan_group, false, -1);
}

void FRAMEModule::set_schbk(int SCHBK)
{
	std::bitset<32> schbk_set(SCHBK);
	BYTE_ARRAY schbk_arr = BYTE_ARRAY(new BYTE[32]);
	for (int i = 0; i< 32; i++)
		if (schbk_set.test(i))
			schbk_arr[i] = 0xF0;
		else
			schbk_arr[i] = 0x0F;
	data_includer.includeSCHBK(frame.get(), schbk_arr.get(), 32);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_schbi(int SCHBI)
{
	std::bitset<32> schbi_set(SCHBI);
	BYTE_ARRAY schbi_arr = BYTE_ARRAY(new BYTE[32]);
	for (int i = 0; i< 32; i++)
		if (schbi_set.test(i))
			schbi_arr[i] = 0xF0;
		else
			schbi_arr[i] = 0x0F;
	data_includer.includeSCHBI(frame.get(), schbi_arr.get(), 32);
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_kvit(int _kvit, int line_num)
{
	data_includer.includeKVIT(frame.get(), _kvit, line_num);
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
	add_psp();
	(**this)->modify_frame(frame);
}
void FRAMEModule::set_psp(BYTE_ARRAY _psp)
{
	psp = _psp;
}
void FRAMEModule::add_psp()
{
	for (int i = 0; i < FRAMEModuleDevice::STRING_COUNT; i++)
		for (int j = 0; j < FRAMEModuleDevice::STRING_SIZE; j++)
			frame[i*FRAMEModuleDevice::STRING_SIZE+j] = (frame[i*FRAMEModuleDevice::STRING_SIZE+j] ^ psp[j]);
}


void FRAMEModuleDevice::modify_frame(BYTE_ARRAY _frame)
{
	for (int i = 0; i < FRAME_SIZE/8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			//frame_group.set_channels(CHAN_LIST() << FRAME_T_1 << FRAME_T_2, (i*8 + j)*d_width);
			//if (_frame[i] & (1 << j))
			//	for (int k = 0; k < d_width; k++)
			//		frame_group.set_channels(CHAN_LIST() << FRAME_D_1 << FRAME_D_2, (i*8 + j)*d_width+k);

			if (_frame[i] & (1 << j))
			{
				frame_group.set_channels(CHAN_LIST() << FRAME_D_1 << FRAME_D_2, (i*8 + j)*d_width);
				frame_group.set_channels(CHAN_LIST() << FRAME_T_1 << FRAME_T_2 << FRAME_D_1 << FRAME_D_2, (i*8 + j)*d_width+1);
			}
			else
				frame_group.set_channels(CHAN_LIST() << FRAME_T_1 << FRAME_T_2, (i*8 + j)*d_width+1);
			
		}
	}

	set_channels(frame_group);
}


void FRAMEModule::setMode(QString _mode)
{
	data_includer.setMode(_mode);
}

void FRAMEModule::setModeParams(QList<int> _params)
{
	data_includer.setModeParams(_params);
}