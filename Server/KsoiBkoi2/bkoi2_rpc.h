#ifndef BKOI2_RPC_H
#define BKOI2_RPC_H
#include "socket_rpc.h"


class RPC_bkoi2_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_bkoi2_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("bkoi2_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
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
	int ZAGRUZKA_VYDACHA_BKOI(QString IMYA, QString REZHIM, QString VYX_NAPR);
	int ZAGRUZKA_VYDACHA_BKOI_PARAL(QString IMYA_SHPK, QString IMYA_UPK, QString VYX_NAPR_SHPK, QString VYX_NAPR_UPK);
	int ZAPUSK_VYDACHA_BKOI();
	int SBROS_VYDACHA_BKOI();
	int VKL_PIT_BKOI(QString NAPR);
	int VKL_PIT_POMEXA_BKOI();
	int VYKL_PIT_POMEXA_BKOI();
	int VYKL_PIT_BKOI();
	int VKL_PIT_SERVIS();
	int VYKL_PIT_SERVIS();
	int TOK_BKOI();
	int TOK_SERVIS();
	int ZAPIS_KADR_USU(QString RAZR, QString IMYA);
	int VYGRUZKA_PRIYOM_USU(QString REZHIM, QString IMYA);
	int ZAPUSK_PRIYOM_USU(int KOD, QString RAZR, int GLUB);
	int PREOBRAZ_KADR_V_KU10_USU(QString IMYA_VX_DIR, QString IMYA_VYX_DIR);
	int POBIT_SRAVN_KADR_USU(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N);
	int KONTROL_SI_SPO_BO(QString REZHIM, QString IMYA_DIR, QVariantList ETALON1);
	int SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM);
	int POBIT_SRAVN_FAJLY(QString IMYA_FAJLA1, QString IMYA_FAJLA2);
	void setDefaultPath(const QString& path);
	void getStatus();
	////////////////////////////////////
	QVariantList Modules();
	double BKOI_U();
	double BKOI_I();
	double SERVICE_U();
	double SERVICE_I();
};

class RPC_bkoi2_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_bkoi2_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("bkoi2_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_bkoi2_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_bkoi2_SLOT_Object> get_bkoi2_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_bkoi2_SLOT_Object> rpc_obj;

};

class RPC_bkoi2_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_bkoi2_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("bkoi2_signal_obj");
		connect(this, SIGNAL(connect_signal(QString, bool)), this, SLOT(send_connect(QString, bool)), Qt::BlockingQueuedConnection); 
	}
	virtual void connect_to_server();
public slots:
	void read_data();
	void send_connect(QString signal_name, bool _connect);
protected:
	void connectNotify(const QMetaMethod & signal);
	void disconnectNotify(const QMetaMethod & signal);
signals:
	void connect_signal(QString signal_name, bool _connect);
	void SelfTestStart(QString msg);
	void SelfTestComplete(QString msg);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message, int msgType);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList& args, int& res);
	void changeSPStatus(QString state);
};

class RPC_bkoi2_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_bkoi2_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("bkoi2_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_bkoi2_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_bkoi2_SIGNAL_Object> rpc_obj;
};

#endif
