#include "SCHWARZModule.h"
#pragma warning (push, 0) 
#include <rssmf.h>
#include <rssmf_utility.h>
#pragma warning (pop) 
#include <QTextCodec>
bool SCHWARZModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[SCHWARZModuleDevice::max_buf_size];

	ViInt16 test_res;

	err_msg = device;

	if(rssmf_self_test((**this)->handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";

	return true;
}

SCHWARZModule::SCHWARZModule()
{
	RenewDevices();
}

void SCHWARZModule::RenewDevices()
{
	/*const int NRPZ_MODEL_CODE = 0x0016;
	SearchDevices<NRPZModuleDevice>("NRP-Z", NRPZ_MODEL_CODE);
	*/
	AddDevice<SCHWARZModuleDevice>("Rohde Schwarz", "*");
}

void SCHWARZModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	rssmf_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw SCHWARZ_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void SCHWARZModuleDevice::deinit()
{
	rssmf_close(handler);
}

void SCHWARZModuleDevice::init()
{
	int err = rssmf_init("TCPIP::10.44.4.22::INSTR", 1, 1, &handler);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка инициализации 0x%X (%s)", err);

	///todo INIT

}

SCHWARZModuleDevice::~SCHWARZModuleDevice()
{
	deinit();
}

SCHWARZModuleDevice::SCHWARZModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

void SCHWARZModuleDevice::set_power(double _power)
{
	power = _power;
	int err = rssmf_SetRFAttenuation(handler, _power);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка установки мощности 0x%X (%s)", err);

}

void SCHWARZModuleDevice::set_chan_on()
{
	int err = rssmf_SetOutputState(handler, true);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка подключения выхода 0x%X (%s)", err);

}

void SCHWARZModuleDevice::set_freq(double _freq)
{
	int err = rssmf_SetRFFrequency(handler, _freq);
	if(err)
		format_message("модуль Rohde Schwarz: Ошибка установки частоты 0x%X (%s)", err);
}