#include "application.h"
#include <qfile.h>
#include <QDateTime>

HMODULE MApplication::MCA_LIB = NULL;

MApplication::MApplication(QObject *parent)
	: QObject(parent), EndSyncEvent(CreateEventA(0, false, false, "")), EndKpiEvent(CreateEventA(0, false, false, ""))
{
	MCA_LIB = NULL;
	//MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	settings_fname= QCoreApplication::applicationDirPath() + "/cvk_settings.txt";
	npk_mosch_armed = false;	
	npk_izol_armed = false;	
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

	std::system((QCoreApplication::applicationDirPath()+"/frame_receiver.exe -e").toLocal8Bit().data());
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
			if (npk_mosch_armed)
			{
				if ( info.P > max_power )
				{
					SetOverPowerError();
					npk_mosch_armed = false;
				}
			}
			if (npk_izol_armed)
			{
				if ( (info.Rmin < min_resistance) || (info.Rplus < min_resistance))
				{
					SetIzolError();
					npk_izol_armed = false;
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
	emit changeIbepStatus(info.U, info.I, info.P, info.Rmin, info.Rplus);
}

void MApplication::connectFunctions()
{
	if(!MCA_LIB)
		return;

	typedef DWORD (_stdcall*assignHandler) (OPER, PtrToFunc, void*);
	assignHandler assign_handler = (assignHandler)GetProcAddress(MCA_LIB, "AssignHandler");
	
	assign_handler(OP_KPRD_SENDKPI, (PtrToFunc)MApplication::SendKPI, this);
	assign_handler(OP_ENDSYNC, (PtrToFunc)MApplication::EndSync, this);
	assign_handler(OP_ENDSENDKPI, (PtrToFunc)MApplication::EndKpi, this);
	
}

DWORD MApplication::SendKPI(PMSG_PUOP kpi, void* par)
{
	DWORD* kp = kpi->kpi.dwKPI;
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "emitRemoteCall", Qt::DirectConnection, 
								Q_ARG(QString, "ВЫДАТЬ_КПИ"), Q_ARG(QVariantList, 
								QVariantList()	<< swapInt(int(kp[0])) 
												<< swapInt(int(kp[1])) 
												<< swapInt(int(kp[2])) 
												<< swapInt(int(kp[3]))));

	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,						QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " запрос КПИ")); 

	return 0;
}
void MApplication::kpiRes(int res)
{
	typedef DWORD (_stdcall*finSendKPI)(BYTE);
	finSendKPI fin_send_kpi = (finSendKPI)GetProcAddress(MCA_LIB, "FinSendKPI");
	fin_send_kpi(res);
	toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " Донесение - " + QString::number(res));
}

int MApplication::swapInt(int a)
{
	//std::swap(((short*)&a)[0],((short*)&a)[1]);
	return a;
}

DWORD MApplication::EndSync(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	SetEvent(m_app->EndSyncEvent);
	m_app->setRes(kpi->result);

	return 0;
}
DWORD MApplication::EndKpi(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	SetEvent(m_app->EndKpiEvent);
	m_app->setRes(kpi->result);

	return 0;
}

