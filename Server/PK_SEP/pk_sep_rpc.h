#ifndef PK_SEP_RPC_H
#define PK_SEP_RPC_H
#include "socket_rpc.h"


class RPC_pk_sep_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_pk_sep_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("pk_sep_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
	void stopWorking();
	bool is_alive();
	QString time_stamp();
	void toProtocol(QString message);
	void toLog(QString message);
	void changeStatusFunc(QString key, QString status);
	bool connect_to_monitor();
	int PODKLYUCHIT_PK_SEP();
	int OTKLYUCHIT_PK_SEP();
	int PODAT_PIT_SHA1140();
	int SNYAT_PIT_SHA1140();
	int IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE);
	int CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA);
	void newSEPdata(QString sep_string);
	////////////////////////////////////
	int SEP_P();
	int SEP_I();
	int SEP_U();
};

class RPC_pk_sep_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_pk_sep_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("pk_sep_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_pk_sep_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_pk_sep_SLOT_Object> get_pk_sep_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_pk_sep_SLOT_Object> rpc_obj;

};

class RPC_pk_sep_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_pk_sep_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("pk_sep_signal_obj");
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
	void timeStamp(QString& tim_str);
	void QueryOption(QString message, int& accepted);
	void toProtocols(QString message);
	void toLogs(QString message, int msgType);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList args, int& res);
	void keepAlive();
	void changeSPStatus(QString state);
};

class RPC_pk_sep_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_pk_sep_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("pk_sep_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_pk_sep_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_pk_sep_SIGNAL_Object> rpc_obj;
};

#endif
