#include "USUWRITEModuleDevice.h"


#pragma warning (push, 0)

#include <bitset>
#pragma warning (pop)

#include <QTime>


USUWRITEModuleDevice::USUWRITEModuleDevice(ViRsrc _addr) : HWDevice(),
write_group(USU_WRITE_1, USU_WRITE_16, 1, true)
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

}

