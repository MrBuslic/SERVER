#include "application.h"
#include <qfile.h>

MApplication::MApplication(QObject *parent): QObject(parent)
{
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	settings_fname= QCoreApplication::applicationDirPath() + "/cvk_settings.txt";
	

	if(!QFile::exists(settings_fname))
	{
		QFile file(settings_fname);
		if(file.open(QIODevice::WriteOnly | QIODevice::Text))
		{
			file.write("192.168.1.20\n10003");
			file.close();
		}
		else
			toProtocol("Ошибка на сервере №3: не удалось создать файл настроек " + settings_fname);
	}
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

			emit changeStatus("ИБЭП/U", QString::number(info.U, 'g', 2), "");
			emit changeStatus("ИБЭП/I", QString::number(info.I, 'g', 2), "");
			emit changeStatus("ИБЭП/P", QString::number(info.P, 'g', 2), "");

			cur_power = info.P;
			if ( cur_power > max_power )
				emit overPower();

		}


		Sleep(2000);
	}
}


