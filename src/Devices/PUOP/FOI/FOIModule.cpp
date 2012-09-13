#include <QApplication>
#include "FOIModule.h"
#include "OMNIBUSModule.h"
#include <QTextCodec>

#pragma warning (push, 0) 
#include <unfoi.h>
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
	catch(FOI_Err& err)
	{
		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += QString(" %1").arg(codec->toUnicode(err.what()));
		return false;
	}

	err_msg +=": протестирован успешно";
	(**this)->tested = true;
	SSignalClass::Instance().toProtocol("Цепи выдачи импульсных сигналов на БКУПИ находятся в исходном состоянии");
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