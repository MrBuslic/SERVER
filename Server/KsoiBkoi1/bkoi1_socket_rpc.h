#ifndef BKOI1_SOCKET_RPC_H
#define BKOI1_SOCKET_RPC_H

#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>
#include "application.h"

#include <QWidget>
#include <QTextEdit>
#include <QWaitCondition>

#include "rpc_loger.h"
#include "socket_rpc.h"
class bkoi1_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SIGNAL_Object();
	~bkoi1_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MApplication* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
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

	void send_signal_slot(QByteArray* _arr);
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	void send_signal_func(QByteArray* _arr);
	QTcpSocket* rpc_socket;
	QMutex signal_mutex;
	MApplication* app;
	static int obj_num;
	static int call_number;
	QMap<QString, std::shared_ptr<SignalData> > data_map;
};


class bkoi1_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<bkoi1_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class bkoi1_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SIGNAL_Thread();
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
	bkoi1_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class bkoi1_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~bkoi1_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (bkoi1_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant setDefaultPath(QVariantList& _values);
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
	QVariant USTANOVIT_OBMEN_MKO(QVariantList& _values);
	QVariant USTANOVIT_LINIYA_MKO(QVariantList& _values);
	QVariant USTANOVIT_ISKAZHENIYA_MKO(QVariantList& _values);
	QVariant SNYAT_ISKAZHENIYA_MKO(QVariantList& _values);
	QVariant ZAPIS_AB_NEP(QVariantList& _values);
	QVariant CHTENIE_AB_NEP(QVariantList& _values);
	QVariant VYDAT_OU_NEP(QVariantList& _values);
	QVariant ZADAT_NAPRYAZHENIE(QVariantList& _values);
	QVariant ZAPIS_AB_NEP_FAJL(QVariantList& _values);
	QVariant PEREZAGRUZIT_MONITOR(QVariantList& _values);
	QVariant UST_VYX_MFSK24E(QVariantList& _values);
	QVariant IMP_KOM_MFSK24E(QVariantList& _values);
	QVariant KONTROL_SI_BAO(QVariantList& _values);
	QVariant KONTROL_BAO_DEFEKT(QVariantList& _values);
	QVariant PREOBRAZ_KADR_V_KU10_BKOI(QVariantList& _values);
	QVariant POBIT_SRAVN_KADR_BKOI(QVariantList& _values);
	QVariant KONTROL_SI_SPO_BO(QVariantList& _values);
	QVariant SRAVN_SI_BKOI(QVariantList& _values);
	QVariant POBIT_SRAVN_FAJLY_BKOI(QVariantList& _values);
	QVariant KONTROL_SP_TEST_BKOI(QVariantList& _values);
	QVariant KONTROL_SP_TEST_BKOI_FAJL(QVariantList& _values);
	QVariant KONTROL_STR_GAS(QVariantList& _values);
	QVariant REZHIM_PRIYOM_BKOI(QVariantList& _values);
	QVariant ZAPUSK_PRIYOM_BKOI(QVariantList& _values);
	QVariant VYGRUZKA_PRIYOM_BKOI(QVariantList& _values);
	QVariant RCVS_NACHAT_PRIYOM_CVS(QVariantList& _values);
	QVariant RCVS_STOP_PRIYOM_CVS(QVariantList& _values);
	QVariant RCVS_OPROS(QVariantList& _values);
	QVariant VKLYUCHIT_NI_RTRCVS(QVariantList& _values);
	QVariant VYKLYUCHIT_NI_RTRCVS(QVariantList& _values);
	QVariant ISPOLZOVAT_BI_RTRCVS(QVariantList& _values);
	QVariant VKLYUCHIT_REG_RTRCVS(QVariantList& _values);
	QVariant ISTOCHNIK_RTRCVS(QVariantList& _values);
	QVariant DOSTAVKA_RTRCVS(QVariantList& _values);
	QVariant getStatus(QVariantList& _values);
	QVariant connect_to_monitor(QVariantList& _values);
	QVariant Modules(QVariantList& _values);
	QVariant MKO_buf(QVariantList& _values);
	QVariant prop_OS(QVariantList& _values);
	QVariant prop_EXCHANGE_FLAG(QVariantList& _values);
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

class bkoi1_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<bkoi1_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<bkoi1_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class bkoi1_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<bkoi1_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class bkoi1_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	bkoi1_Socket_RPC_SLOT_Server_Thread();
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
	bkoi1_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
