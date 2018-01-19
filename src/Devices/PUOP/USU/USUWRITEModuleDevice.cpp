#include "USUWRITEModuleDevice.h"


#pragma warning (push, 0)

#include <bitset>
#pragma warning (pop)

#include <QTime>


USUWRITEModuleDevice::USUWRITEModuleDevice(ViRsrc _addr) : HWDevice(),
write_group(USU_WRITE_1, USU_WRITE_16, 8000000, true)
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
}

void USUWRITEModuleDevice::init()
{
	ols()->usu_write_init();
	ols()->set_mask(write_group.get_mask()[0]);
}

void USUWRITEModuleDevice::deinit()
{

}

void USUWRITEModuleDevice::set_data(bool RAZR, QString _filename)
{
	QFile in_file(_filename);
	QDataStream in_stream(&in_file);
	in_file.open(QIODevice::ReadOnly);
	int ols_length = in_file.size();
	ols()->set_ols_freq_ext(1.0 / 10000000);
	if (RAZR)
		ols_length = ols_length / 2;

	write_group.set_periods(ols_length);
	unsigned char tmp_char;
	unsigned short tmp_short;
	int cnt = 0;
	while (!in_stream.atEnd())
	{
		if (RAZR)
		{
			in_stream >> tmp_short;
			write_group.set_channels_mask(tmp_short << 1, cnt);
		}
		else
		{
			in_stream >> tmp_char;
			write_group.set_channels_mask(tmp_char << 1, cnt);
		}
		cnt++;
	}
	ols()->set_channels(write_group);
}

