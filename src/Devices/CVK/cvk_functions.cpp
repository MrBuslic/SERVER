#include <application.h>


DWORD MApplication::SendKPI(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	DWORD* kp = kpi->kpi.dwKPI;
	struct
	{
		int operator() (int a)
		{
			//std::swap(((short*)&a)[0],((short*)&a)[1]);
			return a;
		}
	}swapInt;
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
	kpiRes(m_app->VYDAT_KPI(swapInt(int(kp[0])), swapInt(int(kp[1])), swapInt(int(kp[2])), swapInt(int(kp[3]))));

	QMetaObject::invokeMethod(static_cast<QObject*>(par), "toProtocols", Q_ARG(QString,	QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " запрос КПИ")); 
	return 0;
}
void MApplication::kpiRes(int res)
{
	//toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Начало Донесение - " + QString::number(res));
	typedef DWORD (_stdcall*finSendKPI)(BYTE);
	finSendKPI fin_send_kpi = (finSendKPI)GetProcAddress(MCA_LIB, "FinSendKPI");
	fin_send_kpi(res);
	//toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Конец Донесение - " + QString::number(res));
}

DWORD MApplication::EndSync(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	SetEvent(m_app->getSyncFramesClass().EndSyncEvent);
	m_app->getSyncFramesClass().setSyncRes(kpi->result);

	return 0;
}
DWORD MApplication::EndKpi(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	//m_app->toProtocol(QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " перед get  КПИ %1").arg(int(kpi->result)));
	SetEvent(m_app->getSyncFramesClass().EndKpiEvent);
	m_app->getSyncFramesClass().setSyncRes(kpi->result);
	//m_app->toProtocol(QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "после  get  КПИ %1").arg(int(kpi->result)));
	return 0;
}

DWORD MApplication::getKvitSCHZK(PMSG_PUOP schzk, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	//m_app->toProtocol(QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " перед get Квитанция СЧЗК %1").arg(""));
	
	QVariant res = m_app->getSyncFramesClass().getData(SyncFramesClass::KVIT_SCHZK);
	//m_app->toProtocol(QString(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + " после get Квитанция СЧЗК %1").arg(""));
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
		*(schzk->yesSCHZK) = res.toBool();
		return 0;
	}
	return 1;
}

DWORD MApplication::getSCHBK(PMSG_PUOP schbk, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	//m_app->toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Начало выдачи СЧБК");

	DWORD schbk_res = m_app->getSyncFramesClass().getData(SyncFramesClass::SCHBK).toULongLong();
	//m_app->toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "Конец выдачи СЧБК");
	if(schbk && schbk->SCHBK)
	{
		*(schbk->SCHBK) = WORD(schbk_res >> 16);
		*(schbk->SCHBK + 1) = WORD(schbk_res);
		return 0;
	}
	return 1;
}

DWORD MApplication::getKvitKPI(PMSG_PUOP kpi, void* par)
{
	MApplication* m_app = static_cast<MApplication*>(par);
	QVariant res = m_app->getSyncFramesClass().getData(SyncFramesClass::KVIT_KPI);

	/*if (m_app->cur_rezh == IMIT_KPI_REZH)
	{
		int flag = 0;
		QMetaObject::invokeMethod(m_app, "emitRemoteCall", Qt::DirectConnection, 
		Q_ARG(QString, "ЗАДАТЬ_ИМИТ_КВИТ"), Q_ARG(QVariantList, 
		QVariantList()	<< "СТЕРЕТЬ"), Q_ARG(int&,flag));
	}*/
	if(kpi && kpi->yesKPI)
	{
		*(kpi->yesKPI) = res.toBool();
		return 0;
	}
	return 1;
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