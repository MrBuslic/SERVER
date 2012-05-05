#include "MSModule.h"
#include "MBASEModule.h"

#pragma warning (push, 1) 
#include <unms.h>

#include <boost/format.hpp>
#include <boost/shared_ptr.hpp>
#pragma warning (pop) 


MSModule::MSModule()
{
	SMBASEModule::Instance().SearchMezonines<MSModule, MSModuleDevice>(*this);
	//add_dep("РБШ");
}

bool MSModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MSModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unms_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МС %1 (%s)", self_status);
		
		err_msg = device+": протестирован успешно";

		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}


void MSModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;
	int stat = unms_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МС: Ошибка соединения с носителем %i (%s)", stat);
}

void MSModuleDevice::format_message(const char* msg, int err_code)
{
	char fmt_buffer[max_buf_size];
	unms_error_message (handler, err_code, fmt_buffer);
	throw MS_Err((boost::format(msg) % err_code % fmt_buffer).str().c_str(), err_code);
}

void MSModuleDevice::init()
{
	int stat = unms_init(addr, 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МС %i (%s)", stat);
}

void MSModuleDevice::deinit()
{
	unms_close(handler);
}

void MSModuleDevice::set_slot(int _slot)
{
	slot = _slot;
}


int MSModuleDevice::queryTime()
{
	ViUInt32 time1;
	ViUInt32 time2;
	int stat = unms_time_q(handler, 0, &time1, &time2);
	if(stat)
		format_message("Ошибка инициализации МС %i (%s)", stat);

	SErrorLog::Instance().writeln(QString("%1 %2").arg(time1).arg(time2));
	return 0;
}

int MSModule::getModelCode()
{
	return UNMS_MODEL_CODE;
}


