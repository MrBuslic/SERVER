#include "VVKModule.h"
#include <QTextCodec>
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
void VVKModuleDevice::switch_chan_off(char* chan_list)
{
	int err = unvvk4_commut_ListOutput(handler, 0, "", chan_list);
	if (err)
		format_message("Ошибка отключения каналов ВВК 0x%X (%s)", err);
}
void VVKModuleDevice::switch_chan_off(int n_chan)
{
	int err = unvvk4_commut_Output(handler, 0, n_chan, 0);
	if (err)
		format_message("Ошибка отключения каналов ВВК 0x%X (%s)", err);
}

void VVKModuleDevice::switch_all_chan_off()
{
	int err = unvvk4_Off_commut(handler);
	if (err)
		format_message("Ошибка отключения каналов ВВК 0x%X (%s)", err);
}
void VVKModuleDevice::config_r()
{
	int err = unvvk4_config_MeasureLine(handler, 0/*все*/, 1/*подкл*/);
	if (err)
		format_message("Ошибка подключения измерительных линий 0x%X (%s)", err);
}