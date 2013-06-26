#include "application.h"

MApplication::MApplication(QObject *parent): QObject(parent)
{
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	
}

void NPK_IBEP_Thread::run()
{
	execute = true;
	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPINFO  info;
	while (execute)
	{
		double cur_power = 0;
		if(get_ibep_inf != NULL)
		{
			get_ibep_inf(&info);

			emit changeStatus("ÈÁÝÏ\U", QString::number(info.U, 'g', 2), "");
			emit changeStatus("ÈÁÝÏ\I", QString::number(info.I, 'g', 2), "");
			emit changeStatus("ÈÁÝÏ\P", QString::number(info.P, 'g', 2), "");

			cur_power = info.P;
			if ( cur_power > max_power )
				emit overPower();

		}


		Sleep(2000);
	}
}


