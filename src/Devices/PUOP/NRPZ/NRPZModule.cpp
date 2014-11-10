#include "NRPZModule.h"
#pragma warning (push, 0) 
#include <rsnrpz.h>
#pragma warning (pop) 
#include <QTextCodec>
bool NRPZModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[NRPZModuleDevice::max_buf_size];

	ViInt16 test_res;

	err_msg = device;

	if(rsnrpz_self_test((**this)->handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";

	return true;
}

NRPZModule::NRPZModule()
{
	RenewDevices();
}

void NRPZModule::RenewDevices()
{
	/*const int NRPZ_MODEL_CODE = 0x0016;
	SearchDevices<NRPZModuleDevice>("NRP-Z", NRPZ_MODEL_CODE);
	*/
	AddDevice<NRPZModuleDevice>("NRP-Z51", "*");
}

void NRPZModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	rsnrpz_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw NRPZ_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void NRPZModuleDevice::deinit()
{
	rsnrpz_close(handler);
}

void NRPZModuleDevice::init()
{
	int err = rsnrpz_init(get_rsrc_addr(), 1, 1, &handler);
	if(err)
		throw NRPZ_Err("модуль NRP-Z: Ошибка инициализации", err);


	unsigned short SmoothingState = 1;
    double ApertureTime = 5*10e-3; //10ms Aperture Time
    double maximumNoiseRatio = 0.1;// N/S = 0.01dB
    double upperTimeLimit = 10;//30; //max. measure time = 30s
	double signal_freq_aver = 2.5e9;
    
	//время интеграции
    err = rsnrpz_chan_setContAvAperture(handler,1/*канал*/, ApertureTime);
	if (err)
		format_message("Ошибка установки времени интегрирования 0x%X (%s)", err);
	
	//усреднение
    err = rsnrpz_chan_setContAvSmoothingEnabled(handler, 1/*канал*/, SmoothingState);
	if (err)
		format_message("Ошибка установки признака усреднения 0x%X (%s)", err);
	
	//чувствительность
    //err = rsnrpz_avg_configureAvgNSRatio (handler,1/*канал*/,maximumNoiseRatio,upperTimeLimit);
	/*
	if (err)
		format_message("Ошибка установки времени интегрирования 0x%X (%s)", err);
 	*/

	//поправочный коэффициент на частоту измеряемого сигнала
	err = rsnrpz_chan_setCorrectionFrequency (handler, 1/*канал*/, signal_freq_aver);
	if (err)
		format_message("Ошибка установки частоты измеряемого сигнала 0x%X (%s)", err);


}

NRPZModuleDevice::~NRPZModuleDevice()
{
	deinit();
}

NRPZModuleDevice::NRPZModuleDevice(ViRsrc _addr) : HWDevice(_addr)
{
	init();
}

double NRPZModuleDevice::get_power()
{
	double result = 0.0;
    int err = rsnrpz_meass_readMeasurement (handler, 1/*канал*/,2000/*таймаут*/, &result);
	if(err)
		format_message("модуль NRP-Z: Ошибка чтения данных 0x%X (%s)", err);
	return result;
}