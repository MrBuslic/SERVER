#ifndef MBK07_RPC_H
#define MBK07_RPC_H
#include "socket_rpc.h"


class RPC_mbk07_SLOT_Object : public RPC_SLOT_Object
{
	Q_OBJECT
public:
	RPC_mbk07_SLOT_Object(QString _addr, int _port) : RPC_SLOT_Object(_addr, _port) {this->QObject::setObjectName("mbk07_slot_obj");}
	virtual void connect_to_server();
	////////////////////////////////////
public slots:
	bool connect_kpa();
	bool connect_gen();
	bool turn_on();
	bool turn_off();
	bool set_channel(QString chan_name);
	bool set_mode(QString mod_name, bool im, bool fm);
	bool set_psp(int n);
	bool set_brtk(bool _on);
	bool reset_decoder();
	bool set_lit(double n);
	bool send_command(QString device_name, QString command_name, bool _on);
	void error_Slot(QAbstractSocket::SocketError socketError);
	////////////////////////////////////
};

class RPC_mbk07_SLOT_Thread : public RPC_SLOT_Thread
{
	Q_OBJECT
public:
	RPC_mbk07_SLOT_Thread() : RPC_SLOT_Thread() {this->QObject::setObjectName("mbk07_slot_thr");}
	void run();
	SLOT_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SLOT_Object, RPC_mbk07_SLOT_Object>(rpc_obj);}
	std::shared_ptr<RPC_mbk07_SLOT_Object> get_mbk07_obj() {return rpc_obj;}
private:
	std::shared_ptr<RPC_mbk07_SLOT_Object> rpc_obj;

};

class RPC_mbk07_SIGNAL_Object : public RPC_SIGNAL_Object
{
	Q_OBJECT
public:
	RPC_mbk07_SIGNAL_Object(QString _addr, int _port) : RPC_SIGNAL_Object(_addr, _port)
	{
		this->QObject::setObjectName("mbk07_signal_obj");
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
	void toLog(QString message, int code);
	void toProtocol(QString message);
};

class RPC_mbk07_SIGNAL_Thread : public RPC_SIGNAL_Thread
{
	Q_OBJECT
public:
	RPC_mbk07_SIGNAL_Thread() : RPC_SIGNAL_Thread() {this->QObject::setObjectName("mbk07_signal_thr");}
	void run();
	SIGNAL_OBJ_PTR get_obj() {return std::static_pointer_cast<RPC_SIGNAL_Object, RPC_mbk07_SIGNAL_Object>(rpc_obj);}
private:
	std::shared_ptr<RPC_mbk07_SIGNAL_Object> rpc_obj;
};

#endif
