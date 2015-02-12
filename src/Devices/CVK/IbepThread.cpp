#include "IbepThread.h"
#include <application.h>
#include "MCAPUOP.h"


void IbepStateThread::run()
{
	if(!MApplication::MCA_LIB)
		return;
	
	working = true;
	while(working)
	{
		sendIbepState();
		Sleep(1000);
	}	
}

void IbepStateThread::sendIbepState()
{
	if(!MApplication::MCA_LIB)
		return;

	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MApplication::MCA_LIB, "GetIBEPInfo");

	IBEPINFO  info;
	if(get_ibep_inf != NULL)
	{
		mutex.lock();
		int res = get_ibep_inf(&info);
		mutex.unlock();
		if(!res)
		{
			if (npk_mosch_armed)
			{
				if ( info.P > max_power )
				{
					emit overPowerError();
					npk_mosch_armed = false;
				}
			}
			if (npk_izol_armed)
			{
				if ( (info.Rmin < min_resistance) || (info.Rplus < min_resistance))
				{
					emit izolError();
					npk_izol_armed = false;
				}
			}
			emit changeIbepStatus(strByParams(info.U, info.I, info.P, info.Rmin, info.Rplus));
		}
	}
}