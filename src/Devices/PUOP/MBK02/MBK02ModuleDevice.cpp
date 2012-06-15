#include "MBK02ModuleDevice.h"
#include <bitset>
MBK02ModuleDevice::MBK02ModuleDevice(ViRsrc _addr) :	HWDevice(),
										mbk_group	 (MBK_START_CHAN,	    MBK_END_CHAN,	1024,    true)
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}
void MBK02ModuleDevice::set_channels(const Chan_group& chan_group)
{
	ols()->set_channels(chan_group, true/*с маской*/);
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
				tmp_mask |= (1 << i);
			}
			else
			if (tmp_ch == '1')
			{
				tmp_mask |= (1 << i);
				tmp_chan_list << (MBK_START_CHAN + i);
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
	DWORD* tmp_data = ols()->read_data(tmp_size);
	for (int i = 0; i< tmp_size; i++)
	{
		std::bitset<32> tmp_bitset((unsigned long long)tmp_data[i]);
		for (int j = 0; j< len; j++)
		{
			if ( awaited[i][j].High && !tmp_bitset.test(j) )
			{
				throw MBK02_Err(QString("Неверный считанный разряд \"1\" кадр %1 бит %2").arg(i).arg(j).toLocal8Bit(), 2);
			}
			if ( awaited[i][j].Low && tmp_bitset.test(j) )
			{
				throw MBK02_Err(QString("Неверный считанный разряд \"0\" кадр %1 бит %2").arg(i).arg(j).toLocal8Bit(), 2);
			}
		}
	}
}