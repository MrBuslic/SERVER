#include "application.h"
#include <qfile.h>
#include <qtextstream.h>

int MApplication::SOSTOYANIE_IBEP_impl(QVariant& IMYA)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*getIbepSt)(pIBEPSTATE);
	static getIbepSt get_ibep_st = (getIbepSt)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPSTATE state;
	if(get_ibep_st != NULL)
	{
		res = get_ibep_st(&state);

		toProtocol(QString("Состояние ИБЭП: \n\tпризнак установки сетевого соединения с ИБЭП %1, \
									\n\tпризнак подключение коммутируемой БС %2,\
									\n\tпризнак подключение некоммутируемой БС %3,\
									\n\tпризнак подключение контроля тока утечки %4")
									.arg(state.ConnIBEP).arg(state.CommBC).arg(state.NoCommBC).arg(state.CntrIUt));
		QVariantMap vmap;
		vmap.insert("ConnIBEP", state.ConnIBEP);
		vmap.insert("CommBC", state.CommBC);
		vmap.insert("NoCommBC", state.NoCommBC);
		vmap.insert("CntrIUt", state.CntrIUt);

		IMYA  = vmap;
	}
	else
		toProtocol("Ошибка получения информации о текущем состоянии ИБЭП: нулевой указатель на функцию подключения из библиотеки");
	return res;
}

int MApplication::INFORMACIYA_IBEP_impl(QVariant& IMYA)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	QVariantMap vmap;
	typedef DWORD (_stdcall*getIbepInf)(pIBEPINFO);
	static getIbepInf get_ibep_inf = (getIbepInf)GetProcAddress(MCA_LIB, "GetIBEPInfo");
	IBEPINFO  info;
	if(get_ibep_inf != NULL)
	{
		res = get_ibep_inf(&info);
		if(!res)
			makeSignals(info, true);

		toProtocol(QString("Информация ИБЭП: \n\tсила тока %1, \
								\n\tнапряжение питания %2,\
								\n\tмощность %3,\
								\n\tсопротивление изоляции по минусовой шине %4,\
								\n\tсопротивление изоляции по плюсовой шине %5")
								.arg(info.I).arg(info.U).arg(info.P).arg(info.Rmin).arg(info.Rplus));

		vmap.insert("U", info.U);
		vmap.insert("I", info.I);
		vmap.insert("P", info.P);
		vmap.insert("Rmin", int(info.Rmin));
		vmap.insert("Rplus", int(info.Rplus));
		
		IMYA  = vmap;
	}
	else
		toProtocol("Ошибка получения информации о параметрах ИБЭП: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::PODKL_K_IBEP_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*conIBep)();
	static conIBep con_ibep = (conIBep)GetProcAddress(MCA_LIB, "ConnectIBEP");
	if(con_ibep != NULL)
	{
		res = con_ibep();
		if(!res)
		{
			sendIbepState(true);
			ibep_timer.start(1000);
		}
	}
	else
		toProtocol("Ошибка установки сетевого соединения с ИБЭП: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::OTKL_IBEP_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*discIbep)();
	static discIbep disc_ibep = (discIbep)GetProcAddress(MCA_LIB, "DisconnectIBEP");
	if(disc_ibep != NULL)
	{
		res = disc_ibep();
		if(!res)
			ibep_timer.stop();
	}
	else
		toProtocol("Ошибка разрыва сетевого соединения с ИБЭП: нулевой указатель на функцию подключения из библиотеки");
	
	return res;
}

int MApplication::USTANOVKA_NAPR_IBEP_impl(double NAPR)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*setU)(float);
	static setU set_u = (setU)GetProcAddress(MCA_LIB, "SetU");
	if(set_u != NULL)
	{
		res = set_u(NAPR);
		toProtocol(QString("Установлено напряжение ИБЭП %1 В").arg(NAPR));
	}
	else
		toProtocol("Ошибка установки напряжения: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::PODKL_KOMMUT_BS_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*setCombs)();
	static setCombs setComBS = (setCombs)GetProcAddress(MCA_LIB, "SetCommBS");
	if(setComBS != NULL)
		res = setComBS();
	else
		toProtocol("Ошибка подключения коммутируемой БС: нулевой указатель на функцию подключения из библиотеки");
	return res;
}

int MApplication::OTKL_KOMMUT_BS_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*resetCom)();
	static resetCom reset_com_bs = (resetCom)GetProcAddress(MCA_LIB, "ResetCommBS");
	if(reset_com_bs != NULL)
		res = reset_com_bs();
	else
		toProtocol("Ошибка отключения некоммутируемой БС: нулевой указатель на функцию подключения из библиотеки");
	return res;
}

int MApplication::PODKL_NEKOMMUT_BS_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*setNoCom)();
	static setNoCom setNoComNs = (setNoCom)GetProcAddress(MCA_LIB, "SetNoCommNS");
	if(setNoComNs != NULL)
		res = setNoComNs();
	else
		toProtocol("Ошибка подключения некоммутируемой БС: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::OTKL_NEKOMMUT_BS_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*resetNoCom)();
	static resetNoCom reset_no_com_bs = (resetNoCom)GetProcAddress(MCA_LIB, "ResetNoCommBS");
	if(reset_no_com_bs != NULL)
		res = reset_no_com_bs();
	else
		toProtocol("Ошибка отключения некоммутируемой БС: нулевой указатель на функцию подключения из библиотеки");
	
	return res;
}

int MApplication::PERIOD_TOKA_UTECHKI_impl(int VREMYA)
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*setCntrITime)(DWORD);
	static setCntrITime set_cntr_i_time = (setCntrITime)GetProcAddress(MCA_LIB, "SetTimeCntrIut");
	if(set_cntr_i_time != NULL)
		res = set_cntr_i_time(VREMYA);
	else
		toProtocol("Ошибка установки периода контроля тока утечки: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::VKL_KONTROL_TOKA_UTECHKI_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*setCntrI)();
	static setCntrI set_cntr_i = (setCntrI)GetProcAddress(MCA_LIB, "SetCntrIut");
	if(set_cntr_i != NULL)
		res = set_cntr_i();
	else
		toProtocol("Ошибка начала контроля тока утечки: нулевой указатель на функцию подключения из библиотеки");
	
	return res;
}

int MApplication::OTKL_KONTROL_TOKA_UTECHKI_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
	{
		toProtocol("Ошибка библиотека не проинициализирована");
		return res;
	}
	typedef DWORD (_stdcall*resetCntrI)();
	static resetCntrI reset_cntr_i = (resetCntrI)GetProcAddress(MCA_LIB, "ResetCntrIut");
	if(reset_cntr_i != NULL)
		res = reset_cntr_i();
	else
		toProtocol("Ошибка прекращения контроля тока утечки: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::PODKL_K_CVK_impl()
{
	if(MCA_LIB)
		FreeLibrary(MCA_LIB);

	MCA_LIB = LoadLibrary((wchar_t*)mca_dll_path.utf16());
	
	connectFunctions();

	QString addr = "";
	int port = 0;

	if(QFile::exists(settings_fname))
	{
		QFile file(settings_fname);
		
		if(file.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			QTextStream in(&file);
			addr = in.readLine();
			port = in.readLine().toInt();
			file.close();
		}
		else
			toProtocol("Ошибка на сервере №3: не удалось открыть файл настроек " + settings_fname);
	}
	int res = LOGIC_ERROR;
	typedef DWORD (__stdcall*MCAConnect)(char*, WORD);
	static MCAConnect mca_connect = (MCAConnect)GetProcAddress(MCA_LIB, "Connect");
	if(mca_connect != NULL)
		res = mca_connect(addr.toLocal8Bit().data(), unsigned int(port));
	else
		toProtocol("Ошибка подключения к ЦВК: нулевой указатель на функцию подключения из библиотеки");

	return res;
}

int MApplication::OTKL_CVK_impl()
{
	int res = LOGIC_ERROR;
	if(!MCA_LIB)
		return res;

	typedef DWORD (__stdcall*MCADisconnect)();
	static MCADisconnect mca_disconnect = (MCADisconnect)GetProcAddress(MCA_LIB, "Disconnect");
	if(mca_disconnect != NULL)
		res = mca_disconnect();
	else
		toProtocol("Ошибка разрыва сетевого соединения с ЦВК: нулевой указатель на функцию подключения из библиотеки");
	
	FreeLibrary(MCA_LIB);
	return res;
}

int MApplication::USTANOVIT_NPK_MOSHH_impl(int N, QString PR)
{
	max_power = N;
	npk_armed = true;
	return SUCCESS;
}
int MApplication::SNYAT_NPK_MOSHH_impl()
{
	if (npk_armed)
	{
		npk_armed = false;
	}
	else
		LOG_AND_RETURN("Непрерывный контроль мощности не установлен", SUCCESS);
	return SUCCESS;
}

int MApplication::PODKLYUCHIT_MPSH_impl(int KR, int MKO)
{
	/*typedef DWORD (__stdcall*PODKL14H736)(BYTE, BYTE);
	static PODKL14H736 inc_14h736 = (PODKL14H736)GetProcAddress(MCA_LIB, "Include14H736");

	return inc_14h736(KR, MKO);*/
	return NOT_IMPLEMENTED;
}

int MApplication::OTKLYUCHIT_MPSH_impl()
{
	/*typedef DWORD (__stdcall*OTKL14H736)();

	static OTKL14H736 close_14h736 = (OTKL14H736)GetProcAddress(MCA_LIB, "Close14H736");

	return close_14h736();*/
	return NOT_IMPLEMENTED;
}

int MApplication::PODKLYUCHIT_MPR_impl(int KR, int MKO)
{
	/*typedef DWORD (__stdcall*PODKL14H737)(BYTE, BYTE);
	static PODKL14H737 inc_14h737 = (PODKL14H737)GetProcAddress(MCA_LIB, "Include14H737");

	return inc_14h737(KR, MKO);*/
	return NOT_IMPLEMENTED;
}

int MApplication::OTKLYUCHIT_MPR_impl()
{
	/*typedef DWORD (__stdcall*OTKL14H737)();

	static OTKL14H737 close_14h737 = (OTKL14H737)GetProcAddress(MCA_LIB, "Close14H737");

	return close_14h737();*/
	return NOT_IMPLEMENTED;
}
int MApplication::VOJTI_SINXR_impl(int KA, int KP, int SI, int PK, int KD, int NS)
{
	/*typedef DWORD(__stdcall*VXSYNC)(SYNCINFO);
	static VXSYNC vx_sync = (VXSYNC)GetProcAddress(MCA_LIB, "Synchronize");
	SYNCINFO sinf;
	sinf.NumKA = KA;
	sinf.NumKP = KP;
	sinf.NumSI = SI; 
    sinf.Regim = PK; 
    sinf.CnrlRepMKO = KD;
	sinf.NumVxSync = NS;
	return vx_sync(sinf);*/
	return NOT_IMPLEMENTED;
}

int MApplication::VYDAT_KPI_MCA_impl(int KANAL, int KD, int VI, int CHSKPI, QVariantList KPI1)
{
	/*typedef DWORD(__stdcall*SEND_KPI)(KPIINFO);
	static SEND_KPI send_kpi = (SEND_KPI)GetProcAddress(MCA_LIB, "Synchronize");
	KPIINFO kpi;
	kpi.ChanKPI = KANAL;
	kpi.CnrlRepMKO = KD;
	kpi.PrVidInf = VI; 
    kpi.CntWrdKPI = CHSKPI; 
	std::vector<DWORD> kpi_buf(KPI1.count());
	std::transform(KPI1.begin(), KPI1.end(), 
		kpi_buf.begin(), kpi_buf.end(),
		[](const QVariant& val)
			{	return val.toInt(); }
		);
	kpi.KPI = const_cast<DWORD*>(kpi_buf.data());*/
	return NOT_IMPLEMENTED;
}
int MApplication::REZHIM_PRIEMA_MCA_impl(int REZHIM)
{
	/*typedef DWORD (__stdcall*SETREZHIM)(BYTE);

	static SETREZHIM set_rez = (SETREZHIM)GetProcAddress(MCA_LIB, "SetRegim");

	return set_rez(REZHIM);*/
	return NOT_IMPLEMENTED;
}


