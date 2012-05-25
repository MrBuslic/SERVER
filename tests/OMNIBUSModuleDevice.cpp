#include <QString>
#include "OMNIBUSModuleDevice.h"
#include "application.h"

QList<class QVariant> OMNIBUSModuleDevice::test_val = QList<class QVariant>();
int OMNIBUSModuleDevice::last_cwd_res = 0;
bool OMNIBUSModuleDevice::hasTPOConnected_res = false;
int OMNIBUSModuleDevice::test_exchange_os = 0;

OMNIBUSModuleDevice::error* OMNIBUSModuleDevice::err = new OMNIBUSModuleDevice::noError();

void OMNIBUSModuleDevice::setVoltage(int)
{

}
OMNIBUSModuleDevice::OMNIBUSModuleDevice(char* _corenum) : HWDevice(), OMNIBUS_INTERFACE(CARD_1, static_cast<CORE_NUM>(QString(_corenum).toInt())), reserve_chan(false)
{
	selected_chan = CHANNEL_1;
}

const QVariantList& OMNIBUSModuleDevice::Data_Received() const
{
	return test_val;
}
CHANNELS OMNIBUSModuleDevice::getSourceChannel()
{
	return source_chan;
}
CHANNELS OMNIBUSModuleDevice::getSelectedChannel()
{
	return selected_chan;
}
bool OMNIBUSModuleDevice::WriteToAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	return true;
}
bool OMNIBUSModuleDevice::ReadFromAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN_)
{
	return true;
}
bool OMNIBUSModuleDevice::F4Command(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN_)
{
	return true;
}

bool OMNIBUSModuleDevice::SendDir(CHANNELS chan, const QList<QVariant>& SKN_, const QList<QVariant>& SDN_, int _timeout)
{
	return true;
}

bool OMNIBUSModuleDevice::SendKsSd(CHANNELS chan, int KS, const QList<QVariant>& SDN_)
{
	return true;
}

bool OMNIBUSModuleDevice::SendKsSdTPO(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN)
{
	return true;
}

bool OMNIBUSModuleDevice::WriteToAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr, const QList<QVariant>& SDN)
{
	return true;
}

bool OMNIBUSModuleDevice::ReadFromAbonentAsAbonent(CHANNELS chan, int adr, int sub_adr,const  QList<QVariant>& SDN)
{
	return true;
}
bool OMNIBUSModuleDevice::F4CommandAsAbonent(CHANNELS chan, int adr, int cmd, const QList<QVariant>& SDN)
{
	return true;
}

bool OMNIBUSModuleDevice::sendTPODirective(CHANNELS chan, int code, int timeout, const QList<QVariant>& SDN_)
{
	return true;
}

bool OMNIBUSModuleDevice::readOK(CHANNELS chan, int code, int timeout, const QList<QVariant>& SDN_)
{
	return true;
}

bool OMNIBUSModuleDevice::BTPOTest(CHANNELS chan, int type, int n_test, const QList<QVariant>& SDN)
{
	return true;
}

bool OMNIBUSModuleDevice::f4_flag(const QString& cmd, F4_COMMAND& f4_code)
{
	return true;
}

bool OMNIBUSModuleDevice::wait_for_messages(int sub_adr, int wait_time, bool only_errors, int _code)
{
	return true;
}

bool OMNIBUSModuleDevice::waitSPO(CHANNELS chan)
{
	return true;
}
bool OMNIBUSModuleDevice::hasTPOConnected(CHANNELS chan) const
{
	return false;
}
bool OMNIBUSModuleDevice::waitIRQ(int n, int timeout)
{
	return true;
}
int OMNIBUSModuleDevice::FormCommand(unsigned char cmd, unsigned short adr, unsigned short sub_adr, unsigned short param, unsigned short res[])
{
	return 0;
}
int OMNIBUSModuleDevice::get_os()
{
	return test_exchange_os;
}
bool OMNIBUSModuleDevice::get_exchange_flag()
{
	return exchange_flag;
}
int OMNIBUSModuleDevice::get_cwd()
{
	return last_cwd_res;
}
void OMNIBUSModuleDevice::setTargetChannel(CHANNELS _chan)
{
}
void OMNIBUSModuleDevice::setSelectedChannel(CHANNELS _chan)
{
}
void OMNIBUSModuleDevice::clear_default_listeners()
{
}
void OMNIBUSModuleDevice::set_os(int _os)
{
}
void OMNIBUSModuleDevice::set_exchange_flag(bool _flag)
{
}
void OMNIBUSModuleDevice::setLineC(bool _line)
{
}
void OMNIBUSModuleDevice::ForceController(CHANNELS chan)
{
}
void OMNIBUSModuleDevice::ForceAbonent(CHANNELS chan)
{
}
void OMNIBUSModuleDevice::setDeviationC(bool _dev)
{
};
OMNI_Abonent* OMNIBUSModuleDevice::getDefaultAbonent(CHANNELS chan) const
{
	return getAbonent(chan, MKPA_ADDRESS);
}