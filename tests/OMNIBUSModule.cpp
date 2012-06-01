#include "hwmodule.h"

#include "OMNIBUSModule.h"

#pragma warning (push, 1) 
#include <QApplication>
#include <QSettings>
#pragma warning (pop)
bool OMNIBUSModule::send_command_res = false;
bool OMNIBUSModule::send_command_res_SD = false;
bool OMNIBUSModule::Apply_command_res = false;
bool OMNIBUSModule::selfTest_res = false;

void OMNIBUSModule::send_directive(const QString& IMYA, int konf)
{
	(**this)->err->run();
}

void OMNIBUSModule::Apply_command(const QString& IMYA, int A, int P_A, const QList<QVariant>& SDN_)
{
	(**this)->err->run();
}
void OMNIBUSModule::SendDir(const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{
}

bool OMNIBUSModule::selfTest(const QString& device)
{
	return selfTest_res;
}
void protocol_listener::receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
{
}

bool OMNIBUSModule::Init(const QString& param)
{
	return true;
}
void OMNIBUSModule::ExecuteFromList(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool tpo)
{
}
template<typename F>
void OMNIBUSModule::ExecuteCmd(F f, int A, bool)//+
{
}
void OMNIBUSModule::SendKsSdTPO(int cmd, const QList<QVariant>& SDN)
{
}
void OMNIBUSModule::BTPOTest(int type, int n_test)
{
}
