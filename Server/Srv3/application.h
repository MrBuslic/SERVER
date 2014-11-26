#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0)
#include <QApplication>
#include <QAXBindable>
#include <QAxFactory>
#include <qthread.h>
#include <qtimer.h>
#pragma pack(push, 1)
#include "MCAPUOP.h"
#pragma pack(pop)
#include <loki/Singleton.h>
#include <boost/shared_ptr.hpp>
#pragma warning (pop)


enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR,
};

class IbepStateThread : public QThread
{
	Q_OBJECT
public:
	IbepStateThread(QObject* parent = 0) : QThread(parent), npk_mosch_armed(false), npk_izol_armed(false)
	{

	}
	void stopSend()
	{
		working = false;
	}
	IBEPINFO getIbepInfo()
	{
		return last_ibep_info;
	}
	void SetNPKMoschArmed(bool flag)
	{
		npk_mosch_armed = flag;
	}
	void SetNPKIzolhArmed(bool flag)
	{
		npk_izol_armed = flag;
	}
	bool GetNPKMoschArmed()
	{
		return npk_mosch_armed;
	}
	bool GetNPKIzolhArmed()
	{
		return npk_izol_armed;
	}
	void SetMaxPower(double mp)		
	{
		max_power = mp;
	}
	void SetMinresistance(double mr)		
	{
		min_resistance = mr;
	}
protected:
	void run();
private:
	bool npk_izol_armed;
	bool npk_mosch_armed;
	double max_power;
	double min_resistance;
	IBEPINFO last_ibep_info;
	bool working;
	void sendIbepState();
signals:
	void toProtocol(QString str);
	void changeIbepStatus(double U, double I, double P, int Rmin, int Rmax);
	void izolError();
	void overPowerError();
};

class MApplication : public QObject, public QAxBindable
{
    Q_OBJECT

		///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{91451CB3-370D-4F9E-A559-F76D67A6B990}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{5A2F068E-3A52-4CB8-AD00-CEA6FC4186A5}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{6202D35E-D43B-4D92-90DE-9679F0EFF433}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")
public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
		 FreeLibrary(MCA_LIB);
	}
	HANDLE EndSyncEvent;
	HANDLE EndKpiEvent;
	HANDLE ReceiveFrameDataEvent;
	Q_PROPERTY(double IBEP_P READ getP);
	Q_PROPERTY(double IBEP_I READ getI);
	Q_PROPERTY(double IBEP_U READ getU);
	Q_PROPERTY(int IBEP_Rmin READ getRmin);
	Q_PROPERTY(int IBEP_Rplus READ getRplus);
	double getP()
	{
		return ibep_p;
	}
	double getI()
	{
		return ibep_i;
	}
	double getU()
	{
		return ibep_u;
	}
	int getRmin()
	{
		return ibep_rmin;
	}
	int getRplus()
	{
		return ibep_rplus;
	}
	static HMODULE MCA_LIB;
	static DWORD SendKPI(PMSG_PUOP kpi, void* par);
	static DWORD EndSync(PMSG_PUOP kpi, void* par);
	static DWORD EndKpi(PMSG_PUOP kpi, void* par);
	static DWORD getKvitSCHZK(PMSG_PUOP schzk, void* par);
	static DWORD getSCHBK(PMSG_PUOP schbk, void* par);
	static DWORD getKvitKPI(PMSG_PUOP kpi, void* par);
	void setRes(DWORD res)
	{
		last_res = res;
	}
	int cur_rezh;
	static DWORD sendIbepErrMSg(PMSG_PUOP kpi, void* par);
private:
	enum data_type{KVIT_KPI = 0, KVIT_SCHZK, SCHBK};
	enum kvit_enum{DA_SCHZK_PK1= 0x1, DA_SCHZK_PK2 = 0x2, DA_KPI1 = 0x3, DA_KPI2_KS = 0x4, DA_KPI2_IS = 0xf};
	enum rezh_type{IMIT_SINCHR_REZH = 0, IMIT_KPI_REZH, NO_IMIT_REZH};
	bool need_next_frame;
	DWORD last_res;
	static int swapInt(int a);
	int func_res;
	double ibep_p;
	double ibep_u;
	double ibep_i;
	int ibep_rmin;
	int ibep_rplus;
	#include "Operatory_upravleniya_BS_MCA_impl.hpp"
	#include "Operatory_dlya_vydachi_KPI_cherez_PU_impl.hpp"

//-------------------------------------------------------------
	bool isCVK;
//	#include "Vydachi_KPI.h"
	int PODKLYUCHIT_MPSH_impl_CVK(int KR, int MKO);
	int PODKLYUCHIT_MPSH_impl_PUOP(int KR, int MKO);
	int OTKLYUCHIT_MPSH_impl_CVK();
	int OTKLYUCHIT_MPSH_impl_PUOP();
	int PODKLYUCHIT_MPR_impl_CVK(int KR, int MKO, int FK);
	int PODKLYUCHIT_MPR_impl_PUOP(int KR, int MKO, int FK);
	int OTKLYUCHIT_MPR_impl_CVK();
	int OTKLYUCHIT_MPR_impl_PUOP();
	int VOJTI_SINXR_impl_CVK (int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK);
	int VOJTI_SINXR_impl_PUOP(int KA,int  KP, int SI, int PK, int KD, int NS, int PKOI, int KKK);	
	int VYDAT_KPI_MCA_impl_CVK (int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1);
	int VYDAT_KPI_MCA_impl_PUOP(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1);
	int REZHIM_PRIEMA_MCA_impl_CVK(int REZHIM);
	int REZHIM_PRIEMA_MCA_impl_PUOP(int REZHIM);
	int ZAVERSHENIE_SEANSA_MPSH_impl_CVK();
	int ZAVERSHENIE_SEANSA_MPSH_impl_PUOP();
	int ZADANIE_RAB_KA_impl_CVK (int KA, int SI);
	int ZADANIE_RAB_KA_impl_PUOP(int KA, int SI);
//-------------------------------------------------------------


	IbepStateThread ibep_thread;
	QString mca_dll_path;
	QString settings_fname;
	//QTimer ibep_timer;
	int NPK;
	/*double max_power;
	double min_resistance;
	bool npk_mosch_armed;
	bool npk_izol_armed;*/
	QVariantList last_receive_frame_data;
	void makeSignals(const IBEPINFO& info, bool show_msg);
	void connectFunctions();
	bool checkFrameData(int type);
	QString errorMCALIBStr;
public slots:
	void sendIbepState(double U, double I, double P, int Rmin, int Rmax);
	void kpiRes(int res);
	void SetNPKError(int code, QString err)
	{
		NPK = code;
		this->toProtocol(err);
		emit NPKError(code, err);
	}
	void SetOverPowerError()
	{
		NPK = 1;
		SetNPKError(1, "Превышена допустимая мощность");
	}
	void SetIzolError()
	{
		NPK = 1;
		SetNPKError(1, "Сопротивление изоляции меньше нормы");
	}
	bool is_alive()
	{
		return true;
	}
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(QString message)
	{
		emit toProtocols(message);
	}
	void toLog(QString message)
	{
		emit toLogs(message);
	}
	int SOSTOYANIE_IBEP(QVariant& IMYA);
	int INFORMACIYA_IBEP(QVariant& IMYA);
	int PODKL_K_IBEP();
	int OTKL_IBEP();
	int USTANOVKA_NAPR_IBEP(double NAPR);
	int PODKL_KOMMUT_BS();
	int OTKL_KOMMUT_BS();
	int PODKL_NEKOMMUT_BS();
	int OTKL_NEKOMMUT_BS();
	int PERIOD_TOKA_UTECHKI(int VREMYA);
	int VKL_KONTROL_TOKA_UTECHKI();
	int OTKL_KONTROL_TOKA_UTECHKI();
	int PODKL_K_CVK();
	int OTKL_CVK();
	int USTANOVIT_NPK_MOSHH(int N, QString PR);
	int SNYAT_NPK_MOSHH();
	int USTANOVIT_NPK_IZOLYACII(int R, QString PR);
	int SNYAT_NPK_IZOLYACII();

	int PODKLYUCHIT_MPSH(int KR, int MKO);
	int OTKLYUCHIT_MPSH();
	int PODKLYUCHIT_MPR(int KR, int MKO, int FK);
	int OTKLYUCHIT_MPR();
	int VOJTI_SINXR(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK);
	int VYDAT_KPI_MCA(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1);
	int REZHIM_PRIEMA_MCA(int REZHIM);
	int ZAVERSHENIE_SEANSA_MPSH();
	int ZADANIE_RAB_KA(int KA, int SI);

	void remoteCall(QString name, QVariantList args)
	{
		emit emitSendKPI(name, args);
	}
	void getFrameData(QVariantList& res_list, data_type type, QObject* obj);
	void frameDataSlot(QVariantList data);
signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение об изменении статуса устройства
	 *	\param ibep_state - состояние ИБЭП
	 */
	void changeIbepStatus(double U, double I, double P, int Rmin, int Rmax);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в протокол
	 *	\param message - текст сообщения
	 */
	void toProtocols(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLogs(QString message);
	void NPKError(int code, QString msg);
	void emitSendKPI(QString name, QVariantList args);
	void emitRemoteCall(QString name, QVariantList args, int& res);
	void ibepErrMsg(QString err_msg);

	void needFrameData();
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif