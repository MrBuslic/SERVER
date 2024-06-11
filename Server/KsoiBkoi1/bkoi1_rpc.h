#ifndef BKOI1_RPC_H
#define BKOI1_RPC_H
#include "socket_rpc.h"


class RPC_bkoi1_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_bkoi1_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("bkoi1_slot_obj");}
	////////////////////////////////////
public slots:
	void setDefaultPath(const QString& path);
	void stopWorking();
	bool is_alive();
	void keepClientAlive(int& _code);
	QString time_stamp();
	void toProtocol(const QString& message);
	void toLog(const QString& message);
	void changeStatusFunc(QString key, QString status);
	void TestModules(QVariantList modules);
	void SetDepModules(QVariantList modules);
	void ReconfigModules(QVariantList modules);
	void TestAllModules();
	int USTANOVIT_OBMEN_MKO(int NOMER);
	int USTANOVIT_LINIYA_MKO(QString LINIYA);
	int USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH, int CHISLO, int POZ, int BIT);
	int SNYAT_ISKAZHENIYA_MKO();
	int ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1);
	int CHTENIE_AB_NEP(int A, int P_A, int CHSD);
	int VYDAT_OU_NEP(QString IMYA, int A);
	int ZADAT_NAPRYAZHENIE(int NAPR, int KANAL);
	int ZAPIS_AB_NEP_FAJL(int A, int P_A, QString IMYA_FAILA, int ZAD);
	int PEREZAGRUZIT_MONITOR();
	int UST_VYX_MFSK24E(QVariantList MASKA, QVariantList NOV_ZNACH);
	int IMP_KOM_MFSK24E(QVariantList MASKA, double T);
	int KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS);
	int KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS);
	int PREOBRAZ_KADR_V_KU10_BKOI(QString IMYA_VX_DIR, QString IMYA_VYX_DIR);
	int POBIT_SRAVN_KADR_BKOI(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N);
	int KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1);
	int SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM);
	int POBIT_SRAVN_FAJLY_BKOI(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN);
	int KONTROL_SP_TEST_BKOI(QString IMYA_DIR, QString REZHIM, int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT);
	int KONTROL_SP_TEST_BKOI_FAJL(QString IMYA_DIR, QString REZHIM, int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT);
	int KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON);
	int REZHIM_PRIYOM_BKOI(QString REZHIM);
	int ZAPUSK_PRIYOM_BKOI(QString REZHIM, int KADROV);
	int VYGRUZKA_PRIYOM_BKOI(QString IMYA);
	int RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS);
	int RCVS_STOP_PRIYOM_CVS();
	int RCVS_OPROS(int& REZ);
	int VKLYUCHIT_NI_RTRCVS();
	int VYKLYUCHIT_NI_RTRCVS();
	int ISPOLZOVAT_BI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4);
	int VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ);
	int ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT);
	int DOSTAVKA_RTRCVS(QString DOSTAVKA);
	void getStatus();
	bool connect_to_monitor();
	////////////////////////////////////
	QVariantList Modules();
	QVariantList MKO_buf();
	int prop_OS();
	bool prop_EXCHANGE_FLAG();
};

class RPC_bkoi1_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_bkoi1_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("bkoi1_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_bkoi1_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_bkoi1_SLOT_Object> get_bkoi1_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_bkoi1_SLOT_Object> rpc_obj;

};

class RPC_bkoi1_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_bkoi1_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("bkoi1_signal_obj");
	}
public slots:
	void read_data();
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void timeStamp(QString& tim_str);
	void dataReady();
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message, int msgType);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();
};

class RPC_bkoi1_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_bkoi1_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("bkoi1_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_bkoi1_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_bkoi1_SIGNAL_Object> rpc_obj;
};

#endif
