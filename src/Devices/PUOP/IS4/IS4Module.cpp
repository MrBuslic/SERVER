#include "IS4Module.h"

#pragma warning (push, 1) 
#include <unis4.h>
#pragma warning (pop) 

#include <QTextCodec>

IS4ModuleDevice::IS4ModuleDevice(ViRsrc _addr) : HWDevice(), addr(_addr)
{
	int err = unis4_init(_addr, 1, 1, &handler);
	if(err)
		throw IS4_Err("модуль ИС4: Ошибка инициализации", err);
	err = unis4_Aper(handler, IS4_TimeAper200ms);
	if(err)
		throw IS4_Err("модуль ИС4: Ошибка установки времени интегрирования", err);
}

IS4ModuleDevice::~IS4ModuleDevice()
{
	unis4_close(handler);
}

IS4Module::IS4Module()
{
	SearchDevices<IS4ModuleDevice>("ИС4", UNIS4_MODEL_CODE);
}

bool IS4Module::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[IS4ModuleDevice::max_buf_size];

	ViInt16 test_res;

	err_msg = device;

	if(unis4_self_test((**this)->handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";

	return true;
}

void IS4ModuleDevice::prepare_for_r()
{
	int err = unis4_SetTypeProcess(handler, IS4_MeasResCirc);
	if(err)
		format_message("модуль ИС4: Ошибка установки режима измерения сопротивления 0x%X (%s)", err);
	err = unis4_RangeMeas(handler, 3/*1кОм*/);
	if(err)
		format_message("модуль ИС4: Ошибка установки пvредела измерения сопротивления 0x%X (%s)", err);
	err = unis4_Aper(handler, 3/*200 мс*/);
	if(err)
		format_message("модуль ИС4: Ошибка установки периода интегрирования 0x%X (%s)", err);
	err = unis4_CurrT_FCurrDC(handler, 1, 0.01);
	if(err)
		format_message("модуль ИС4: Ошибка установки силы проверочного тока 0x%X (%s)", err);

}

double IS4ModuleDevice::get_value()
{
	int err = unis4_StartConfig(handler);
	if(err)
		format_message("модуль ИС4: Ошибка задания конфигурации 0x%X (%s)", err);

	ViUInt16 a1;
	err = unis4_StatusProcess(handler, &a1);
	if(err)
		format_message("модуль ИС4: Ошибка получения статуса устройства 1 0x%X (%s)", err);

	SSignalClass::Instance().toLog(QString::number(a1, 16));

	err = unis4_IncludeCurr(handler);
	if(err)
		format_message("модуль ИС4: Ошибка включения тока 0x%X (%s)", err);

	err = unis4_StartACP(handler);
	if(err)
		format_message("модуль ИС4: Ошибка однократного измерения 0x%X (%s)", err);
	err = unis4_StatusProcess(handler, &a1);
	if(err)
		format_message("модуль ИС4: Ошибка получения статуса устройства 2 0x%X (%s)", err);

	SSignalClass::Instance().toLog(QString::number(a1, 16));

	Sleep(500);
	err = unis4_StatusProcess(handler, &a1);
	if(err)
		format_message("модуль ИС4: Ошибка получения статуса устройства 3 0x%X (%s)", err);

	SSignalClass::Instance().toLog(QString::number(a1, 16));

	ViReal64 tmp_double;
	ViInt32 meas_num;
	err = unis4_ResultMeas(handler, &tmp_double, &meas_num);
	if(err)
		format_message("модуль ИС4: Ошибка получения результатов измерения 0x%X (%s)", err);
	return tmp_double;
}

void IS4ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unis4_error_message (handler, err_code, tmp);
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw IS4_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}