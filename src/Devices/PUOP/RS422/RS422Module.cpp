#include "RS422Module.h"

#pragma warning (push, 0)
// disabled warnings
extern "C" 
{
#include <vtvm6068.h>
}
#pragma warning (pop)

RS422ModuleDevice::RS422ModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

RS422ModuleDevice::~RS422ModuleDevice()
{
	deinit();
}

void RS422ModuleDevice::init()
{
	if(int stat = vtvm6068_init(get_rsrc_addr(), 1, 1, &handler))
		throw std::exception("ячейка 422: Ошибка инициализации");
}

void RS422ModuleDevice::deinit()
{
	vtvm6068_close(handler);
}

RS422Module::RS422Module()
{
	RenewDevices();
	add_dep("ЦБК");
}

void RS422Module::RenewDevices()
{
	SearchDevices<RS422ModuleDevice>("RS-422", vtvm6068_MODEL_CODE);
}

bool RS422Module::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[RS422ModuleDevice::max_buf_size];

	ViInt16 test_res;

	if(vtvm6068_self_test((**this)->handler, &test_res, tmp_str))
	{
		err_msg = tmp_str;
		return false;
	}

	err_msg = device+": протестирован успешно";
	(**this)->tested = true;
	return true;
}
