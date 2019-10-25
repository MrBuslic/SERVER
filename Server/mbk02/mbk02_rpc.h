#ifndef MBK02_RPC_H
#define MBK02_RPC_H
#include "socket_rpc.h"


class RPC_mbk02_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_mbk02_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("mbk02_slot_obj");}
	////////////////////////////////////
public slots:
	void stopWorking();
	bool is_alive();
	QString time_stamp();
	void toProtocol(QString message);
	void toLog(QString message);
	void changeStatusFunc(QString key, QString status);
	void TestModules(QVariantList modules);
	void SetDepModules(QVariantList modules);
	void ReconfigModules(QVariantList modules);
	void TestAllModules();
	int USTANOVIT_MOSHHNOST_KPRD(int MOSHH);
	int PODKLYUCHIT_KPRD_VXOD(QString ANT);
	int IMYA_DISKA_KPRD(QString IMYA_DISKA);
	int SFORMIROVAT_LITERY_KPRD(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1);
	int USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA);
	int USTANOVIT_SKOROST_KPI(QString SK);
	int USTANOVIT_DLINA_KPI(QString D);
	int USTANOVIT_ISKAZHENIE_KPI(int NR);
	int USTANOVIT_NORMA_KPI();
	int USTANOVIT_NKL_SINXR(int NKL);
	int USTANOVIT_NKP_SINXR(int NKP);
	int USTANOVIT_NVS_SINXR(int NVS);
	int USTANOVIT_SCHZK_SINXR(int S1, int S2, int S3, int S4, int S5);
	int USTANOVIT_NK_KPI(int NK);
	int AVTO_SINXR(QString PK, int K);
	int USTANOVIT_PK1();
	int USTANOVIT_PK2(int K);
	int PEREDAT_PK1();
	int PEREDAT_PK2();
	int KONTROL_KPI1(int KPI, int SI);
	int KONTROL_KPI2(QString VS, int SLOVO);
	int KONTROL_NET_SCHZK(QString PR, QString SOB);
	int KONTROL_NET_KPI(QString KPI, QString SOB);
	int KONTROL_KPI2_DINAMIKA(QString NAPR, QString VS, int SLOVO);
	int KONTROL_RKN(QString IMYA, QString PR);
	int VYDAT_VX1_RKN(QString IMYA, int NK, QString PR_VNUTR);
	int VYDAT_KPRD(QString ZNACH);
	int VYDAT_KPI_NEPRER(int S1, int Tv);
	int VYDAT_KPI(int p1, int p2, int p3, int p4);
	int VYDAT_KPI_TEXN(int CHISLO, int Tz, QString SIMV, int Tv);
	int KONFIG_KPI_PAUZA(int CHISLO);
	int MOSHHNOST_KPRD_DINAMIKA(QString NAPR, QString SIMVOL);
	int CHTENIE_PARAMETROV_KPI(QVariantList& IMYA);
	int CHTENIE_PARAMETROV_SINXR(QVariantList& IMYA);
	int CHTENIE_NK(int& IMYA);
	int VKLYUCHIT_PIT_MBK02();
	int VYKLYUCHIT_PIT_MBK02();
	int VKLYUCHIT_MBK02(int NOMER, QString LIN);
	int VYKLYUCHIT_MBK02(QString LIN);
	int IZMERIT_TOK(double& TOK);
	int USTANOVIT_LITERU_MBK02(int NOM, QString LIN);
	int USTANOVIT_LITERU_MBK02_KOD(int KOD, QString LIN);
	int SMENIT_ANTENNU_MBK02();
	int CHTENIE_LITERY_MBK02(int& NOM, QString LIN);
	int CHTENIE_LITERY_MBK02_KOD(int& KOD, QString LIN);
	int CHTENIE_OK_MBK02(int& OK, QString LIN);
	int START_REG_MBK02();
	int STOP_REG_MBK02();
	int STAT_MBK02(int& NULI, int& EDINICY);
	int SLOVO_MBK02(QString& SLOVO);
	int OZHIDANIE(int VREMYA);
	int CHTENIE_ARU_MBK02(QVariantList& ARU);
	void getStatus();
	////////////////////////////////////
	QVariantList Modules();
};

class RPC_mbk02_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_mbk02_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("mbk02_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_mbk02_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_mbk02_SLOT_Object> get_mbk02_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_mbk02_SLOT_Object> rpc_obj;

};

class RPC_mbk02_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_mbk02_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("mbk02_signal_obj");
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
	void timeStamp(QString& tim_str);
	void dataReady();
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void client_list_updated(QStringList addr_list);
	void emitRemoteCall(QString name, QVariantList args, int& res);
	void keepAlive();
	void NPKError(int code, QString msg);
};

class RPC_mbk02_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_mbk02_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("mbk02_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_mbk02_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_mbk02_SIGNAL_Object> rpc_obj;
};

#endif
