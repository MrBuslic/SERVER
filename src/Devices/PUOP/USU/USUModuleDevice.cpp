#include "USUModuleDevice.h"


#pragma warning (push, 0)

#include <bitset>
#pragma warning (pop)

#include <QTime>


USUModuleDevice::USUModuleDevice(ViRsrc _addr) : HWDevice(),
code_group(USU_1, USU_2, 1, true)
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}

void USUModuleDevice::init()
{
	ols()->usu_init();
	ols()->set_mask(code_group.get_mask()[0]);
}

void USUModuleDevice::deinit()
{
}

void USUModuleDevice::set_channels(const Chan_group& chan_group)
{

	ols()->set_channels(chan_group, false, 1, false, true);
}

void USUModuleDevice::set_code_usu(int n)
{
	if ((n & 1) == 1)
	{
		code_group.set_channels(USU_1, 1);
	}
	else
	{
		code_group.set_channels(USU_1, 0);
	}


	if ((n & 2) == 2)
	{
		code_group.set_channels(USU_2, 1);
	}
	else
	{
		code_group.set_channels(USU_2, 0);
	}
	set_channels(code_group);
}

void USUModuleDevice::read_data(QString pathname, int count, bool raz)
{
	VERY_LONG* tmp_arr = new VERY_LONG[count];
	//ols()->usu_config();

	ols()->read_channels(count, tmp_arr);
	
	if (raz)
	{
		qbt_arr.resize(count * 2);
		for (int i = 0; i < count; i++) // Б и А
		{
			qbt_arr[2 * i] = (tmp_arr[i] & 0xFF00) >> 8;
			qbt_arr[2*i+1] = tmp_arr[i] & 0xFF;
		}

	}
	else
	{
		qbt_arr.resize(count);
		for (int i = 0; i < count; i++)
		{
			qbt_arr[i] = tmp_arr[i] & 0xFF; //только А
		}

	}

	savetofile_data(pathname);

}


void USUModuleDevice::savetofile_data(QString pathname)
{
	QFile file(pathname);
	file.open(QIODevice::WriteOnly);
	file.write(qbt_arr);
	file.close();
}