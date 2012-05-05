#include "../hwmodule.h"

#include "../OMNIBUSModule.h"

#pragma warning (push, 1) 
#include <QApplication>
#include <QSettings>
#pragma warning (pop)
bool OMNIBUSModule::send_command_res = false;
bool OMNIBUSModule::send_command_res_SD = false;
bool OMNIBUSModule::Apply_command_res = false;
bool OMNIBUSModule::selfTest_res = false;

bool OMNIBUSModule::send_directive(const QString& IMYA, int konf)
{
	(**this)->err->run();
	return send_command_res;
}
bool OMNIBUSModule::send_ks_sd_tpo(int KS, QVariantList& SD)
{
	(**this)->err->run();
	return send_command_res_SD;
}

bool OMNIBUSModule::Apply_command(const QString& IMYA, CHANNELS chan, int A, int P_A, const QList<QVariant>& SDN_)
{
	(**this)->err->run();
	return Apply_command_res;
}

bool OMNIBUSModule::selfTest(const QString& device)
{
	return selfTest_res;
}
void protocol_listener::receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
{
}