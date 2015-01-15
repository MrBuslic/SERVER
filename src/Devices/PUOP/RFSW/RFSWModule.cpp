#include "RFSWModule.h"

#pragma warning (push, 0)
#include <QApplication>
#include <QTextCodec>

#include <unrfsw.h>
#pragma warning (pop)

RFSWModuleDevice::RFSWModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

RFSWModuleDevice::~RFSWModuleDevice()
{
	deinit();
}

void RFSWModuleDevice::init()
{
	int err = unrfsw_init(get_rsrc_addr(), 1, 1, &handler);
	if(err)
		throw RFSW_Err("модуль коммутатора RF SWITCH: Ошибка инициализации", err);
}

void RFSWModuleDevice::deinit()
{
	unrfsw_close(handler);
}

void RFSWModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unrfsw_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw RFSW_Err((boost::format(msg) % err_code % \
		codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

RFSWModule::RFSWModule()
{
	RenewDevices();
}

void RFSWModule::RenewDevices()
{
	SearchDevices<RFSWModuleDevice>("RFSW", UNRFSW_MODEL_CODE);
}

void RFSWModule::switchPort(int chan, int output)
{
	if((chan < 0) || (chan > 6))
		(**this)->format_message("Коммутатор RF SWITCH: "
		"Ошибка конфигурации соединения - неверно задан номер входа. %i (%s)", 0);
	if((output < 1) || (output >4 ))
		(**this)->format_message("Коммутатор RF SWITCH: "
		"Ошибка конфигурации соединения - неверно задан номер выхода. %i (%s)", 0);
	int stat = unrfsw_switch((**this)->handler, chan, output);
	if(stat)
		(**this)->format_message("Коммутатор RF SWITCH: "
		"Ошибка соединения %i (%s)", stat);
}

bool RFSWModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return false;
	try
	{
		char tmp_str[RFSWModuleDevice::max_buf_size];

		ViInt16 test_res;

		err_msg = device;
		if(unrfsw_self_test((**this)->handler, &test_res, tmp_str))
		{
			QTextCodec* codec = QTextCodec::codecForName("CP1251");
			err_msg += codec->toUnicode(tmp_str);
			return false;
		}

		unrfsw_reset((**this)->handler);

		err_msg += ": протестирован успешно";
		(**this)->tested = true;
		return true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}
