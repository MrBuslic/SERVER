#include "FOIModuleDevice.h"

#pragma warning (push, 0) 
// disabled warnings
#include <boost/format.hpp>
#include <unfoi.h>
#include <QTextCodec>
#pragma warning (pop) 

FOIModuleDevice::FOIModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

FOIModuleDevice::~FOIModuleDevice()
{
	deinit();
}

///Инициализация устройства
void FOIModuleDevice::init()
{
	int err = unfoi_init(get_rsrc_addr(), 1, 1, &handler);
	if(err)
		throw FOI_Err("модуль ФОИ: Ошибка инициализации", err);

}
///Деинициализация устройства
void FOIModuleDevice::deinit()
{
	unfoi_close(handler);
}

int FOIModuleDevice::run_interrupt(short n, short line, double u, double t)
{
	int err = unfoi_off(handler);
		if(err)
			throw VISA_Err("Ошибка сброса состояния ФОИ 0x%X", err);

	err = unfoi_chan_setup(handler, n, line, u, t); //N канала, основа+резерв, V, dt
	if(err)
		format_message("Ошибка формирования прерывания ФОИ 0x%X (%s)", err);

	err = unfoi_run(handler);
	if(err)
		format_message("Ошибка выдачи прерывания ФОИ 0x%X (%s)", err);
	return 0;
}

void FOIModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unfoi_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw FOI_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}
void FOIModuleDevice::selfTest()
{
	char tmp_str[FOIModuleDevice::max_buf_size];
	ViInt16 test_res;

	if(unfoi_self_test(handler, &test_res, tmp_str))
		throw FOI_Err(tmp_str, test_res);
}