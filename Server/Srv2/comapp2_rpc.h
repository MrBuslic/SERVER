#ifndef COMAPP2_RPC_H
#define COMAPP2_RPC_H
#include "socket_rpc.h"


class RPC_comapp2_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_comapp2_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("comapp2_slot_obj");}
	////////////////////////////////////
public slots:
	void set_i_ctrl(bool _ctrl);
	void SetNPKError(int code, QString err);
	void WaitTPOError(QString msg);
	void SetAIError();
	void stopWorking();
	bool is_alive();
	void keepClientAlive(int& _code);
	QString time_stamp();
	void changeStatusFunc(QString key, QString status);
	void TestModules(QVariantList modules);
	void SetDepModules(QVariantList modules);
	void ReconfigModules(QVariantList modules);
	void TestAllModules();
	int VREMYA_TEST1003();
	int SAMOKONTROL_TEST1003();
	int SBROS_TEST1003();
	int PROGRAMMA_TEST1003(int N, QString IMYA);
	int PUSK_TEST1003(int NOMER, int CIKL);
	int STOP_TEST1003();
	int ZAPROS_TEST1003();
	int USTANOVIT_NPK_AI(QVariantList UN1);
	int SNYAT_NPK_AI(QVariantList UN1);
	int NACHAT_KONTROL_AI(int DLIT);
	int KONTROL_AI(QVariantList NOMER1);
	int NACHAT_KONTROL_AI_ADS(int DLIT);
	int KONTROL_AI_ADS(QVariantList NOMER1);
	int KONTROL_AI_LINIYA(QString LINIYA, QVariantList NOMER1);
	int kontrol_ai_local(QVariantList NOMER1, int line);
	int PRIZNAK_KOM_BKUPI(int NOMER_KOMANDY);
	int KONTROL_STYKOVKI_MCA();
	int KONTROL_STYKOVKI_BKUPI(int ETALON1, int ETALON2);
	int KONTROL_STYKOVKI_PUOP(QVariantList ETALON1);
	int KONTROL_BS_RX120();
	int NACHAT_KONTROL_PODRYVA(double NAPR_NIZH, double NAPR_VERX);
	int KONTROL_PODRYVA(QString IMYA_GRUPPY, QString REZHIM);
	int KONTROL_PIROPATRONOV(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX);
	int KONTROL_PIROPATRONOV_4P(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX);
	int KONTROL_DOZ_BSDK(double NAPR_VERX, QVariantList& NAPR_VYX, QVariantList& SOPR_VYX);
	int KONTROL_TM_AFS(QVariantList IMYA1_ZNACHENIE1);
	int KONTROL_TM_BAU(QVariantList IMYA1_ZNACHENIE1);
	int SAMOKONTROL_MKPA_PIRO(double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX);
	int KONTROL_CHASTOTY(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2);
	int VKLYUCHIT_IBP(double NAPRYAZHENIE, int PRIZNAK_VYKLYUCHENIYA_KP100_30);
	int IZMERENIE_NAPRYAZHENIYA_IBP(double& NAPRYAZHENIE);
	int OTKL_IBP();
	int PODAT_BS_BKUPI(QVariantList SH1);
	int SNYAT_BS_BKUPI(QVariantList SH1);
	int KONTROL_MOSHHNOSTI_BKUPI(int MOSHH1, int MOSHH2);
	int KONTROL_IZOLYACII_BKUPI(int MSI, double& IMYA_PEREM);
	int KONTROL_ZAMYKANIYA_BS();
	int CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList& IMYA);
	int VKL_OPROS_KP100();
	int VYKL_OPROS_KP100();
	int PODKLYUCHIT_NAGRUZKI_KU(QString TIP);
	int OTKLYUCHIT_NAG_KU();
	int USTANOVIT_POROG_AI(double L0P, double L1P, double L0M, double L1M);
	int PODAT_BS_UKP_LKA05(int KOD);
	int SNYAT_BS_UKP_LKA05();
	int IZMERIT_SOPR_UT_KSOI();
	int VYDAT_KU_S_MCA_SH(int PSHM, int MSHM, QString VYX);
	int VYDAT_RKU_S_MCA_SH(int RSH, QString VYX);
	int N9010A_SBROS_NASTROEK();
	int N9010A_UST_DIAPAZON_CHASTOT(double NACH_CHASTOTA, QString ED_IZM1, double KONECH_CHASTOTA, QString ED_IZM2);
	int N9010A_UST_POLOSY_CHASTOT(double ZNACHENIE, QString ED_IZM);
	int N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA();
	int N9010A_SNIMOK_EKRANA(QString IMYA_FAJLA);
	int N9010A_UST_ED_IZMER_VERT_SHKALY(QString ED_IZM);
	int N9010A_IZMERIT_UROVEN_SIGNALA(double& UR_SIG);
	int VKL_KONTROL_SOPR_UTECHKI();
	int OTKL_KONTROL_SOPR_UTECHKI();
	int RAZRESH_KONTROL_SOPR_UTECHKI(bool RAZRESH);
	int VKL_KONTROL_NAPR_UTECHKI();
	int UST_KONTROL_NAPR_UTECHKI(double NAPR);
	int OTKL_KONTROL_NAPR_UTECHKI();
	int RAZRESH_KONTROL_NAPR_UTECHKI(bool RAZRESH);
	int SOXR_SOPR_UTECHKI_PUOP(int SOPR_MINUS, int SOPR_PLYUS);
	int PARAMETRY_SOPR_UTECHKI(int ETALON, int VREMYA, double SOPR_IZM);
	int OSCIL_AVTOUSTANOVKA();
	int OSCIL_MASHTAB_GORIZONTALNO(int ZNACHENIE, QString ED_IZM);
	int OSCIL_MASHTAB_VERTIKALNO(int KANAL, int ZNACHENIE, QString ED_IZM);
	int OSCIL_UROVEN(int KANAL, int ZNACHENIE, QString ED_IZM);
	int OSCIL_ODINOCHNYJ_ZAPUSK();
	int OSCIL_SOXRANIT_SIGNAL(QString IMYA, int ISTOCHNIK);
	int OSCIL_ZAXVAT_SXS(int TRIGER);
	int OSCIL_SNIMOK_EKRANA(QString IMYA_FAJLA);
	int OSCIL_VYBOR_KANALA(QString SOSTOYANIE, int KANAL);
	int OSCIL_STOP_PUSK(QString SOSTOYANIE);
	int OSCIL_NASTR_PO_UMOLCH();
	int OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(int ZNACHENIE);
	int SCHITAT_MIN_ZNACH_SOPR_UTECHKI(QVariantList& SOPR_PLUS, QVariantList& SOPR_MINUS, QString DATA_NACHALA, QString DATA_OKONCHANIYA);
	int SCHITAT_MAKS_ZNACH_NAPR_UTECHKI(QVariantList& NAPR_UTECHKI, QString DATA_NACHALA, QString DATA_OKONCHANIYA);
	int VKLYUCHIT_STANDART();
	int VYKLYUCHIT_STANDART();
	int KONTROL_Rvx_RM_MBK07(double& IMYA_PEREM);
	int KONTROL_Rvyx_KPRD(double& IMYA_PEREM);
	int ZADAT_IMIT_SP(QVariantList ETALON1);
	int ZADAT_IMIT_SCHBK(int SCHBK);
	int ZADAT_IMIT_SCHBI(QVariantList SCHBI1);
	int ZADAT_IMIT_KVIT(QString IMYA);
	int ZADAT_IMIT_INF_CBK(QVariantList IMYA1);
	int VKLYUCHIT_IMIT_KADR();
	int SOSTOYANIE_IMIT_KADR();
	int OTKLYUCHIT_IMIT_KADR();
	int OCHISTIT_IMIT_KADR();
	int REZHIM_IMIT_KADR(QString REZH);
	int PSP_IMIT_KADR(int PSP);
	int FAJL_IMIT_KADR(QString IMYA);
	int ZAGRUZKA_IMIT_BKOI(QString IMYA, QString REZHIM);
	int ZAPUSK_IMIT_BKOI(double VYX_NAPR, int CIKL);
	int SBROS_IMIT_BKOI();
	int OPROS_IMIT_BKOI(int& SOST);
	int STOP_IMIT_BKOI();
	void getStatus();
	bool connect_to_monitor();
	bool connect_kpa_mch();
	void newPI8datas(QVariant new_data);
	////////////////////////////////////
	QVariantList Modules();
	double AI_U_MINUS();
	double AI_U_PLUS();
	double AI_t();
	int NORMA_NPK_MOSCH();
	int NORMA_NPK_AI();
	QVariantList TOKI();
};

class RPC_comapp2_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_comapp2_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("comapp2_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_comapp2_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_comapp2_SLOT_Object> get_comapp2_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_comapp2_SLOT_Object> rpc_obj;

};

class RPC_comapp2_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_comapp2_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("comapp2_signal_obj");
		connect(this, SIGNAL(connect_signal(QString, bool)), this, SLOT(send_connect(QString, bool)), Qt::BlockingQueuedConnection); 
	}
public slots:
	void read_data();
	void send_connect(QString signal_name, bool _connect);
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void connect_signal(QString signal_name, bool _connect);
	void u_utechki_fail(double v);
	void u_utechki_current(double v, double u_et);
	void resistMeasureErr();
	void resistChanged(double Rp, double Rm, double et_p, double et_m);
	void imitInfUpdated(QVariantList new_cbk_inf, int inf_type);
	void timeStamp(QString& tim_str);
	void dataReady();
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message, int message_type);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void client_list_updated(QStringList addr_list);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();
	void NPKError(int code, QString msg);
	void kp100_u(double u);
};

class RPC_comapp2_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_comapp2_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("comapp2_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_comapp2_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_comapp2_SIGNAL_Object> rpc_obj;
};

#endif
