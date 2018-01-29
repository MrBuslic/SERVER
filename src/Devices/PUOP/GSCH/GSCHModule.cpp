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
	try
	{
		switchDevice(dep_name);
		(**this)->set_Adr(dev_name, _dev);
		SSignalClass::Instance().toLog(QString("Установлена зависимость %1 %2").arg(dep_name).arg(dev_name));

		(**this)->init();
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what()); 
	}

	return *this;
}

GSCHModuleDevice::GSCHModuleDevice(ViRsrc _addr): HWDevice(), 
							upi_group (UPI_CHAN_1, UPI_CHAN_4, 1, false/*активный уровень 0*/),
							osc_group (T_CHAN_1, OSC_CHAN_4, 250, true),
							oscilator_running(false),
							periods(250)
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
	arr = boost::shared_array<BYTE>(new BYTE[TICK_COUNT/2]);
}

void GSCHModuleDevice::init()
{
	ols()->gsch_init();
	ols()->set_mask(upi_group.get_mask()[0]);
}

void GSCHModuleDevice::deinit()
{

}

void GSCHModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам  // FIXME: Oleg
	throw GSCH_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}

bool GSCHModuleDevice::check_gsch(int chan, unsigned int tick_count, bool full_ctrl, bool kprd_rezh)
{
	ols()->stop_ols(GENERATOR);
	ols()->gsch_init();
	ols()->set_mask(upi_group.get_mask()[0]);
	bool res = true;
	upi_group.set_channels(CHAN_LIST() << (UPI_CHAN_1 + (chan-1) ) );//включение только одного канала в группе
	ViUInt32 form_mask[2] = {0xFFFFFFFC,0xFFFFFFFF};
	ols()->set_gen_state(form_mask, 0);
	ols()->set_channels(upi_group);
	// TODO: Oleg: закешировать tick_count / 8
//	arr.reset(new BYTE[tick_count/8]);
	int symbols = 0;
	// FIXME: Oleg: std::fill
	for (int i = 0; i < (tick_count/8); i++)
	{
		arr[i] = 0;
	}
	while (symbols < tick_count)
	{
		// FIXME: magic -> static const
		boost::shared_array<VERY_LONG> tmp_arr(new VERY_LONG[1000000]);
		ols()->read_channels(1000000, tmp_arr.get());
		bool first_one = false;
		bool save_now = false;
		bool already_saved = false;
		for (int j = 0; j < (1000000); j++)
		{
			if ((tmp_arr[j] & 2) == 0)
			{
				already_saved = false;
				first_one = false;
				save_now = false;
			}
			else
			{
				if (!already_saved)
				{
					if (!save_now)
					{
						if (!first_one)
							first_one = true;
						else
							save_now = true;
					}
					else
					{
						symbols++;
						arr[symbols/8] += ((tmp_arr[j] & 1) << (symbols - (symbols/8)*8));
						already_saved = true;
						if (symbols == tick_count)
							break;
					}
				}
			}
		}
		if (symbols == 0)
		{
			SSignalClass::Instance().toLog("Нет регистрируемых сигналов", 
				ClientMessage::msgDebugLogging);
			ols()->set_gen_state(form_mask, 1);
			upi_group.set_channels(CHAN_LIST());//обнуление всей группы
			ols()->set_channels(upi_group);
			return false;
		}
		SSignalClass::Instance().toLog(QString("%1%").arg(symbols*100/tick_count), 
			ClientMessage::msgDebugLogging);
	}
	if(full_ctrl)
	{
		res  = ((kprd_rezh ? StatCtrl_new(arr.get()) : StatCtrl(arr.get())) == 5);

		// FIXME: Oleg: std::ofstream
		//FILE* fi = fopen("c:/gsch.txt", "wb+");
		//fwrite(arr.get(), tick_count/8, 1, fi);
		//fclose(fi);


/*
		class
		{
		public:	BYTE operator ( ) (BYTE& elem ) const 
			{
				BYTE tmp = 0;
				for(int i = 0; i < 7; ++i)
					tmp |= (((elem >> i) & 1) << (7 - i));
				return tmp;
			}
		} ShiftCycleBits;
		

		std::transform (arr.get(), arr.get() + tick_count/8 ,arr.get(), ShiftCycleBits);
		if(StatCtrl(arr.get()) == 5)
			SSignalClass::Instance().toProtocol("Статистический контроль перевернутых байт ГСЧ НОРМА");
		else
			SSignalClass::Instance().toProtocol("Статистический контроль перевернутых байт ГСЧ НЕ НОРМА");
*/

	}
	else
	{
		//std::for_each(arr.get()+1, arr.get() + (tick_count/8), [](BYTE val){SSignalClass::Instance().toLog(QString::number(val, 16));});
		BYTE* itr = std::find_if(arr.get() + 1, arr.get() + (tick_count / 8),
			[](BYTE val)
		{
			return (val != 0xFF);
		});
		res = (itr != (arr.get() + (tick_count / 8)));
		//res = (std::find_if(arr.get()+1, arr.get() + (tick_count/8), 
		//	[](BYTE val)
		//	{
		//		return (val != 0xFF);
		//	}
		//) != (arr.get() + (tick_count/8)));
	}
	ols()->set_gen_state(form_mask, 1);
	upi_group.set_channels(CHAN_LIST());//обнуление всей группы
	ols()->set_channels(upi_group);

	if (oscilator_running)
	{
		ols()->oscilator_init(osc_freq);
		ols()->set_mask(osc_group.get_mask()[0]);
		ols()->set_channels(osc_group, false, -1);
	}
	return res;
}


void GSCHModuleDevice::generate_frame(float _freq, int _periods, int length, bool _forward)
{
	osc_freq = _freq;
	ols()->stop_ols(GENERATOR);
	ols()->oscilator_init(osc_freq);
	osc_group.set_periods(_periods);
	periods = _periods;
	osc_group.clear_channels();
	for (int i = 0; i < (periods/2); i++)
		osc_group.set_channels(CHAN_LIST() << OSC_CHAN_1 << OSC_CHAN_2 << OSC_CHAN_3 << OSC_CHAN_4, i);

	if (_forward)
		for (int j = 0; j < length; j++)
			osc_group.add_channels(CHAN_LIST() << T_CHAN_1 << T_CHAN_2, j);
	else
		for (int j = periods-1; j > periods-1-length; j--)
			osc_group.add_channels(CHAN_LIST() << T_CHAN_1 << T_CHAN_2, j);
	ols()->set_mask(osc_group.get_mask()[0]);
	ols()->set_channels(osc_group, false, -1);
	oscilator_running = true;
}
