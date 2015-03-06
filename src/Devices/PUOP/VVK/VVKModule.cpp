#pragma warning (push, 0) 
#include "VVKModule.h"
#include <unvvk4.h>
#include <QTextCodec>
#pragma warning (pop) 

bool VVKModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[VVKModuleDevice::max_buf_size];

	ViInt16 test_res;

	err_msg = device;

	if(unvvk4_self_test((**this)->handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";

	return true;
}

VVKModule::VVKModule()
{
	RenewDevices();
}

void VVKModule::RenewDevices()
{
	SearchDevices<VVKModuleDevice>("ВВК4", UNVVK4_MODEL_CODE);
	SearchDevices<VVKModuleDevice>("ВВК5", UNVVK5_MODEL_CODE);
}

void VVKModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unvvk4_error_message (handler, err_code, tmp);
	throw VVK_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}

void VVKModuleDevice::deinit()
{
	unvvk4_close(handler);
}

void VVKModuleDevice::init()
{
	int err = unvvk4_init(get_rsrc_addr(), 1, 1, &handler);
	if(err)
		throw VVK_Err("модуль ВВК: Ошибка инициализации", err);
}

VVKModuleDevice::~VVKModuleDevice()
{
	deinit();
}

VVKModuleDevice::VVKModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

void VVKModuleDevice::switch_chan_on(int in_chan, char* chan_list)
{
	int err = unvvk4_commut_ListOutput(handler, in_chan, chan_list, "");
	if (err)
		format_message("Ошибка подключения каналов ВВК 0x%X (%s)", err);
}
void VVKModuleDevice::switch_chan_on(int in_chan, int n_chan)
{
	int err = unvvk4_commut_Output(handler, in_chan, n_chan, 1);
	if (err)
		format_message("Ошибка подключения каналов ВВК 0x%X (%s)", err);
}
void VVKModuleDevice::switch_chan_off(int in_chan, char* chan_list)
{
	int err = unvvk4_commut_ListOutput(handler, in_chan, "", chan_list);
	if (err)
		format_message("Ошибка отключения каналов ВВК 0x%X (%s)", err);
}
void VVKModuleDevice::switch_chan_off(int in_chan, int n_chan)
{
	int err = unvvk4_commut_Output(handler, in_chan, n_chan, 0);
	if (err)
		format_message("Ошибка отключения каналов ВВК 0x%X (%s)", err);
}

void VVKModuleDevice::config_r()
{
	int err = unvvk4_config_MeasureLine(handler, 0/*все*/, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительных линий 0x%X (%s)", err);
}

void VVKModuleDevice::config_r_is()
{
	int err = unvvk4_config_MeasureLine(handler, 0/*все*/, 0/*откл*/);
	if (err)
		format_message("Ошибка отключения измерительных линий 0x%X (%s)", err);

	err = unvvk4_config_MeasureLine(handler, 1, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительной линии Eo 0x%X (%s)", err);

	err = unvvk4_config_MeasureLine(handler, 3, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительной линии Ix 0x%X (%s)", err);

}


void VVKModuleDevice::config_u()
{
	int err = unvvk4_config_MeasureLine(handler, 0/*все*/, 0/*откл*/);
	if (err)
		format_message("Ошибка отключения измерительных линий 0x%X (%s)", err);

	err = unvvk4_config_MeasureLine(handler, 1, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительной линии Eo/Io 0x%X (%s)", err);

	err = unvvk4_config_MeasureLine(handler, 4, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительной линии -Io 0x%X (%s)", err);

}

void VVKModuleDevice::config_u_is() // доделать конфигурацию линии выхода и входа
{
	int err = unvvk4_config_MeasureLine(handler, 0/*все*/, 0/*откл*/);
	if (err)
		format_message("Ошибка отключения измерительных линий 0x%X (%s)", err);

	err = unvvk4_config_MeasureLine(handler, 3, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительной линии Eo/Io 0x%X (%s)", err);

	err = unvvk4_config_MeasureLine(handler, 2, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительной линии Eo/Io 0x%X (%s)", err);

}