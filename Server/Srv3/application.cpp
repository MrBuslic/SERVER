#include "application.h"
#include <qfile.h>
#include <QDateTime>

HMODULE MApplication::MCA_LIB = NULL;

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
	/*if(!MCA_LIB)
		return;
		*/
	/*toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Начало ИБЭП - ");
	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPINFO  info;
	int res = get_ibep_inf(&info);
	toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Конец ИБЭП - ");*/
	if(!MApplication::MCA_LIB)
		return;
	//toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Начало ИБЭП - ");
	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MApplication::MCA_LIB, "GetIBEPInfo");
	//toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Конец ИБЭП - ");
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
			last_ibep_info = info;
			emit changeIbepStatus(info.U, info.I, info.P, info.Rmin, info.Rplus);
		}
	}
}

MApplication::MApplication(QObject *parent)
	: QObject(parent), EndSyncEvent(CreateEventA(0, false, false, "")), EndKpiEvent(CreateEventA(0, false, false, "")), 
	ReceiveFrameDataEvent(CreateEventA(0, false, false, "")), errorMCALIBStr("Ошибка библиотека не проинициализирована (выполните оператор ПОДКЛ_К_ЦВК)"),
	cur_mode(VTF)
{
	MCA_LIB = NULL;
	//MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	settings_fname= QCoreApplication::applicationDirPath() + "/cvk_settings.txt";
	/*npk_mosch_armed = false;	
	npk_izol_armed = false;	*/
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
	connect(&ibep_thread, SIGNAL(changeIbepStatus(double, double, double, int, int)), this, SLOT(sendIbepState(double, double, double, int, int)));
	connect(&ibep_thread, SIGNAL(izolError()), this, SLOT(SetIzolError()));
	connect(&ibep_thread, SIGNAL(overPowerError()), this, SLOT(SetOverPowerError()));
	connect(&ibep_thread, SIGNAL(toProtocol(QString)), this, SIGNAL(toProtocols(QString)));
	//connect(&ibep_timer, SIGNAL(timeout()), this, SLOT(sendIbepState()));
}

void MApplication::sendIbepState(double U, double I, double P, int Rmin, int Rmax)
{
	ibep_p = P;
	ibep_u = U;
	ibep_i = I;
	ibep_rmin = Rmin;
	ibep_rplus = Rmax;
	emit changeIbepStatus(U, I, P, Rmin, Rmax);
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
	assign_handler(OP_GETKVITSCHZK, (PtrToFunc)MApplication::getKvitSCHZK, this);
	assign_handler(OP_GETSCHBK, (PtrToFunc)MApplication::getSCHBK, this);
	assign_handler(OP_GETKVITKPI, (PtrToFunc)MApplication::getKvitKPI, this);
	assign_handler(OP_SHOWMSG, (PtrToFunc)MApplication::sendIbepErrMSg, this);
}

DWORD MApplication::SendKPI(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	DWORD* kp = kpi->kpi.dwKPI;

	/*if (m_app->cur_rezh == IMIT_SINCHR_REZH)
	{
		int flag = 0;
		QMetaObject::invokeMethod(static_cast<QObject*>(par), "emitRemoteCall", Qt::DirectConnection, 
		Q_ARG(QString, "ЗАДАТЬ_ИМИТ_КВИТ"), Q_ARG(QVariantList, 
		QVariantList()	<< "ДА_СЧЗК"), Q_ARG(int&, flag));
	}

	if (m_app->cur_rezh == IMIT_KPI_REZH)
	{
		int flag = 0;
		QMetaObject::invokeMethod(static_cast<QObject*>(par), "emitRemoteCall", Qt::DirectConnection, 
		Q_ARG(QString, "ЗАДАТЬ_ИМИТ_КВИТ"), Q_ARG(QVariantList, 
		QVariantList()	<< "ДА_КПИ"), Q_ARG(int&, flag));
	}
	*/
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "emitSendKPI", Qt::DirectConnection, 
								Q_ARG(QString, "ВЫДАТЬ_КПИ"), Q_ARG(QVariantList, 
								QVariantList()	<< swapInt(int(kp[0])) 
												<< swapInt(int(kp[1])) 
												<< swapInt(int(kp[2])) 
												<< swapInt(int(kp[3]))));

	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " запрос КПИ")); 

	return 0;
}
void MApplication::kpiRes(int res)
{
	toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Начало Донесение - " + QString::number(res));
	typedef DWORD (_stdcall*finSendKPI)(BYTE);
	finSendKPI fin_send_kpi = (finSendKPI)GetProcAddress(MCA_LIB, "FinSendKPI");
	fin_send_kpi(res);
	toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Конец Донесение - " + QString::number(res));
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
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " перед get  КПИ %1").arg(int(kpi->result))));
	MApplication* m_app = static_cast<MApplication*>(par);
	SetEvent(m_app->EndKpiEvent);
	m_app->setRes(kpi->result);
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "после  get  КПИ %1").arg(int(kpi->result))));
	return 0;
}

DWORD MApplication::getKvitSCHZK(PMSG_PUOP schzk, void* par)
{
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " перед get Квитанция СЧЗК %1").arg("")));
	MApplication* m_app = static_cast<MApplication*>(par);
	QVariantList res;

	m_app->getFrameData(res, KVIT_SCHZK, m_app);
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " после get Квитанция СЧЗК %1").arg("")));
	/*if (m_app->cur_rezh == IMIT_SINCHR_REZH)
	{	
		int flag = 0;
		QMetaObject::invokeMethod(m_app, "emitRemoteCall", Qt::DirectConnection, 
		Q_ARG(QString, "ЗАДАТЬ_ИМИТ_КВИТ"), Q_ARG(QVariantList, 
		QVariantList()	<< "СТЕРЕТЬ"), Q_ARG(int&, flag));
	}
	*/
	if(schzk && schzk->yesSCHZK)
	{
		unsigned long tmp = res.at(0).toUInt();
		//QMetaObject::invokeMethod(m_app, "toProtocol",  Qt::DirectConnection, Q_ARG(QString, QString("___________________СЧЗК %1__________________").arg(tmp)));
		*(schzk->yesSCHZK) = res.count() ? res.at(0).toBool() : false;
		return 0;
	}
	else
		return 1;
}

DWORD MApplication::getSCHBK(PMSG_PUOP schbk, void* par)
{
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Начало выдать СЧБК"));
	MApplication* m_app = static_cast<MApplication*>(par);

	QVariantList res;
	m_app->getFrameData(res, SCHBK, m_app);
	/*QVariantList tmp_res;
	m_app->getFrameData(tmp_res, SCHBK, m_app);
	QVariantList res = tmp_res.count() ? tmp_res.at(0).toList() : QVariantList();*/
	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Конец выдать СЧБК"));
	DWORD schbk_res = res.count() ? res.at(0).toUInt() : 0;
	if(schbk && schbk->SCHBK)
	{
		*(schbk->SCHBK) = WORD(schbk_res >> 16);
		*(schbk->SCHBK + 1) = WORD(schbk_res);
		return 0;
	}
	else
		return 1;
}

DWORD MApplication::getKvitKPI(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	QVariantList res;
	
	m_app->getFrameData(res, KVIT_KPI, m_app);

	/*if (m_app->cur_rezh == IMIT_KPI_REZH)
	{
		int flag = 0;
		QMetaObject::invokeMethod(m_app, "emitRemoteCall", Qt::DirectConnection, 
		Q_ARG(QString, "ЗАДАТЬ_ИМИТ_КВИТ"), Q_ARG(QVariantList, 
		QVariantList()	<< "СТЕРЕТЬ"), Q_ARG(int&,flag));
	}*/


	if(kpi && kpi->yesKPI)
	{
		unsigned long tmp = res.at(0).toUInt();
		//QMetaObject::invokeMethod(m_app, "toProtocol",  Qt::DirectConnection, Q_ARG(QString, QString("___________________КПИ %1__________________").arg(tmp)));
		*(kpi->yesKPI) = res.count() ? res.at(0).toBool() : false;
		return 0;
	}
	else
		return 1;
}

void MApplication::getFrameData(QVariantList& res_list, data_type type, QObject* obj)
{
	//emit toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "___________________ПЕРЕД СИГНАЛОМ__________________");
	int i_end = (type == SCHBK) ? 3 : 2;//Для СЧБК надо 3 кадра максимум
	for(int i = 0; i < i_end; ++i)
	{
		if(!checkFrameData(type))
		{
			//emit toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "___________________ПЕРЕД СИГНАЛОМ__________________");
			QTime time;
			time.start();
			QMetaObject::invokeMethod(obj, "needFrameData", Qt::DirectConnection);

			int wait_time = (cur_mode == VTF) ? 25000 : 10000;
			while(MsgWaitForMultipleObjects(1, &ReceiveFrameDataEvent, FALSE, wait_time, QS_ALLEVENTS) != 0)
			{
				QCoreApplication::processEvents();
				if(time.elapsed() >= wait_time)
				{
					toProtocol("Ошибка получения данных: превышен заданный временной интервал исполнения");
					break;
				}
			}
		}
		ResetEvent(ReceiveFrameDataEvent);
	}
	res_list.append((last_receive_frame_data.count() > type) ? last_receive_frame_data.at(type) : QVariantList());
	//emit toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "___________________ПОСЛЕ СИГНАЛА__________________");
}

void MApplication::frameDataSlot(QVariantList data)
{
	QString hh = "";
	int i = -1;
	/*foreach(QVariant val, data)
	{
		/*if(i == 2)
			hh += QString("\narg %1  = %2").arg(++i).arg(val.toList().at(0).toInt(), 4, 16, QChar('0'));
		else*/
	/*		hh += QString("\narg %1  = %2").arg(++i).arg(val.toInt(), 4, 16, QChar('0'));
	}*/
	//toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "___________________ПРИШЛИ ДАННЫЕ__________________");
	//emit toProtocol(QString("___________________ПРИШЛИ ДАННЫЕ %1__________________").arg(hh));
	/*if(need_next_frame)
	{
		QVariantList schbk_list = last_receive_frame_data.at(SCHBK).toList();
		if(schbk_list.count() == 2)
		{
			QVariantList data_list = data[SCHBK].toList();
			if(data_list.count() == 2)
			{
				int len = data_list.at(1).toInt();
				DWORD schbk_old = schbk_list.at(0).toUInt();
				schbk_old = (DWORD(schbk_old << len) | DWORD(data_list.at(0).toUInt()));
			}
			else
				emit toProtocol("СЧБК в следующем кадре не найдена!");			
		}
		else
			last_receive_frame_data.insert(SCHBK, QVariant(data[SCHBK])); 
	

		need_next_frame = false;
	}
	else*/
	if(last_receive_frame_data.contains(SCHBK))
	{
		if(data.contains(SCHBK))
		{
			QVariantList schbk_list = last_receive_frame_data.at(SCHBK).toList();
			QVariantList data_list = data[SCHBK].toList();
			if(schbk_list.count() == 2)
			{
				if(data_list.count() == 2)
				{
					int len = data_list.at(1).toInt();
					DWORD schbk_old = schbk_list.at(0).toUInt();
					schbk_old = (DWORD(schbk_old << len) | DWORD(data_list.at(0).toUInt()));
					data_list.clear();
					data_list.push_back(quint32(schbk_old));
					data_list.push_back(len + schbk_list.at(1).toInt());
					last_receive_frame_data.insert(SCHBK, QVariant(data[SCHBK])); 
				}
				//else ничего не делаем 
			}
			else
				last_receive_frame_data = data;
		}
		//else ничего не делаем 
	}
	else
		last_receive_frame_data = data;

	SetEvent(ReceiveFrameDataEvent);
}

bool MApplication::checkFrameData(int type)
{
	switch(type)
	{
		case KVIT_KPI :
			return (last_receive_frame_data.count() > KVIT_KPI) ? (last_receive_frame_data.at(KVIT_KPI).toInt()) : 0;
		case KVIT_SCHZK:
			return (last_receive_frame_data.count() > KVIT_SCHZK) ? (last_receive_frame_data.at(KVIT_SCHZK).toInt()) : 0;
		case SCHBK:
			{
				if(last_receive_frame_data.count() > SCHBK)
				{
					DWORD schbk_res = last_receive_frame_data.at(SCHBK).toUInt();
					int schbk_len = last_receive_frame_data.at(SCHBK + 1).toInt();
					return (schbk_len == 31);
				}
				return false;
			}
		default:
			return true;
	};
}

DWORD MApplication::sendIbepErrMSg(PMSG_PUOP kpi, void* par)
{
	MSG_PUOP msg_p = *kpi;

	MApplication* m_app = static_cast<MApplication*>(par);

	char* c_str = (char*)msg_p.b;
	QString str(c_str);
	
	m_app->toProtocol(str);
	return 0;
}
