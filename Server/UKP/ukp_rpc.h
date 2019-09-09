#ifndef UKP_RPC_H
#define UKP_RPC_H
#include "socket_rpc.h"


class RPC_UKP_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_UKP_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("UKP_slot_obj");}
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
	void BV_OnboardTimeSlot(int bv, QDateTime UTC);
	void init_arr_names();
	int IMITACIYA_UKP(int VKL, QString BV);
	int ZADAT_DANNYE_IMIT_UKP(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1);
	int ZADAT_DANNYE_IMIT_UKP_FAJL(QString FAJL);
	int OPROS_IMIT_UKP(int& SOST);
	int IGNOR_VREMYA_UKP();
	void getStatus();
	bool connect_to_monitor();
	////////////////////////////////////
	QVariantList Modules();
	QVariantList Ab_Imitators();
};

class RPC_UKP_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_UKP_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("UKP_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_UKP_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_UKP_SLOT_Object> get_UKP_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_UKP_SLOT_Object> rpc_obj;

};

class RPC_UKP_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_UKP_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("UKP_signal_obj");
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
	void AbImitatorsListUpdate(QVariantList ab_list);
	void hasNewTdData(QVariantList data);
};

class RPC_UKP_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_UKP_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("UKP_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_UKP_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_UKP_SIGNAL_Object> rpc_obj;
};

#endif
