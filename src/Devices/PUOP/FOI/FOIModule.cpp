#include "FOIModule.h"

#ifndef MBK02_SERVER
#include "OMNIBUSModule.h"
#endif

#pragma warning (push, 0) 
#include <QApplication>
#include <unfoi.h>
#include <QTextCodec>
#pragma warning (pop) 

bool FOIModule::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	err_msg = device;

	try
	{	
		(**this)->selfTest();
	}
	catch(const FOI_Err& err)
	{
		static QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += QString(" %1").arg(codec->toUnicode(err.what()));
		return false;
	}

	err_msg +=": протестирован успешно";
	(**this)->tested = true;
	return true;
}

int FOIModule::CBK_interupt()
{
	// FIXME: hedger: HACKHACK: REMOVEME: временное логирование прерываний для Быкова, убрать!
	static unsigned int intCount = 0;
	SSignalClass::Instance().toLog(QString("ФОИ: выдача прерывания ЦБК (%1)").arg(intCount),
		ClientMessage::msgInterrupt);
	SSignalClass::Instance().toProtocol(QString("ФОИ: выдача прерывания ЦБК (%1)").arg(intCount++));

	return (**this)->run_interrupt(default_chan, default_line, default_voltage, default_duration);
}

void FOIModule::run_interrupt(short n)
{
	(**this)->run_interrupt(FOIModuleDevice::InterruptChans[n], default_line, default_voltage, default_duration);
}

bool FOIModuleDevice::check_interrupt(int n, int line, double u, double t)
{
	run_interrupt(InterruptChans[n], line, u, t);//выдача заданного прерывания
#ifndef MBK02_SERVER
	bool tmp_flag = SOMNIBUSModule::Instance().waitIRQ(n);
	SSignalClass::Instance().toProtocol(QString("Прерывание %1 линия %2 напряжение %3 время %4  %5")\
		.arg(n).arg(line).arg(u).arg(t).arg(tmp_flag ? "НОРМА" : "НЕ НОРМА"));
	return tmp_flag;
#else
	return true;
#endif
}

bool FOIModule::kont_zapros(int n)
{
	bool res = true;
	for(std::vector<float>::iterator u_itr = uImpulse.begin(); u_itr!=uImpulse.end(); u_itr++)//цикл по напряжениям
		for(int l = 1; l <= 3; ++l)//цикл по линиям (основная резервная обе)
			for(std::vector<float>::iterator t_itr = tImpulse.begin(); t_itr!=tImpulse.end(); t_itr++)//цикл по интервалам
				res &= (**this)->check_interrupt(n, l, *u_itr, *t_itr);
	return res;
}

eInterruptChan FOIModuleDevice::InterruptChans[] = 
	{cbkint0,  cbkint1,  cbkint2,  cbkint3,  
	 cbkint4,  cbkint5,  cbkint6,  cbkint7,
	 cbkint8,  cbkint9,  cbkint10, cbkint11, 
	 cbkint12, cbkint13, cbkint14, cbkint15};

FOIModule::FOIModule() : default_duration(4.5e-6f)
{
#ifndef MBK02_SERVER
	RenewDevices();
	uImpulse = boost::assign::list_of(3.5f)(4.0f)(5.0f);
	tImpulse = boost::assign::list_of(4.0e-6f)(6.0e-6f);
#endif
}

void FOIModule::RenewDevices()
{
	SearchDevices<FOIModuleDevice>("ФОИ", UNFOI_MODEL_CODE);
}