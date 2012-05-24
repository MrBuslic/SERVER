#include <QApplication>
#include "FOIModule.h"
#include "OMNIBUSModule.h"
#include <QTextCodec>

#pragma warning (push, 1) 
#include <unfoi.h>
#pragma warning (pop) 

FOIModuleDevice::FOIModuleDevice(ViRsrc _addr) : HWDevice(), addr(_addr)
{
	int err = unfoi_init(_addr, 1, 1, &handler);
	if(err)
		throw FOI_Err("модуль ФОИ: Ошибка инициализации", err);
}

FOIModuleDevice::~FOIModuleDevice()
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

	return true;
}

void FOIModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unfoi_error_message (handler, err_code, tmp);
	throw FOI_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
}

bool FOIModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	char tmp_str[FOIModuleDevice::max_buf_size];

	ViInt16 test_res;

	err_msg = device;

	if(unfoi_self_test((**this)->handler, &test_res, tmp_str))
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg +=": протестирован успешно";

	return true;
}

int FOIModule::CBK_interupt()
{
	return (**this)->run_interrupt(default_chan, default_line, default_voltage, default_duration);
}

bool FOIModuleDevice::check_interrupt(int n, int line, double u, double t)
{
	OMNIBUSModuleDevice* tmp_handler = (*SOMNIBUSModule::Instance());

	run_interrupt(InterruptChans[n], line, u, t);//выдача заданного прерывания
	
	return tmp_handler->waitIRQ(n);
}

bool FOIModule::kont_zapros(int n)
{
	bool res = true;
	for(std::vector<float>::iterator u_itr = uImpulse.begin(); u_itr!=uImpulse.end(); u_itr++)//цикл по напряжениям
		for(int l =1; l<=3; l++)//цикл по линиям (основная резервная обе)
			for(std::vector<float>::iterator t_itr = tImpulse.begin(); t_itr!=tImpulse.end(); t_itr++)//цикл по интервалам
				res &= (**this)->check_interrupt(n, l, *u_itr, *t_itr);
	return res;
}

eInterruptChan FOIModuleDevice::InterruptChans[] = {cbkint0, cbkint1, cbkint2,  cbkint3,  cbkint4,  cbkint5,  cbkint6,  cbkint7,
										  cbkint8, cbkint9, cbkint10, cbkint11, cbkint12, cbkint13, cbkint14, cbkint15};

FOIModule::FOIModule() : default_duration(4.5f)
{
	SearchDevices<FOIModuleDevice>("ФОИ", UNFOI_MODEL_CODE);
	uImpulse.push_back(3.5);
	uImpulse.push_back(4);
	uImpulse.push_back(5);

	tImpulse.push_back(4);
	tImpulse.push_back(6);
}