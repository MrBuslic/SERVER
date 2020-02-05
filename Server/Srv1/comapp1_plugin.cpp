#include "comapp1_plugin.h"
#include <qdatetime.h>
#include <qfileinfo.h>
#include <qdatastream.h>
#include "comapp1_rpc.h"
#include "rpc_ports.h"

typedef RPC_comapp1_SLOT_Thread RMS_SLOT;
typedef RPC_comapp1_SIGNAL_Thread RMS_SIGNAL;

void Comapp1Plugin::connect(const QString& ip)
{
	_interface = new ServerInterface(std::shared_ptr<RMS_SLOT>(new RMS_SLOT),
		std::shared_ptr<RMS_SLOT>(new RMS_SLOT),
		std::shared_ptr<RMS_SIGNAL>(new RMS_SIGNAL));
	_interface->connect_to_srv(ip, 20001, 20002);
}