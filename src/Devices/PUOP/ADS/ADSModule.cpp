#pragma warning (push, 0)
extern "C"
{
	#include <unads128.h>
}

#include "ADSModule.h"
#include <QTextCodec>
#include <bitset>
#include <QTimer>
#pragma warning (pop)

bool ADSModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;
	err_msg = device + ": ";
	return (**this)->selfTest(err_msg);
}

void ADSModule::set_dev_num(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map[i] = boost::dynamic_pointer_cast<ADSModuleDevice, HWDevice>(_dev);
}

bool ADSModule::set_levels(double u0_plus, double u1_plus, double u0_minus, double u1_minus)
{
	switch_to_device(1)->conf_analog_mask(ads1_plus_mask, u0_plus, u1_plus);
	switch_to_device(1)->conf_analog_mask(ads1_minus_mask, -u0_minus, -u1_minus);

	switch_to_device(2)->conf_analog_mask(ads2_plus_mask, u0_plus, u1_plus);
	switch_to_device(2)->conf_analog_mask(ads2_minus_mask, -u0_minus, -u1_minus);
	return true;
}

ADSModule::ADSModule()
{
	RenewDevices();
	add_dep("АДС128 №1");
	add_dep("АДС128 №2");
}

void ADSModule::RenewDevices()
{
	SearchDevices<ADSModuleDevice>("АДС128", UNADS128_MODEL_CODE);
}

bool ADSModule::check_data_detail(INT_INT_VECT all_chans, int _ads_num)
{
	bool res = true;
	std::map<int, int> chan_count;
	std::map<int, int> cur_chan_count;

	for (int ii = 0; ii < all_chans.size(); ++ii)
	{
		INT_VECT tmp_vect = all_chans[ii];
		for (int jj = 0; jj < tmp_vect.size(); ++jj)
		{
			chan_count[tmp_vect[jj]] += 1;
		}
	}


	for (int ii = 0; ii < all_chans.size(); ++ii)
	{
		int min_begin = -1;
		int max_begin = -1;
		int min_end = -1;
		int max_end = -1;

		for (int i=0; i<( (**this)->word_count* 8); i++)
		{

			MEAS_TYPE right_imp = BELOW; 
			MEAS_TYPE wrong_imp = ABOVE; 

			if ( (_ads_num == 1) && ( (i & ads1_plus_mask) != 0 ) )
			{
				MEAS_TYPE right_imp = ABOVE; 
				MEAS_TYPE wrong_imp = BELOW; 
			}

			if (std::find(all_chans[ii].begin(), all_chans[ii].end(), i+1)!= all_chans[ii].end())
			{
				//найдено
				if ( ((**this)->pyro_channels[i].pyro_impulses[right_imp].count() == chan_count[i]) && ((**this)->pyro_channels[i].pyro_impulses[wrong_imp].count() == (chan_count[i]+1)) )
				{
					int tmp_begin_ind = (**this)->pyro_channels[i].pyro_impulses[right_imp][cur_chan_count[i]].begin_ind;
					int tmp_end_ind = (**this)->pyro_channels[i].pyro_impulses[right_imp][cur_chan_count[i]].end_ind;
					int tmp_len = tmp_end_ind - tmp_begin_ind;
					cur_chan_count[i] += 1;
					if ( (tmp_begin_ind < min_begin) || (min_begin != -1) )
						min_begin = tmp_begin_ind;
					if ( (tmp_begin_ind > max_begin) || (max_begin != -1) )
						max_begin = tmp_begin_ind;
					if ( (tmp_end_ind < min_end) || (min_end != -1) )
						min_end = tmp_end_ind;
					if ( (tmp_end_ind > max_end) || (max_end != -1) )
						max_end = tmp_end_ind;

					if ( (tmp_len < 5) || (tmp_len > 12) )
					{
						res = false;
						(**this)->err_list << QString("Длительность импульса команды %1 не норма на канале %2 (%3 импульсов)").arg(ii+1).arg(i+1).arg(tmp_len);
					}
				}
				else
				{
					res = false;
					(**this)->err_list << QString("Не норма на ожидаемом канале %1").arg(i+(**this)->pyro_ads_start_chan+1);
					(**this)->err_list << "Импульсы ниже:";
					for (int j =0; j < (**this)->pyro_channels[i].pyro_impulses[BELOW].count(); j++)
						(**this)->err_list << QString(" Начало импульса %1 конец импульса %2").arg((**this)->pyro_channels[i].pyro_impulses[BELOW][j].begin_ind).arg((**this)->pyro_channels[i].pyro_impulses[BELOW][j].end_ind);
					(**this)->err_list << "Импульсы между:";
					for (int j =0; j < (**this)->pyro_channels[i].pyro_impulses[BETWEEN].count(); j++)
						(**this)->err_list << QString(" Начало импульса %1 конец импульса %2").arg((**this)->pyro_channels[i].pyro_impulses[BETWEEN][j].begin_ind).arg((**this)->pyro_channels[i].pyro_impulses[BETWEEN][j].end_ind);
					(**this)->err_list << "Импульсы над:";
					for (int j =0; j < (**this)->pyro_channels[i].pyro_impulses[ABOVE].count(); j++)
						(**this)->err_list << QString(" Начало импульса %1 конец импульса %2").arg((**this)->pyro_channels[i].pyro_impulses[ABOVE][j].begin_ind).arg((**this)->pyro_channels[i].pyro_impulses[ABOVE][j].end_ind);

				}
			}
			else
			{
				if ( ((**this)->pyro_channels[i].pyro_impulses[BETWEEN].count() != 0) || ((**this)->pyro_channels[i].pyro_impulses[right_imp].count() != 0) )
				{
					res = false;
					(**this)->err_list << QString("Не норма на неожидаемом канале %1").arg(i+1);
					(**this)->err_list << "Импульсы ниже:";
					for (int j =0; j < (**this)->pyro_channels[i].pyro_impulses[BELOW].count(); j++)
						(**this)->err_list << QString(" Начало импульса %1 конец импульса %2").arg((**this)->pyro_channels[i].pyro_impulses[BELOW][j].begin_ind).arg((**this)->pyro_channels[i].pyro_impulses[BELOW][j].end_ind);
					(**this)->err_list << "Импульсы между:";
					for (int j =0; j < (**this)->pyro_channels[i].pyro_impulses[BETWEEN].count(); j++)
						(**this)->err_list << QString(" Начало импульса %1 конец импульса %2").arg((**this)->pyro_channels[i].pyro_impulses[BETWEEN][j].begin_ind).arg((**this)->pyro_channels[i].pyro_impulses[BETWEEN][j].end_ind);
					(**this)->err_list << "Импульсы над:";
					for (int j =0; j < (**this)->pyro_channels[i].pyro_impulses[ABOVE].count(); j++)
						(**this)->err_list << QString(" Начало импульса %1 конец импульса %2").arg((**this)->pyro_channels[i].pyro_impulses[ABOVE][j].begin_ind).arg((**this)->pyro_channels[i].pyro_impulses[ABOVE][j].end_ind);
				}

			}

		}

		if ((max_begin - min_begin) > 1)
		{
			(**this)->err_list << QString("Начало команды %1 не синхронно по линиям").arg(ii+1);
			res = false;
		}

		if ((max_end - min_end) > 1)
		{
			(**this)->err_list << QString("Окончание команды %1 не синхронно по линиям").arg(ii+1);
			res = false;
		}


	}
	return res;

}