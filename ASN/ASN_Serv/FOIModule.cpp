#pragma warning (push, 0)
#include <QApplication>
#include "OMNIBUSModule.h"
#include <QTextCodec>
#include <unfoi.h>
#pragma warning (pop)

#include "MASNServ.h"
#include "FOIModule.h"

bool FOIModule::selfTest(const QString& device)
{
	return true;
}

int FOIModule::CBK_interupt()
{
	return Loki::SingletonHolder<MASNServ>::Instance().interupt();
}

bool FOIModuleDevice::check_interrupt(int n, int line, double u, double t)
{
	return true;
}

bool FOIModule::kont_zapros(int n)
{
	bool res = true;
	return res;
}

eInterruptChan FOIModuleDevice::InterruptChans[] = {cbkint0, cbkint1, cbkint2,  cbkint3,  cbkint4,  cbkint5,  cbkint6,  cbkint7,
										  cbkint8, cbkint9, cbkint10, cbkint11, cbkint12, cbkint13, cbkint14, cbkint15};

FOIModule::FOIModule() : default_duration(4.5f)
{
}
void FOIModule::RenewDevices()
{
}