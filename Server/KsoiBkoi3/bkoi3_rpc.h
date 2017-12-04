#ifndef BKOI3_RPC_H
#define BKOI3_RPC_H
#include "socket_rpc.h"


class RPC_bkoi3_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_bkoi3_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("bkoi3_slot_obj");}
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
	int PLIS_Action(QString _action, int NOMER_PLIS, QString PUT);
	int SVERKA_PLIS(int NOMER_PROGR, QString TIP_PLIS, int NOMER_PLIS, QString PUT);
	int OBNAR_PLIS(int NOMER_PROGR, QString TIP_PLIS, int NOMER_PLIS, QString PUT);
	int PROGR_PLIS(int NOMER_PROGR, QString TIP_PLIS, int NOMER_PLIS, QString PUT);
	void getStatus();
	////////////////////////////////////
	QVariantList Modules();
};

class RPC_bkoi3_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_bkoi3_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("bkoi3_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_bkoi3_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_bkoi3_SLOT_Object> get_bkoi3_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_bkoi3_SLOT_Object> rpc_obj;

};

class RPC_bkoi3_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_bkoi3_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("bkoi3_signal_obj");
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
};

class RPC_bkoi3_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_bkoi3_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("bkoi3_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_bkoi3_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_bkoi3_SIGNAL_Object> rpc_obj;
};

#endif
