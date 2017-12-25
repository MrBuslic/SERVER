#include "PSThread.h"
#include "PSModule.h"


void PSThread::run()
{
	while (1)
	{
		PSModule& ps_handler = SPSModule::Instance();

		ps_handler.switchDevice("»œ Agilent N6705 ¡ Œ»");
		if (!ps_handler.PS_IS_ON())
		{
			BKOI_U = 0;
			BKOI_I = 0;
		}
		else
		{
			BKOI_U = ps_handler.PS_GET_VOLT();
			BKOI_I = ps_handler.PS_GET_CURR();
		}

		ps_handler.switchDevice("»œ Agilent N6705 —≈–¬»—");
		if (!ps_handler.PS_IS_ON())
		{
			SERVICE_U = 0;
			SERVICE_I = 0;
		}
		else
		{
			SERVICE_U = ps_handler.PS_GET_VOLT();
			SERVICE_I = ps_handler.PS_GET_CURR();
		}
	}
}
