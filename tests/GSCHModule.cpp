#include "GSCHModule.h"

extern "C"
{
	#include "mkpa.h"
}
#include <QMessageBox>
GSCHModule::GSCHModule()
{
	AddDevice<GSCHModuleDevice>("ГСЧ", "0");
}

bool GSCHModule::selfTest(const QString& device)
{
	return true;
}
HWModule& GSCHModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<class HWDevice> _dev)
{
	return *this;
}

GSCHModuleDevice::GSCHModuleDevice(ViRsrc _addr): HWDevice(), 
							upi_group (UPI_CHAN_1, UPI_CHAN_4, 1, false/*активный уровень 0*/)
{
	
}

void GSCHModuleDevice::init()
{

}
void GSCHModuleDevice::format_message(const char* msg, int err_code)
{
	
}

bool GSCHModuleDevice::check_gsch(int chan, unsigned int tick_count, bool full_ctrl)
{
	bool res = true;
	upi_group.set_channels(CHAN_LIST() << (UPI_CHAN_1+ (chan-1) ) );//включение только одного канала в группе
	ols()->set_channels(upi_group);

	boost::shared_array<BYTE> arr(new BYTE[tick_count*4*4]);
	for (int i = 0; i < 4; ++i)
	{
		boost::shared_array<BYTE> tmp_arr(new BYTE[tick_count*4*2]);
		ols()->read_channels(tick_count, tmp_arr.get());
		std::copy(tmp_arr.get(), tmp_arr.get()+tick_count*4, arr.get()+i*tick_count*4);
	}
	if(full_ctrl)
		res  = (StatCtrl(arr.get()) == 5);
	else
		res = !std::find_if(arr.get(), arr.get() + (tick_count * 4 * 4), [](BYTE val){return (val != 0xFF);});

	upi_group.set_channels(CHAN_LIST());//обнуление всей группы
	ols()->set_channels(upi_group);

	return res;
}


