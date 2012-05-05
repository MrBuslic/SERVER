#include "RS422Module.h"

#pragma warning (push, 1)
extern "C" 
{
#include <vtvm6068.h>
}
#pragma warning (pop)

RS422ModuleDevice::RS422ModuleDevice(ViRsrc _addr) : HWDevice(), addr(_addr)
{
	int stat = vtvm6068_init(_addr, 1, 1, &handler);
	if(stat)
	{
		throw std::exception("ячейка 422: Ошибка инициализации");
	}
}

RS422ModuleDevice::~RS422ModuleDevice()
{
	vtvm6068_close(handler);
}

RS422Module::RS422Module()
{
	SearchDevices<RS422ModuleDevice>("RS-422", vtvm6068_MODEL_CODE);

	add_dep("ЦБК");
}

bool RS422Module::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[RS422ModuleDevice::max_buf_size];

	ViInt16 test_res;

	ViPString tmp_s = new ViChar[256];
	if(vtvm6068_self_test((**this)->handler, &test_res, tmp_s))
	{
		err_msg = tmp_s;
		return false;
	}

	err_msg = device+": протестирован успешно";

	return true;
}
