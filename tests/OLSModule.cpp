#include "OLSModule.h"
#include <QTextCodec>

#pragma warning (push, 1)
#include <unols.h>
#pragma warning (pop)
ViReal64 OLSModuleDevice::pulse_period = 0.0;
bool OLSModuleDevice::gen_normal_vals = false;

Chan_group::Chan_group(int _start_chan, int _stop_chan, int n_max, bool _pos) : chan_mask(new VERY_LONG[n_max]), chan_data(new VERY_LONG[n_max]),
	start_chan(_start_chan), end_chan(_stop_chan), max_periods(n_max), cur_periods(n_max), pos(_pos)
{
	mask = form_mask(start_chan, end_chan);

	std::fill(chan_mask.get(), chan_mask.get()+max_periods, mask);
	std::fill(chan_data.get(), chan_data.get()+max_periods, pos?0:mask);
}

void Chan_group::set_mask(VERY_LONG _mask)
{
	std::fill(chan_mask.get(), chan_mask.get()+max_periods, _mask);
}
VERY_LONG Chan_group::form_mask(int _start_chan, int _end_chan)
{
	//VERY_LONG _mask = 0;
	//for (int i = _start_chan; i < _end_chan; i++)
	//{
	//	_mask |= (1i64 << i);
	//}
	//

	return ((1i64 << (_end_chan+1)) - 1) - ((1i64 << _start_chan)-1);
}

bool OLSModule::selfTest(const QString& device)
{
	return true;
}
void OLSModuleDevice::format_message(const char* msg, int err_code) const
{

}
void OLSModuleDevice::throw_error(int stat)
{

}
void OLSModuleDevice::set_channels(const Chan_group& chan_group)
{
	
}

void OLSModuleDevice::set_channel(int _chan, int _value)
{

}

void OLSModuleDevice::kprm_init(float _freq)
{

}

void OLSModuleDevice::kprd_init(float _freq)
{
	

}
void OLSModuleDevice::gsch_init()
{
	
}
float OLSModuleDevice::set_ols_freq(float _freq)
{
	return pulse_period;
}
float OLSModuleDevice::get_ols_freq()
{
	return pulse_period/1e-6;
}
void Chan_group::add_channels(VERY_LONG chans, int n)
{
}

BYTE* OLSModuleDevice::read_channels(int count)
{
	BYTE* arr = new BYTE[count * 4];

	if(gen_normal_vals)
	{
		const int len = 4096;

		QFile file("gsch_norm_chain.txt");
		if(file.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			QTextStream in(&file);
			BYTE tmp_arr[len];
			int j = 0;
			while(!in.atEnd() && (j < len))
			{
				tmp_arr[j] = in.readLine().toInt();
				++j;
			}
			file.close();
			for(int i = 0; i < (count * 4 / len); ++i)
				std::copy(tmp_arr, tmp_arr + len, arr + i * 4096);
		}
	}
	else
		std::fill(arr, arr + count * 4, 0);
	return arr;
}

void Chan_group::set_channels(const QList<int>& chan_list, int n)
{
	
}


void Chan_group::set_channels(VERY_LONG chans, int n)
{
	
}

void Chan_group::add_channels(const QList<int>& chan_list, int start_chan, int end_chan, int n)
{
	
}

OLSModuleDevice::OLSModuleDevice(ViRsrc _addr) : HWDevice()
{
	
}

OLSModuleDevice::~OLSModuleDevice()
{
	
}

OLSModule::OLSModule()
{
	//SearchDevices<OLSModuleDevice>("ÎËÑ", UNOLS_MODEL_CODE);

	AddDevice<OLSModuleDevice>("ÎËÑ", "1");

	add_dep("ÊÏÐÄ");
	add_dep("ÊÏÐÌ");
	add_dep("ÃÑ×");
}
