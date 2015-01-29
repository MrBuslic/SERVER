#include "MVI102Module.h"

#pragma warning (push, 0) 
// disabled warnings
#include <unmvi102.h>
#include <QTextCodec>
#pragma warning (pop)


#include <boost/format.hpp>
#include <bitset>

MVI102Module::MVI102Module()
{
	RenewDevices();
}

void MVI102ModuleDevice::init()
{
	int stat = unmvi102_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МВИ102 %i (%s)", stat);
}

void MVI102ModuleDevice::deinit()
{
	unmvi102_close(handler);
}

void MVI102Module::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MVI102Module, MVI102ModuleDevice>(*this);
}

int MVI102Module::getModelCode()
{
	return UNMVI102_MODEL_CODE;
}

bool MVI102Module::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MVI102ModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmvi102_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МВИ102 %i (%s)", self_status);
		
		err_msg = device+": протестирован успешно";
		(**this)->tested = true;
		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}


void MVI102ModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;
	int stat = unmvi102_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка соединения с носителем %i (%s)", stat);
}

void MVI102ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmvi102_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw MVI102_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

