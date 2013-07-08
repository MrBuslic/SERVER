#include "application.h"
#include <qfile.h>

MApplication::MApplication(QObject *parent): QObject(parent)
{
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	MCA_LIB = NULL;
	//MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	settings_fname= QCoreApplication::applicationDirPath() + "/cvk_settings.txt";
	npk_armed = false;	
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
	connect(&ibep_timer, SIGNAL(timeout()), this, SLOT(sendIbepState()));
}

void MApplication::sendIbepState(bool show_msg)
{
	if(!MCA_LIB)
		return;

	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPINFO  info;
	if(get_ibep_inf != NULL)
	{
		int res = get_ibep_inf(&info);
		if(!res)
		{
			if (npk_armed)
			{
				if ( info.P > max_power )
				{
					SetOverPowerError();
					npk_armed = false;
				}
			}
			ibep_p = info.P;
			ibep_u = info.U;
			ibep_i = info.I;
			ibep_rmin = info.Rmin;
			ibep_rplus = info.Rplus;
			makeSignals(info, show_msg);
		}
	}
}

void MApplication::makeSignals(const IBEPINFO& info, bool show_msg)
{
	/*
	emit changeIbepStatus("ИБЭП/I", QString("%1А").arg(info.I), show_msg);
	emit changeIbepStatus("ИБЭП/P",  QString("%1Вт").arg(info.P), show_msg);
	emit changeIbepStatus("ИБЭП/U",  QString("%1В").arg(info.U), show_msg);
	emit changeIbepStatus("ИБЭП/Rmin", QString("%1Ом").arg(info.Rmin), show_msg);
	emit changeIbepStatus("ИБЭП/Rplus",  QString("%1Ом").arg(info.Rplus), show_msg);
	*/
}

