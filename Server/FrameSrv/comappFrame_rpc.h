#ifndef COMAPPFRAME_RPC_H
#define COMAPPFRAME_RPC_H
#include "socket_rpc.h"


class RPC_comappFrame_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_comappFrame_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("comappFrame_slot_obj");}
	////////////////////////////////////
public slots:
	bool is_alive();
	void keepClientAlive(int& _code);
	void toProtocol(const QString& message);
	void TestModules(QVariantList modules);
	void SetDepModules(QVariantList modules);
	void ReconfigModules(QVariantList modules);
	void TestAllModules();
	void BV_OnboardTimeSlot(int bv, QDateTime UTC);
	QString getXML();
	int RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS);
	int RCVS_STOP_PRIYOM_CVS();
	int RCVS_OPROS(int& REZ);
	int VKLYUCHIT_NI_RTRCVS();
	int VYKLYUCHIT_NI_RTRCVS();
	int ISPOLZOVAT_NI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4);
	int VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ);
	int ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT);
	int DOSTAVKA_RTRCVS(QString DOSTAVKA);
	int CHTENIE_MASSIVA_MKO(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_MKO_SD(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_VCH_SD(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_UFK(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_UFK_SD(QString BV, QString M, QVariantList& vals);
	int KONTROL_MASSIVA_MKO(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int KONTROL_MASSIVA_MKO_ZNACH(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int KONTROL_MASSIVA_UFK(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int SRAVNIT_MASSIV_MKO_UFK(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_VREMYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_UPR_INF(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_NAVIGACIYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_ORIENTACIYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_KORREKCII(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_ASN_NAVIGACIYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_TM(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_SM(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_IM(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_MIRPK(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_TMCI(QString BV, QVariantList NOM1_ZNACH1);
	int PRINYAT_KADR_BRTK(int N);
	int REZHIM_KONTR_KADRA(QString REZHIM);
	int PRINYAT_VCH(int N);
	int KONTROL_SP(int N, int CHBN, QVariantList ETALON1);
	int KONTROL_SCHBI(int N, QVariantList ETALON1);
	int CHTENIE_SCHBI(QVariantList& SCHBI, int N);
	int KONTROL_SCHBK(int N);
	int CHT_SCHBK(QVariantList& SCHBK, int N);
	int KONTROL_KADR_KVIT(int N);
	int KONTROL_INF_CBK(int N, int M, int CHBN);
	int KONTROL_DTK(int N);
	int KONTROL_KFK(int N, int M);
	int KONTROL_SHI(int N, int NOMER);
	int KONTROL_INFORMACII_BRTK(int TAKT1, int TAKT2, int TAKT3, int DANNYE);
	int POKAZAT_KADR(int N, int ST, int B);
	int NACHAT_PRIEM_VCH(int N, QString IMYA_PAPKI);
	int STOP_PRIEM_VCH();
	int POLUCHIT_STROKI_KADRA(int NOMER_KADRA, int I, int J, QVariantList& DANNYE);
	int VYDAT_PARAM_MKPRM(QString REZHIM, int NOMER, QVariant& IMYA_PARAM);
	int CHTENIE_FAJLOV_KADRA(QString REZHIM, QString PUT, int IMIT_PRIEMA);
	int STOP_CHTENIE_FAJLOV_KADRA();
	int KONTROL_SP_TEST(int KADR_NACH, int KADR_KON, int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT);
	int KONTROL_SP_TEST_FAJL(int KADR_NACH, int KADR_KON, int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT);
	int STOP_PRIEM_MKPRM();
	int MASSIV_PRINYATYX_BV(QVariantList& ZNACHENIYA);
	int TEK_REZHIM_PRIEMA_INF(QString& REZHIM);
	int KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON);
	int KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS);
	int KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1);
	int KONTROL_R1(QString IMYA_DIR, QString REZHIM, int POROG_KANALA, int START_KADR, int KOLICHESTVO_KADROV);
	int KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS);
	int PREOBRAZ_KADR_V_KU10(QString IMYA_VX_DIR, QString IMYA_VYX_DIR);
	int POBIT_SRAVN_KADR(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N, int PK, int PK_ET);
	int RASCHET_MASKA_DEFEKTY_BAO(QString IMYA_DIR, QString REZIM, QString GAS, double N_SIGMA, int KONTUR_STOLBEC, int KONTUR_STROKA, int PERCENTILE);
	int OBRABOTKA_SI_BAO(QString IMYA_DIR, QString GAS, QString REZIM, int AMIN, int AMAX, int PERCENTILE);
	int SRAVNIT_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MO, double SKO, int NESRAV_MERTV, int NESRAV_MO, int NESRAV_SKO);
	int VYVESTI_VCH(QString SOOBSHHENIE);
	int KONTROL_INF_KADRA(int KADR_NACH, int KADR_KON, QVariantList TIP_INF1, QVariantList ETALON1, int CHBN);
	int SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM);
	int PREOBRAZ_KIA_BAO_V_KU10(QString IMYA_VX_FAIL, QString REZHIM, QString IMYA_VYX_DIR);
	int POSTR_SPEKTR_SI_BAO(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS);
	int SRAVN_SPEKTR_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MIN_CHAST, double MAX_CHAST, double OTL);
	int POSTR_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS, int N_KADR_SERIYA);
	int SRAVN_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA);
	int SRAVN_SPEKTR_SI_BAO_ETALON2(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA);
	int KONTROL_MCHI(QString BV, QString REZHIM, QVariantList NOM_PAR1_ZNACH1);
	int KONTROL_MASSIVA_VCH(QString BV_NACH, QString BV_KON, QString IMYA_MASSIVA, QVariantList NOM1_ZNACH1, int& TIP_OSHIBKI);
	int KONTROL_MASSIVA_UFK_VCH(QString IMYA_MASSIVA, QString BV, QVariantList NOM1_ZNACH1);
	int PODKLYUCHIT_MKI();
	int OTKLYUCHIT_MKI();
	int UST_REZH_KADR_MKI(QString REZHIM);
	int SNYAT_REZH_KADR_MKI();
	int NACHAT_PRIEM_MKPRM(int N, QString IMYA_PAPKI);
	int SOBYTIYA_KB_VCH(QString BV, QString VID);
	int ZAPROS_PRINYATYX_MD_CBK(QString TBV_NACH, QString TBV_KON);
	int CIKLOGRAMMA_VCH_KONTROL(QString IMYA, QString SHAGI);
	int CIKLOGRAMMA_VCH_STOP();
	int CIKLOGRAMMA_VCH_OPROS();
	int CIKLOGRAMMA_VCH_SHAGI_OPROS(QString SHAGI);
	int CIKLOGRAMMA_VCH_BLOK_OPROS(QString BLOK);
	void setDefaultPath(const QString& path);
	void stopSendFrameInf();
	void kpiSended();
	bool connect_to_monitor();
	void infToFile(QString str, bool with_time_mark);
	QString time_stamp();
	void imitInfUpdate(QVariantList new_inf, int type);
	int get_CHBN();
	////////////////////////////////////
	QVariantList Modules();
	int prop_RECEIVE_MKI_FRAMES_COUNT();
	int CHBN();
};

class RPC_comappFrame_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_comappFrame_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("comappFrame_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_comappFrame_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_comappFrame_SLOT_Object> get_comappFrame_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_comappFrame_SLOT_Object> rpc_obj;

};

class RPC_comappFrame_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_comappFrame_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("comappFrame_signal_obj");
	}
public slots:
	void read_data();
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void toFrameLog(QString str);
	void timeStamp(QString& tim_str);
	void dataFromFrame(QVariantList frame_data);
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void toProtocols(QString message);
	void toLogs(QString message, int msgType);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void keepAlive();
};

class RPC_comappFrame_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_comappFrame_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("comappFrame_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_comappFrame_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_comappFrame_SIGNAL_Object> rpc_obj;
};

#endif
