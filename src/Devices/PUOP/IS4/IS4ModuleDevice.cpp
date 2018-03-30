#include "IS4Module.h"

#pragma warning (push, 0) 
#include <unis4.h>
#include <QTextCodec>
#pragma warning (pop) 

IS4ModuleDevice::IS4ModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

IS4ModuleDevice::~IS4ModuleDevice()
{
	deinit();
}

void IS4ModuleDevice::init()
{
	int err = unis4_init(get_rsrc_addr(), 1, 1, &handler);
	if(err)
		throw IS4_Err("модуль ИС4: Ошибка инициализации", err);
	err = unis4_Aper(handler, IS4_TimeAper200ms);
	if(err)
		throw IS4_Err("модуль ИС4: Ошибка установки времени интегрирования", err);
}

void IS4ModuleDevice::deinit()
{
	unis4_close(handler);
}


bool IS4ModuleDevice::wait_ready(int _periods)
{
	ViUInt16 a1;
	int err;
	bool ready = false;
	for (int i =0; i < _periods; i++)
	{
		err = unis4_StatusProcess(handler, &a1);
		if(err)
			format_message("модуль ИС4: Ошибка получения статуса устройства 0x%X (%s)", err);
		if ((a1 & IS4InstrBusy) == 0)
		{
			ready = true;
			break;
		}
		Sleep(100);
	}
	//SSignalClass::Instance().toLog(QString("0x")+QString::number(a1, 16));
	return ready;
}

void IS4ModuleDevice::stop_process()
{
	int err = unis4_StopProcess(handler);
	if(err)
		format_message("модуль ИС4: Ошибка остановки для сброса 0x%X (%s)", err);
	err = unis4_reset(handler);
	if(err)
		format_message("модуль ИС4: Ошибка сброса 0x%X (%s)", err);
}

void IS4ModuleDevice::prepare_for_r_is()
{
	int err = unis4_SetTypeProcess(handler, IS4_MeasResInsul);
	if(err)
		format_message("модуль ИС4: Ошибка установки режима измерения сопротивления изоляции 0x%X (%s)", err);
	err = unis4_RangeMeas(handler, 2/*10МОм*/);
	if(err)
		format_message("модуль ИС4: Ошибка установки предела измерения сопротивления изоляции 0x%X (%s)", err);
	err = unis4_Aper(handler, 3/*200 мс*/);
	if(err)
		format_message("модуль ИС4: Ошибка установки периода интегрирования 0x%X (%s)", err);

	err = unis4_AutoClbrNull(handler, 0);
	if(err)
		format_message("модуль ИС4: Ошибка отключения автоподстройки 0x%X (%s)", err);

	err = unis4_VoltT_FVoltDC(handler, 2, 10, 1.0, 1.0);
	if(err)
		format_message("модуль ИС4: Ошибка установки напряжения проверочного напряжения 0x%X (%s)", err);

	err = unis4_StartCalibr(handler);
	if(err)
		format_message("модуль ИС4: Ошибка запуска автоподстройки нуля 0x%X (%s)", err);
	if(!wait_ready(50))
		throw std::exception("занят после автоподстройки");

	err = unis4_IncludeVolt(handler);
	if(err)
		format_message("модуль ИС4: Ошибка включения напряжения 0x%X (%s)", err);

	if(!wait_ready(30))
		throw std::exception("занят после включения напряжения");
}

void IS4ModuleDevice::prepare_for_r(int predel, int integr)
{
	int err = unis4_SetTypeProcess(handler, IS4_MeasRes2W);
	if(err)
		format_message("модуль ИС4: Ошибка установки режима измерения сопротивления 0x%X (%s)", err);
	err = unis4_RangeMeas(handler, predel);
	if(err)
		format_message("модуль ИС4: Ошибка установки предела измерения сопротивления 0x%X (%s)", err);
	err = unis4_Aper(handler, integr);
	if(err)
		format_message("модуль ИС4: Ошибка установки периода интегрирования 0x%X (%s)", err);

	err = unis4_AutoClbrNull(handler, 0);
	if(err)
		format_message("модуль ИС4: Ошибка отключения автоподстройки 0x%X (%s)", err);

	err = unis4_StartConfig(handler);
	if(err)
		format_message("модуль ИС4: Ошибка задания конфигурации 0x%X (%s)", err);

	if(!wait_ready())
		throw std::exception("занят после конфигурации");

	err = unis4_StartCalibr(handler);
	if (err)
		format_message("модуль ИС4: Ошибка запуска автоподстройки нуля 0x%X (%s)", err);
	if (!wait_ready(50))
		throw std::exception("занят после автоподстройки");
}


void IS4ModuleDevice::prepare_for_u(int predel)
{
	int err = unis4_SetTypeProcess(handler, IS4_MeasVoltDC);
	if(err)
		format_message("модуль ИС4: Ошибка установки режима измерения напряжения 0x%X (%s)", err);
	err = unis4_RangeMeas(handler, predel/*10 по дефолту В*/);
	if(err)
		format_message("модуль ИС4: Ошибка установки предела измерения напряжения 0x%X (%s)", err);
	err = unis4_Aper(handler, 3/*200 мс*/);
	if(err)
		format_message("модуль ИС4: Ошибка установки периода интегрирования 0x%X (%s)", err);

	err = unis4_AutoClbrNull(handler, 0);
	if(err)
		format_message("модуль ИС4: Ошибка отключения автоподстройки 0x%X (%s)", err);

	err = unis4_StartCalibr(handler);
	if(err)
		format_message("модуль ИС4: Ошибка запуска автоподстройки нуля 0x%X (%s)", err);
	if(!wait_ready(50))
		throw std::exception("занят после автоподстройки");
	
	err = unis4_StartConfig(handler);
	if(err)
		format_message("модуль ИС4: Ошибка задания конфигурации 0x%X (%s)", err);

	if(!wait_ready())
		throw std::exception("занят после конфигурации");
}

double IS4ModuleDevice::get_value()
{
	int err = unis4_StartACP(handler);
	if(err)
		format_message("модуль ИС4: Ошибка запуска однократного измерения 0x%X (%s)", err);

	if(!wait_ready(20))
		throw std::exception("занят после запуска измерения");

	ViReal64 tmp_double;
	ViInt32 meas_num;
	err = unis4_ResultMeas(handler, &tmp_double, &meas_num);
	if(err)
		format_message("модуль ИС4: Ошибка получения результатов измерения 0x%X (%s)", err);
	return tmp_double;
}

void IS4ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unis4_error_message (handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw IS4_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}


bool IS4ModuleDevice::selfTest(QString& err_msg)
{
	char tmp_str[IS4ModuleDevice::max_buf_size];

	ViInt16 test_res;

	if(unis4_self_test(handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";
	tested = true;
	return true;
}