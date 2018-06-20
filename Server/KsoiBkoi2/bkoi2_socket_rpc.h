#ifndef BKOI2_SOCKET_RPC_H
#define BKOI2_SOCKET_RPC_H

#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>
#include "application.h"

#include <QWidget>
#include <QTextEdit>
#include <QWaitCondition>

#include "rpc_loger.h"
struct SignalData
{
	SignalData() : signal_needed(false) {}
	SignalData(const SignalData&) {}
	QWaitCondition cond;
	QMutex mutex;
	QVariantList signal_data;
	bool signal_needed;
};
class Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SIGNAL_Object();
	~Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MApplication* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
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

	void send_signal_slot(QByteArray* _arr);
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	void send_signal_func(QByteArray* _arr);
	QTcpSocket* rpc_socket;
	QMutex signal_mutex;
	MApplication* app;
	static int obj_num;
	QMap<QString, std::shared_ptr<SignalData> > data_map;
};


class Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	Socket_RPC_SIGNAL_Thread();
	void set_app(MApplication* _app)
	{
		app = _app;
	}
	void set_params(QString _conn_ip, int _conn_port)
	{
		conn_ip = _conn_ip;
		conn_port = _conn_port;
	}
	void run();
private:
	Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant stopWorking(QVariantList& _values);
	QVariant is_alive(QVariantList& _values);
	QVariant keepClientAlive(QVariantList& _values);
	QVariant time_stamp(QVariantList& _values);
	QVariant toProtocol(QVariantList& _values);
	QVariant toLog(QVariantList& _values);
	QVariant changeStatusFunc(QVariantList& _values);
	QVariant TestModules(QVariantList& _values);
	QVariant SetDepModules(QVariantList& _values);
	QVariant ReconfigModules(QVariantList& _values);
	QVariant TestAllModules(QVariantList& _values);
	QVariant ZAGRUZKA_VYDACHA_BKOI(QVariantList& _values);
	QVariant ZAGRUZKA_VYDACHA_BKOI_PARAL(QVariantList& _values);
	QVariant ZAPUSK_VYDACHA_BKOI(QVariantList& _values);
	QVariant SBROS_VYDACHA_BKOI(QVariantList& _values);
	QVariant VKL_PIT_BKOI(QVariantList& _values);
	QVariant VKL_PIT_POMEXA_BKOI(QVariantList& _values);
	QVariant VYKL_PIT_POMEXA_BKOI(QVariantList& _values);
	QVariant VYKL_PIT_BKOI(QVariantList& _values);
	QVariant VKL_PIT_SERVIS(QVariantList& _values);
	QVariant VYKL_PIT_SERVIS(QVariantList& _values);
	QVariant TOK_BKOI(QVariantList& _values);
	QVariant TOK_SERVIS(QVariantList& _values);
	QVariant ZAPIS_KADR_USU(QVariantList& _values);
	QVariant VYGRUZKA_PRIYOM_USU(QVariantList& _values);
	QVariant ZAPUSK_PRIYOM_USU(QVariantList& _values);
	QVariant PREOBRAZ_KADR_V_KU10_USU(QVariantList& _values);
	QVariant POBIT_SRAVN_KADR_USU(QVariantList& _values);
	QVariant POBIT_SRAVN_FAJLY_USU(QVariantList& _values);
	QVariant setDefaultPath(QVariantList& _values);
	QVariant getStatus(QVariantList& _values);
	QVariant Modules(QVariantList& _values);
	QVariant BKOI_U(QVariantList& _values);
	QVariant BKOI_I(QVariantList& _values);
	QVariant SERVICE_U(QVariantList& _values);
	QVariant SERVICE_I(QVariantList& _values);
public slots:
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	OPERATORS_MAP operators_map;
	QTcpSocket* rpc_socket;
	MApplication* app;
	bool with_return;
	static int obj_num;
};

class Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
	private:
	std::shared_ptr<Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
};

class Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<Socket_RPC_SLOT_Thread> > rpc_objects;
};

class Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Server_Thread();
	void set_app(MApplication* _app)
	{
		app = _app;
	}
	void set_params(QString _conn_ip, int _conn_port)
	{
		conn_ip = _conn_ip;
		conn_port = _conn_port;
	}
	void run();
private:
	Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
