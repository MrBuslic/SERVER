#include "IS4Module.h"

#pragma warning (push, 0) 
#include <unis4.h>
#include <QTextCodec>
#pragma warning (pop) 

IS4Module::IS4Module()
{
	RenewDevices();
}
void IS4Module::RenewDevices()
{
	SearchDevices<IS4ModuleDevice>("ИС4", UNIS4_MODEL_CODE);
}

bool IS4Module::selfTest(const QString& device)
{
	if(!switchDevice(device))
		return false;

	err_msg = device;

	return (**this)->selfTest(err_msg);
}

