#include "MBK02ModuleDevice.h"
#include <bitset>
#include <QSettings>
#include <QCoreApplication>
MBK02ModuleDevice::MBK02ModuleDevice(ViRsrc _addr) :	HWDevice(),
										mbk_group	 (MBK_D0,	    MBK_END_CHAN,	1024,    true)
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
	ErrorLog::Instance().writeln("Конструктор МБК02");
	QSettings mbk_chans_settings(QCoreApplication::applicationDirPath()+"/mbk02_chans.ini", QSettings::IniFormat, NULL);
	mbk_chans.insert("MBK_D0", mbk_chans_settings.value("MBK_D0", 0).toInt());
	mbk_chans.insert("MBK_D1", mbk_chans_settings.value("MBK_D1", 1).toInt());
	mbk_chans.insert("MBK_D2", mbk_chans_settings.value("MBK_D2", 2).toInt());
	mbk_chans.insert("MBK_D3", mbk_chans_settings.value("MBK_D3", 3).toInt());
	mbk_chans.insert("MBK_D4", mbk_chans_settings.value("MBK_D4", 4).toInt());
	mbk_chans.insert("MBK_D5", mbk_chans_settings.value("MBK_D5", 5).toInt());
	mbk_chans.insert("MBK_D6", mbk_chans_settings.value("MBK_D6", 6).toInt());
	mbk_chans.insert("MBK_D7", mbk_chans_settings.value("MBK_D7", 7).toInt());

	mbk_chans.insert("MBK_POW", mbk_chans_settings.value("MBK_POW", 8).toInt());

	mbk_chans.insert("MBK_ADR0", mbk_chans_settings.value("MBK_ADR0", 9).toInt());
	mbk_chans.insert("MBK_ADR1", mbk_chans_settings.value("MBK_ADR1", 10).toInt());
	mbk_chans.insert("MBK_ADR2", mbk_chans_settings.value("MBK_ADR2", 11).toInt());
	mbk_chans.insert("MBK_ADR3", mbk_chans_settings.value("MBK_ADR3", 12).toInt());
	mbk_chans.insert("MBK_ADR4", mbk_chans_settings.value("MBK_ADR4", 13).toInt());

	mbk_chans.insert("MBK_NSMA", mbk_chans_settings.value("MBK_NSMA", 15).toInt());
	mbk_chans.insert("MBK_ZP", mbk_chans_settings.value("MBK_ZP", 16).toInt());
	mbk_chans.insert("MBK_CHT", mbk_chans_settings.value("MBK_CHT", 17).toInt());
	mbk_chans.insert("MBK_SI1", mbk_chans_settings.value("MBK_SI1", 18).toInt());
	mbk_chans.insert("MBK_ISH", mbk_chans_settings.value("MBK_ISH", 19).toInt());

	mbk_chans.insert("MBK_OKO", mbk_chans_settings.value("MBK_OKO", 20).toInt());

	mbk_chans.insert("ZAPR_1_M", mbk_chans_settings.value("ZAPR_1_M", 21).toInt());
	mbk_chans.insert("ZAPR_0_M", mbk_chans_settings.value("ZAPR_0_M", 22).toInt());
	mbk_chans.insert("ZAPR_1_R", mbk_chans_settings.value("ZAPR_1_R", 23).toInt());
	mbk_chans.insert("ZAPR_0_R", mbk_chans_settings.value("ZAPR_0_R", 24).toInt());

	mbk_speed = mbk_chans_settings.value("MBK_SPEED", 1).toDouble();
	logging = mbk_chans_settings.value("LOGGING", false).toBool();


	ErrorLog::Instance().writeln("Конструктор МБК02. каналы считаны");
	PK = "О";

}
void MBK02ModuleDevice::set_channels(const Chan_group& chan_group)
{
	ols()->set_channels(chan_group, true/*с маской*/);
}
void MBK02ModuleDevice::init()
{
	ols()->mbk02_init(1.25*1e-6);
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

CHAN_LIST MBK02ModuleDevice::list_from_byte(int byte)
{
	CHAN_LIST ret_list;
	std::bitset<8> tmp_bitset(byte);
	for (int i = 0; i < 8; i++)
	{
		if ( tmp_bitset.test(i) )
			ret_list << get_chan(QString("MBK_D%1").arg(i));
	}
	return ret_list;
}

CHAN_LIST MBK02ModuleDevice::addr_from_int(int addr)
{
	CHAN_LIST ret_list;
	std::bitset<5> tmp_bitset(addr);
	for (int i = 0; i < 5; i++)
	{
		if ( tmp_bitset.test(i) )
			ret_list << get_chan(QString("MBK_ADR%1").arg(i));
	}
	return ret_list;
}

CHAN_LIST MBK02ModuleDevice::get_chan(QString mnemo)
{
	CHAN_LIST ret_list;
	if (PK.contains("О"))
		ret_list << mbk_chans[mnemo];
	if (PK.contains("Р"))
		ret_list << (mbk_chans[mnemo] + CHANNELS_SHIFT);
	return ret_list;
}

void MBK02ModuleDevice::send_data(int subaddr, int data)
{
	mbk_group.clear_channels();
	mbk_group.set_periods(SEND_PERIODS);
	CHAN_LIST mode_chans;
	mode_chans = CHAN_LIST() << addr_from_int(subaddr) << get_chan("MBK_ZP") << mbk_chans["MBK_POW"] << (mbk_chans["MBK_POW"]+CHANNELS_SHIFT);
	CHAN_LIST clean_chans;
	clean_chans = CHAN_LIST() << mbk_chans["MBK_POW"] << (mbk_chans["MBK_POW"]+CHANNELS_SHIFT);
	mbk_group.set_channels(mode_chans, 2);
	mbk_group.set_channels(CHAN_LIST() << get_chan("MBK_NSMA") << mode_chans, 3);
	for (int i = 0; i< 6; i++)
		mbk_group.set_channels(mode_chans, 4+i);
	CHAN_LIST data_list1 = list_from_byte( (data&0xFF00)>>8 );
	CHAN_LIST data_list2 = list_from_byte( data&0xFF );
	mbk_group.set_channels(CHAN_LIST()<<data_list1<< mode_chans, 10);
	mbk_group.set_channels(CHAN_LIST()<<data_list1<<get_chan("MBK_SI1")<< mode_chans, 11);
	mbk_group.set_channels(CHAN_LIST()<<data_list1<< mode_chans, 12);
	mbk_group.set_channels(CHAN_LIST()<<data_list1<< mode_chans, 13);
	mbk_group.set_channels(CHAN_LIST()<<data_list2<< mode_chans, 14);
	mbk_group.set_channels(CHAN_LIST()<<data_list2<< get_chan("MBK_SI1")<< mode_chans, 15);
	mbk_group.set_channels(CHAN_LIST()<<data_list2<< mode_chans, 16);
	mbk_group.set_channels(CHAN_LIST()<<data_list2<< mode_chans, 17);
	mbk_group.set_channels(mode_chans, 18);
	mbk_group.set_channels(mode_chans, 19);
	//mbk_group.set_channels(mode_chans<<get_chan("MBK_OKO"), 20);
	mbk_group.set_channels(clean_chans, 20);
	mbk_group.set_channels(clean_chans, 21);
	mbk_group.set_channels(clean_chans, 22);
	ols()->set_mask(0xFFFFFFFFFFFFFFFF);
	ols()->set_channels(mbk_group, false);
}

int MBK02ModuleDevice::receive_data(int subaddr)
{
	SSignalClass::Instance().toProtocol(QString("Получение данных с ОЛС"));
	mbk_group.clear_channels();
	mbk_group.set_periods(RECEIVE_PERIODS);
	CHAN_LIST mode_chans;
	CHAN_LIST clean_chans;
	mode_chans = CHAN_LIST() << addr_from_int(subaddr) << get_chan("MBK_CHT") << mbk_chans["MBK_POW"] << (mbk_chans["MBK_POW"]+CHANNELS_SHIFT);
	clean_chans = CHAN_LIST() << mbk_chans["MBK_POW"] << (mbk_chans["MBK_POW"]+CHANNELS_SHIFT);
	mbk_group.set_channels(mode_chans, 2);
	mbk_group.set_channels(CHAN_LIST()<<get_chan("MBK_NSMA")<< mode_chans, 3);
	for (int i = 0; i< 6; i++)
		mbk_group.set_channels(mode_chans, 4+i);
	mbk_group.set_channels(CHAN_LIST()<<get_chan("MBK_SI1")<< mode_chans, 10);
	for (int i = 0; i< 6; i++)
		mbk_group.set_channels(mode_chans, 11+i);
	mbk_group.set_channels(CHAN_LIST()<<get_chan("MBK_SI1")<< mode_chans, 17);
	for (int i = 0; i< 6; i++)
		mbk_group.set_channels(mode_chans, 18+i);
	//mbk_group.set_channels(mode_chans<<get_chan("MBK_OKO"), 24);
	mbk_group.set_channels(clean_chans, 24);
	mbk_group.set_channels(clean_chans, 25);
	mbk_group.set_channels(clean_chans, 26);

	ols()->set_mask(0xFFFFFF00FFFFFF00);
	ols()->set_channels(mbk_group, false);
	int expected_periods = RECEIVE_PERIODS;
	int received_periods = ols()->get_count();

	SSignalClass::Instance().toProtocol(QString("Ожидается периодов %1, принято %2").arg(expected_periods).arg(received_periods));
	if (expected_periods > received_periods)
	{
		SSignalClass::Instance().toLog("Принято недостаточно периодов");
		SSignalClass::Instance().toProtocol(QString("Ошибка числа периодов. Завершение получения данных с ОЛС"));
		return NULL;
	}

	boost::shared_array<VERY_LONG> tmp_data = boost::shared_array<VERY_LONG>(new VERY_LONG[received_periods]);

	ols()->read_data_long(received_periods, tmp_data.get());

	bool sync_imp = false;

	int tmp_word = 0;

	VERY_LONG sync_mask = chans_to_mask(get_chan("MBK_SI1"));
	if (logging)
	{
		SSignalClass::Instance().toLog(QString("Маска синхр %1").arg(sync_mask, 32, 16, QChar('0')));
		SSignalClass::Instance().toLog("==================Принято====================");
	}
	for (int i = 0; i < received_periods; i++)
	{
		if ( ( tmp_data[i] & sync_mask ) != 0)
		{
			sync_imp = true;
			if (logging)
				SSignalClass::Instance().toLog("Detected sync");
		}
		
		if (sync_imp && ( ( tmp_data[i] & sync_mask ) ==0 ))
		{
			sync_imp = false;

			tmp_word <<= 8;

			if (PK.contains("О"))
				tmp_word += tmp_data[i] & 0xFF;
			if (PK.contains("Р"))
				tmp_word += ((tmp_data[i] & 0xFF00000000) >> 32);
		}
		if (logging)
			SSignalClass::Instance().toLog(QString("0x%1").arg(tmp_data[i], 32, 16, QChar('0')));
	}
	if (logging)
		SSignalClass::Instance().toLog("===============================================");

	SSignalClass::Instance().toProtocol(QString("Завершено получение данных с ОЛС"));
	return tmp_word;
}

VERY_LONG MBK02ModuleDevice::chans_to_mask(CHAN_LIST tmp_list)
{
	VERY_LONG mask = 0;
	for (int i=0; i< tmp_list.count(); i++)
		mask+= (1i64 << tmp_list[i]);
	return mask;
}

void MBK02ModuleDevice::start_register(uint periods_count) {
	ols()->start_register(mbk_speed, periods_count);
}

/*void MBK02ModuleDevice::start_register()
{
	ols()->start_register(mbk_speed);
}*/

void MBK02ModuleDevice::stop_register(uint expected_periods)
//void MBK02ModuleDevice::stop_register()
{
//	int expected_periods = 50000;
	int received_periods = ols()->get_count();

	if (expected_periods > received_periods) {
//	if (expected_periods > received_periods) {
		SignalClass::Instance().toProtocols(QString("Принято периодов %1, ожидаелось периодов %2").arg(received_periods).arg(expected_periods));
		throw std::exception("Принято недостаточно периодов");
	}

	boost::shared_array<VERY_LONG> arr = boost::shared_array<VERY_LONG>(new VERY_LONG[received_periods]);
	ols()->stop_register(arr.get(), received_periods);

	counter_0 = 0;
	counter_1 = 0;
	bool found_0 = false;
	bool found_1 = false;



	VERY_LONG tmp_word = 0;
	n = 0;
	reg_word = "0x";
	VERY_LONG zapr_0_mask = chans_to_mask(CHAN_LIST() <<  mbk_chans["ZAPR_0_M"] <<  mbk_chans["ZAPR_0_R"] <<  (mbk_chans["ZAPR_0_M"]+CHANNELS_SHIFT)<<  (mbk_chans["ZAPR_0_R"]+CHANNELS_SHIFT));
	VERY_LONG zapr_1_mask = chans_to_mask(CHAN_LIST() <<  mbk_chans["ZAPR_1_M"] <<  mbk_chans["ZAPR_1_R"] <<  (mbk_chans["ZAPR_1_M"]+CHANNELS_SHIFT)<<  (mbk_chans["ZAPR_1_R"]+CHANNELS_SHIFT));

	//ErrorLog::Instance().writeln("Begin KPI");
	for (int i = received_periods-1; i >= 0; --i)
	{
		//ErrorLog::Instance().writeln(QString("0x%1").arg(arr[i], 32, 16, QChar('0')));
		if ( (arr[i] & zapr_0_mask ) == 0)
		{
			found_0 = true;
		}
		if ( found_0 && ( (arr[i] & zapr_0_mask) == zapr_0_mask) )
		{
			counter_0++;
			n++;
			tmp_word <<= 1;
			found_0 = false;
			if ( (n%4) == 0 )
			{
				reg_word += QString("%1").arg(tmp_word&0xF, 1, 16, QChar('0'));
				tmp_word = 0;
			}
		}

		if ( (arr[i] & zapr_1_mask) == 0)
		{
			found_1 = true;
		}
		if (found_1 && ( (arr[i] & zapr_1_mask) == zapr_1_mask) )
		{
			counter_1++;
			tmp_word <<= 1;
			n++;
			tmp_word += 1;
			found_1 = false;
			if ( (n%4) == 0 )
			{
				reg_word += QString("%1").arg(tmp_word&0xF, 1, 16, QChar('0'));
				tmp_word = 0;
			}
		}

	}
	if ((n != 128)&&logging)
	{
		VERY_LONG zapr_0_M_mask = chans_to_mask(CHAN_LIST() << mbk_chans["ZAPR_0_M"]);
		VERY_LONG zapr_0_R_mask = chans_to_mask(CHAN_LIST() << mbk_chans["ZAPR_0_R"]);
		VERY_LONG zapr_1_M_mask = chans_to_mask(CHAN_LIST() << mbk_chans["ZAPR_1_M"]);
		VERY_LONG zapr_1_R_mask = chans_to_mask(CHAN_LIST() << mbk_chans["ZAPR_1_R"]);
		VERY_LONG zapr_0_M_mask_res = chans_to_mask(CHAN_LIST() << (mbk_chans["ZAPR_0_M"]+CHANNELS_SHIFT));
		VERY_LONG zapr_0_R_mask_res = chans_to_mask(CHAN_LIST() << (mbk_chans["ZAPR_0_R"]+CHANNELS_SHIFT));
		VERY_LONG zapr_1_M_mask_res = chans_to_mask(CHAN_LIST() << (mbk_chans["ZAPR_1_M"]+CHANNELS_SHIFT));
		VERY_LONG zapr_1_R_mask_res = chans_to_mask(CHAN_LIST() << (mbk_chans["ZAPR_1_R"]+CHANNELS_SHIFT));
		QFile err_kpi("c:/err_kpi.csv");
		QDataStream err_kpi_stream(&err_kpi);
		err_kpi.open(QIODevice::WriteOnly);
		for (int i = 0; i < received_periods; i++)
		{
			err_kpi_stream << (short)(  ((arr[i] & zapr_0_M_mask) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_0_R_mask) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_1_M_mask) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_1_R_mask) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_0_M_mask_res) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_0_R_mask_res) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_1_M_mask_res) == 0) ? 0 : 1);
			err_kpi_stream << (short)(  ((arr[i] & zapr_1_R_mask_res) == 0) ? 0 : 1);
		}
		err_kpi.close();
	}
	//ErrorLog::Instance().writeln("End KPI");
}
void MBK02ModuleDevice::get_stat(int& _counter_0, int& _counter_1)
{
	_counter_0 = counter_0;
	_counter_1 = counter_1;
}
QString MBK02ModuleDevice::get_word()
{
	return reg_word;
}

int MBK02ModuleDevice::get_n()
{
	return n;
}


void MBK02ModuleDevice::process_file(QString _file_name)
{
	QFile in_file(_file_name);
	QTextStream in_stream(&in_file);
	in_file.open(QIODevice::ReadOnly | QIODevice::Text);
	awaited.clear();
	int tmp_size = 0;
	while (!in_stream.atEnd())
	{
		QString tmp_str = in_stream.readLine();
		if (tmp_str.length() > len)
			throw MBK02_Err("Несоответствие длины строки", 0);
		tmp_str = tmp_str.toUpper();
		AWAITED_FRAME tmp_frame;
		CHAN_LIST tmp_chan_list;
		VERY_LONG tmp_mask = 0;
		for (int i =0; i< tmp_str.length(); i++)
		{
			QChar tmp_ch = tmp_str[i];
			tmp_frame << Detect();
			if (tmp_ch == '0')
			{
				tmp_mask |= (1i64 << i);
			}
			else
			if (tmp_ch == '1')
			{
				tmp_mask |= (1i64 << i);
				tmp_chan_list << get_chan(QString("MBK_D%1").arg(i));
			}
			else
			if (tmp_ch == 'L')
			{
				tmp_frame[i].Low = true;
			}
			else
			if (tmp_ch == 'H')
			{
				tmp_frame[i].High = true;
			}
			else
			if (tmp_ch == 'Z')
			{

			}
			else
				throw MBK02_Err(QString("Несоответствие формату: символ %1").arg(tmp_str[i]).toLocal8Bit(), 1);
		}
		mbk_group.set_channels(tmp_chan_list, tmp_size);
		mbk_group.set_mask(tmp_mask, tmp_size);
		awaited << tmp_frame;
		tmp_size++;
	}
	mbk_group.set_periods(tmp_size);
	set_channels(mbk_group);
	boost::shared_array<DWORD> tmp_data = boost::shared_array<DWORD>(new DWORD[tmp_size*2]);
	ols()->read_data(tmp_size, tmp_data.get());
	for (int i = 0; i< tmp_size; i++)
	{
		std::bitset<32> tmp_bitset((unsigned long long)tmp_data[i]);
		for (int j = 0; j< len; j++)
		{
			if ( awaited[i][j].High && !tmp_bitset.test(j) )
				throw MBK02_Err(QString("Неверный считанный разряд \"1\" кадр %1 бит %2").arg(i).arg(j).toLocal8Bit(), 2);
			if ( awaited[i][j].Low && tmp_bitset.test(j) )
				throw MBK02_Err(QString("Неверный считанный разряд \"0\" кадр %1 бит %2").arg(i).arg(j).toLocal8Bit(), 2);
		}
	}
}

