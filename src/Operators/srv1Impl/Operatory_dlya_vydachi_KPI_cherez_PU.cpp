#include "application.h"
#include <qfile.h>
#include <qtextstream.h>
#include <boost\shared_array.hpp>
#include <QTextCodec>
#include "Counters.hpp"
#include <QDate>
#include <stdio.h>

//---------------------------------------------------------------------------------------
//  ===================== ОБОБЩЕННАЯ РЕАЛИЗАЦИЯ ФУНКЦИЙ ========================
//---------------------------------------------------------------------------------------
// Функция "Подключить МПШ"
//
int MApplication::PODKLYUCHIT_MPSH_impl(int KR, int MKO)
{
	if (isCVK)	return PODKLYUCHIT_MPSH_impl_CVK(KR, MKO);
	else		return Init14H736(KR, MKO);
}
//---------------------------------------------------------------------------------------
// Функция "Отключить МПШ"
//
int MApplication::OTKLYUCHIT_MPSH_impl()
{
	if (isCVK)  return OTKLYUCHIT_MPSH_impl_CVK();
	else		return DeInit14H736();		
}
//---------------------------------------------------------------------------------------
// Функция "Подключить МПР"
//
int MApplication::PODKLYUCHIT_MPR_impl(int KR, int MKO, int FK)
{
	if (isCVK)  return PODKLYUCHIT_MPR_impl_CVK(KR, MKO, FK);
	else		return Init14H737(KR, MKO, FK);
}
//---------------------------------------------------------------------------------------
// Функция "Отключить МПР"
//
int MApplication::OTKLYUCHIT_MPR_impl()
{
	if (isCVK)  return OTKLYUCHIT_MPR_impl_CVK();
	else		return DeInit14H737();
}
//---------------------------------------------------------------------------------------
// Функция "Войти в синхронизацию"
//
int MApplication::VOJTI_SINXR_impl(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI,
									int KKK)
{
	int res = (isCVK)	? VOJTI_SINXR_impl_CVK (KA, KP, SI, PK, KD, NS, PKOI, KKK)
						: VOJTI_SINXR_PUOP(KA, KP, SI, PK, KD, NS, PKOI, KKK);	
	sync_frames.clearData();///чистим данные
	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Выдать КПИ МЦА"
//
int MApplication::VYDAT_KPI_MCA_impl(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2,
									 QVariantList KPI1)
{
	int res = (isCVK)	? VYDAT_KPI_MCA_impl_CVK (KANAL, KD, VI, CHSKPI, RKN, PKPI2, KPI1)
						: VYDAT_KPI_MCA_PUOP(KANAL, KD, VI, CHSKPI, RKN, PKPI2, KPI1);
	sync_frames.clearData();///чистим данные
	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Режим приема МЦА"
//
int MApplication::REZHIM_PRIEMA_MCA_impl(QString REZHIM)
{
	//sync_frames.setMaxWaitFrameTime((REZHIM == VTF) ? 50000 : 20000);
	int rez = 0;
	
	if("ПИ8" == REZHIM)
		rez = 1;
	else if("ВТФ" == REZHIM)
		rez = 2;

	if (isCVK)  return REZHIM_PRIEMA_MCA_impl_CVK(rez);
	else		return REZHIM_PRIEMA_MCA_PUOP(rez);
}
//---------------------------------------------------------------------------------------
// Функция "Завершение сеанса связи"
//
int MApplication::ZAVERSHENIE_SEANSA_MPSH_impl()
{
	if (isCVK)  return ZAVERSHENIE_SEANSA_MPSH_impl_CVK();
	else	    return this->EndSeanSv_PUOP();
}
//---------------------------------------------------------------------------------------
// Функция "Задание на работу КА"
//
int MApplication::ZADANIE_RAB_KA_impl(int KA, int SI)
{
	if (isCVK)  return ZADANIE_RAB_KA_impl_CVK(KA, SI);
	else		return ZADANIE_RAB_KA_PUOP(KA, SI);
}
//---------------------------------------------------------------------------------------
//  ===================== РЕАЛИЗАЦИЯ ФУНКЦИЙ ЧЕРЕЗ ЦВК ========================
//---------------------------------------------------------------------------------------
// Функция "Подключить МПШ"
//
int MApplication::PODKLYUCHIT_MPSH_impl_CVK(int KR, int MKO)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}

	typedef DWORD (__stdcall*PODKL14H736)(BYTE, BYTE);
	PODKL14H736 inc_14h736 = (PODKL14H736)GetProcAddress(MCA_LIB, "Include14H736");

	if(inc_14h736 != NULL)
	{
		ibep_thread.mutex.lock();
		res =  inc_14h736(KR, MKO) & 0xffff;
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка включения МПШ: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Отключить МПШ"
//
int MApplication::OTKLYUCHIT_MPSH_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}

	typedef DWORD (__stdcall*OTKL14H736)();

	OTKL14H736 close_14h736 = (OTKL14H736)GetProcAddress(MCA_LIB, "Close14H736");
	if(close_14h736 != NULL)
	{
		
		ibep_thread.mutex.lock();
		res =  close_14h736() & 0xffff;
		ibep_thread.mutex.unlock();
	}
	else
		toProtocol("Ошибка выключения МПШ: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Подключить МПР"
//
int MApplication::PODKLYUCHIT_MPR_impl_CVK(int KR, int MKO, int FK)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}

	typedef DWORD (__stdcall*PODKL14H737)(BYTE, BYTE, BYTE);
	PODKL14H737 inc_14h737 = (PODKL14H737)GetProcAddress(MCA_LIB, "Include14H737");
	if(inc_14h737 != NULL)
	{
		ibep_thread.mutex.lock();
		res =  inc_14h737(KR, MKO, FK) & 0xffff;
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка включения МПР: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Отключить МПР"
//
int MApplication::OTKLYUCHIT_MPR_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}

	typedef DWORD (__stdcall*OTKL14H737)();
	OTKL14H737 close_14h737 = (OTKL14H737)GetProcAddress(MCA_LIB, "Close14H737");

	if(close_14h737 != NULL)
	{
		ibep_thread.mutex.lock();
		res =  close_14h737() & 0xffff;
		ibep_thread.mutex.unlock();

	}
	else
		toProtocol("Ошибка выключения МПР: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Войти в синхронизацию"
//
int MApplication::VOJTI_SINXR_impl_CVK(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI,
									int KKK)
{	
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}

	typedef DWORD(__stdcall*VXSYNC)(SYNCINFO);
	VXSYNC vx_sync = (VXSYNC)GetProcAddress(MCA_LIB, "Synchronize");

	if(vx_sync != NULL)
	{
		SYNCINFO sinf;
		sinf.NumKA = KA;
		sinf.NumKP = KP;
		sinf.NumSI = SI; 
		sinf.Regim = PK; 
		sinf.CnrlRepMKO = KD;
		sinf.NumVxSync = NS;
		sinf.IsRT = PKOI;
		sinf.CntrKadr = KKK;
	
		//int flag = 0;
		//emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);

		//if (flag == 0)
		//	cur_rezh = IMIT_SINCHR_REZH;
		//else
		//	cur_rezh = NO_IMIT_REZH;

		bool is_run = ibep_thread.isRunning();
		if(is_run)
		{
			ibep_thread.stopSend();
			ibep_thread.wait(3000);
		}
		res = vx_sync(sinf);
		if(is_run)
			ibep_thread.start();
	/*bool yes_schzk = true;
	MSG_PUOP pp;
	pp.yesSCHZK = &yes_schzk;
	SendKPI(&pp, this);
	getKvitSCHZK(&pp, this);*/
	Counter counter;
		counter.start("мс");

		while(MsgWaitForMultipleObjects(1, &sync_frames.EndSyncEvent, FALSE, 60000, QS_ALLEVENTS) == 1)
		{
			QCoreApplication::processEvents();
			if(counter.elapsed() >= 120000)
			{
				res = 1;
				toProtocol("Ошибка вхождения в синхронизацию: превышен заданный временной интервал исполнения");
				break;
			}
		}

		ResetEvent(sync_frames.EndSyncEvent);

		res = sync_frames.getSyncRes();
		if(res)
		{
			typedef DWORD (__stdcall*getErr)(DWORD, char*);
			getErr get_err = (getErr)GetProcAddress(MCA_LIB, "GetErrorText");
			if(get_err != NULL)
			{
				char buf[256];
				get_err(res, buf); 
				QTextCodec* codec = QTextCodec::codecForName("cp1251");
				QString tmp_str = codec->toUnicode(buf);
				toProtocol(tmp_str);
			}
			else
				toProtocol("Ошибка расшифровки сообщения об ошибке: нулевой указатель на функцию подключения из библиотеки");
		}
	}
	else
		toProtocol("Ошибка вхождения в синхронизацию: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Выдать КПИ МЦА"
//
int MApplication::VYDAT_KPI_MCA_impl_CVK(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	
	bool is_run = ibep_thread.isRunning();
	if(is_run)
	{
		ibep_thread.stopSend();
		ibep_thread.wait(3000);
	}
	typedef DWORD(__stdcall*SEND_KPI)(PKPIINFO);
	SEND_KPI send_kpi = (SEND_KPI)GetProcAddress(MCA_LIB, "SendKPI");
	
	if(is_run)
		ibep_thread.start();

	if(send_kpi != NULL)
	{
		PKPIINFO kpi = (PKPIINFO)new BYTE[sizeof(KPIINFO) + KPI1.count() * sizeof(DWORD)];
		kpi->ChanKPI = KANAL;
		kpi->CnrlRepMKO = KD;
		kpi->PrVidInf = VI; 
		kpi->CntWrdKPI = CHSKPI; 
		kpi->PrKPI = PKPI2;
		kpi->PrRKN = RKN;
		std::vector<DWORD> kpi_buf(KPI1.count());
		std::transform(KPI1.begin(), KPI1.end(), 
			kpi_buf.begin(),
			[](const QVariant& val)
				{	return val.toInt(); }
			);
		std::copy(kpi_buf.begin(), kpi_buf.end(), kpi->KPI);
	
		//int flag = 0;
		//emit emitRemoteCall("СОСТОЯНИЕ_ИМИТ_КАДР", QVariantList(), flag);

		//if (flag == 0)
		//	cur_rezh = IMIT_KPI_REZH;
		//else
		//	cur_rezh = NO_IMIT_REZH;

		ResetEvent(sync_frames.EndKpiEvent);
		res = send_kpi(kpi);
		Counter counter;
		counter.start("мс");
		unsigned int timeout = KPI1.count() * 50000 + 15000;
		toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "before wait KPI");
		while(MsgWaitForMultipleObjects(1, &sync_frames.EndKpiEvent, FALSE, timeout, QS_ALLEVENTS) != 0)
		{
			QCoreApplication::processEvents();
			if(counter.elapsed() >= timeout)
			{
				sync_frames.setSyncRes(1);
				toProtocol("Ошибка выдачи КПИ: превышен заданный временной интервал исполнения");
				break;
			}
		}
		toProtocol(QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss:zzz") + "after wait KPI");
		ResetEvent(sync_frames.EndKpiEvent);

		res = sync_frames.getSyncRes();
		if(res)
		{
			typedef DWORD (__stdcall*getErr)(DWORD, char*);
			getErr get_err = (getErr)GetProcAddress(MCA_LIB, "GetErrorText");
			if(get_err != NULL)
			{
				char buf[256];
				get_err(res, buf); 
				QTextCodec* codec = QTextCodec::codecForName("cp1251");
				QString tmp_str = codec->toUnicode(buf);
				toProtocol(tmp_str);
			}
			else
				toProtocol("Ошибка расшифровки сообщения об ошибке: нулевой указатель на функцию подключения из библиотеки");
		}
	}
	else
		toProtocol("Ошибка выдачи КПИ: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::REZHIM_PRIEMA_MCA_impl_CVK(int REZHIM)
{
//---------------------------------------------------------------------------------------
// Функция "Режим приема МЦА"

	int res = SUCCESS;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return LOGIC_ERROR;
	}

	typedef DWORD (__stdcall*SETREZHIM)(BYTE);

	SETREZHIM set_rez = (SETREZHIM)GetProcAddress(MCA_LIB, "SetRegim");

	if(set_rez != NULL)
		res =  set_rez(REZHIM);
	else
		toProtocol("Ошибка установки режима приема: нулевой указатель на функцию подключения из библиотеки");
		
	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Завершение сеанса связи"
//
int MApplication::ZAVERSHENIE_SEANSA_MPSH_impl_CVK()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (__stdcall*EndSeans)();

	EndSeans end_seans = (EndSeans)GetProcAddress(MCA_LIB, "EndSeanceSv");

	if(end_seans != NULL)
	{
		ibep_thread.mutex.lock();
		res =  end_seans() & 0xffff;
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка завершения сеанса: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Задание на работу КА"
//
int MApplication::ZADANIE_RAB_KA_impl_CVK(int KA, int SI)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol(errorMCALIBStr);
		return res;
	}
	typedef DWORD (__stdcall*SetParam14H737)(BYTE, BYTE);

	SetParam14H737 set_param = (SetParam14H737)GetProcAddress(MCA_LIB, "SetParam14H737");

	if(set_param != NULL)
	{
		ibep_thread.mutex.lock();
		res =  set_param(KA, SI) & 0xffff;
		ibep_thread.mutex.unlock();
		
	}
	else
		toProtocol("Ошибка задания работы КА: нулевой указатель на функцию подключения из библиотеки");

	return res;
}
//---------------------------------------------------------------------------------------
int MApplication::VYBOR_UST_UPR_MPSH_MPR_impl(QString UST)
{
	isCVK = (UST == "ЦВК");
	if(!isCVK && MCA_LIB)
	{
		if(MCA_LIB)
			OTKL_IBEP_impl_CVK();
		else
			ibep_thread.stopSend();
	}
	return SUCCESS;
}

int MApplication::VYBOR_UST_UPR_IBEP_impl(QString UST)
{
	isCVK_IBEP = (UST == "ЦВК");
	return SUCCESS;
}
//---------------------------------------------------------------------------------------
int MApplication::UST_SIGNAL_MPSH_MPR_impl(QString UST, int KR, QString SIGNAL)
{
	return UST_SIGNAL_MPSH_MPR_PUOP(UST,KR,SIGNAL);
}
//---------------------------------------------------------------------------------------
int MApplication::SNYAT_SIGNAL_MPSH_MPR_impl(QString UST, int KR, QString SIGNAL)
{
	return SNYAT_SIGNAL_MPSH_MPR_PUOP(UST,KR,SIGNAL);
}
//---------------------------------------------------------------------------------------
int MApplication::SCHIT_SOST_LINIJ_MPSH_MPR_impl(QString UST, int KR)
{
	return SCHIT_SOST_LINIJ_MPSH_MPR_PUOP(UST, KR);
}
//---------------------------------------------------------------------------------------
int MApplication::VYDAT_KMD_MPSH_MPR_impl(int ADR, int PODADR, QString NAPR, int CHSD, QVariantList SD1)
{
	return VYDAT_KMD_MPSH_MPR_PUOP(ADR, PODADR, NAPR, CHSD, SD1);
}
//---------------------------------------------------------------------------------------
