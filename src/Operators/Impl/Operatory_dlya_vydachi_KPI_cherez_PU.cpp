#include "application.h"
#include <qfile.h>
#include <qtextstream.h>

int MApplication::PODKLYUCHIT_MPSH_impl(int KR, int MKO)
{
	typedef DWORD (__stdcall*PODKL14H736)(BYTE, BYTE);
	static PODKL14H736 inc_14h736 = (PODKL14H736)GetProcAddress(MCA_LIB, "Include14H736");

	return inc_14h736(KR, MKO);
}

int MApplication::OTKLYUCHIT_MPSH_impl()
{
	typedef DWORD (__stdcall*OTKL14H736)();

	static OTKL14H736 close_14h736 = (OTKL14H736)GetProcAddress(MCA_LIB, "Close14H736");

	return close_14h736();
}

int MApplication::PODKLYUCHIT_MPR_impl(int KR, int MKO)
{
	typedef DWORD (__stdcall*PODKL14H737)(BYTE, BYTE);
	static PODKL14H737 inc_14h737 = (PODKL14H737)GetProcAddress(MCA_LIB, "Include14H737");

	return inc_14h737(KR, MKO);
}

int MApplication::OTKLYUCHIT_MPR_impl()
{
	typedef DWORD (__stdcall*OTKL14H737)();

	static OTKL14H737 close_14h737 = (OTKL14H737)GetProcAddress(MCA_LIB, "Close14H737");

	return close_14h737();
}
int MApplication::VOJTI_SINXR_impl(int KA, int KP, int SI, int PK, int KD, int NS)
{
	typedef DWORD(__stdcall*VXSYNC)(SYNCINFO);
	static VXSYNC vx_sync = (VXSYNC)GetProcAddress(MCA_LIB, "Synchronize");
	SYNCINFO sinf;
	sinf.NumKA = KA;
	sinf.NumKP = KP;
	sinf.NumSI = SI; 
    sinf.Regim = PK; 
    sinf.CnrlRepMKO = KD;
	sinf.NumVxSync = NS;
	return vx_sync(sinf);
}

int MApplication::VYDAT_KPI_MCA_impl(int KANAL, int KD, int VI, int CHSKPI, QVariantList KPI1)
{
	typedef DWORD(__stdcall*SEND_KPI)(KPIINFO);
	static SEND_KPI send_kpi = (SEND_KPI)GetProcAddress(MCA_LIB, "SendKPI");
	KPIINFO kpi;
	kpi.ChanKPI = KANAL;
	kpi.CnrlRepMKO = KD;
	kpi.PrVidInf = VI; 
    kpi.CntWrdKPI = CHSKPI; 
	std::vector<DWORD> kpi_buf(KPI1.count());
	std::transform(KPI1.begin(), KPI1.end(), 
		kpi_buf.begin(),
		[](const QVariant& val)
			{	return val.toInt(); }
		);
	std::copy(kpi_buf.begin(), kpi_buf.end(), kpi.KPI);
	return NOT_IMPLEMENTED;
}
int MApplication::REZHIM_PRIEMA_MCA_impl(int REZHIM)
{
	typedef DWORD (__stdcall*SETREZHIM)(BYTE);

	static SETREZHIM set_rez = (SETREZHIM)GetProcAddress(MCA_LIB, "SetRegim");

	return set_rez(REZHIM);
}


