#ifndef MONITOR_SOCKET_RPC_H
#define MONITOR_SOCKET_RPC_H

#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>
#include "mon_application.h"

#include <QWidget>
#include <QTextEdit>
#include <QWaitCondition>

#include "rpc_loger.h"
#include "socket_rpc.h"
class monitor_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SIGNAL_Object();
	~monitor_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MonAppl* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
	void toLogList(QVariantList message_list);
	void toProtocolList(QVariantList message_list);
	void NPKError(int code, QString msg);
	void TpoDataError(QString msg);
	void keepClientAlive(int& code);
	void KSFound(int KS, int chan, QVariantList data, int os);
	void OnboardTimeTick(int tickId, QDateTime utcStamp);
	void newPUPS(int pups);
	void newBAOData(QString name, int com_code);
	void BvStateChanged(int state);
	void tmChanged(QVariantList tm_list);

	void send_signal_slot(QByteArray* _arr);
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	void send_signal_func(QByteArray* _arr);
	QTcpSocket* rpc_socket;
	QMutex signal_mutex;
	MonAppl* app;
	static int obj_num;
	static int call_number;
	QMap<QString, std::shared_ptr<SignalData> > data_map;
};


class monitor_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MonAppl* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MonAppl* app;
	QList<std::shared_ptr<monitor_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class monitor_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SIGNAL_Thread();
	void set_app(MonAppl* _app)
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
	monitor_Socket_RPC_SIGNAL_Server* rpc_srv;
	MonAppl* app;
	QString conn_ip;
	int conn_port;
};

class monitor_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SLOT_Object(MonAppl* _app, int socketDescriptor);
	~monitor_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (monitor_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant getPanelNames(QVariantList& _values);
	QVariant getLastError(QVariantList& _values);
	QVariant checkAlive(QVariantList& _values);
	QVariant setupOKsWatcher(QVariantList& _values);
	QVariant setupTPOWatcher(QVariantList& _values);
	QVariant getMArray_MBK04(QVariantList& _values);
	QVariant getMArray_MBK04_Full(QVariantList& _values);
	QVariant getMArray_MKO(QVariantList& _values);
	QVariant getOKs_MKO(QVariantList& _values);
	QVariant getOKRawWord(QVariantList& _values);
	QVariant reconfigOKsWatcher(QVariantList& _values);
	QVariant reconfigMCAOkNPK(QVariantList& _values);
	QVariant configMCANPK(QVariantList& _values);
	QVariant setupMkoXChgWatch(QVariantList& _values);
	QVariant getMkoXChgMatchedMessages(QVariantList& _values);
	QVariant terminateMkoXChgWatch(QVariantList& _values);
	QVariant getXChgState(QVariantList& _values);
	QVariant timeStamp(QVariantList& _values);
	QVariant getTBV(QVariantList& _values);
	QVariant getUTC(QVariantList& _values);
	QVariant getCBKConfig(QVariantList& _values);
	QVariant set_awaited_ks(QVariantList& _values);
	QVariant clear_awaited_ks(QVariantList& _values);
	QVariant set_spobu_timer_active(QVariantList& _values);
	QVariant resetOnboardTimeTracker(QVariantList& _values);
	QVariant startCyclogram(QVariantList& _values);
	QVariant stopCyclogram(QVariantList& _values);
	QVariant isRunningCyclogram(QVariantList& _values);
	QVariant getCyclogramResult(QVariantList& _values);
	QVariant getCyclogramStepsState(QVariantList& _values);
	QVariant getCyclogramDeviceState(QVariantList& _values);
	QVariant reset_monitor(QVariantList& _values);
	QVariant setBAOFlags(QVariantList& _values);
	QVariant setBAOType(QVariantList& _values);
	QVariant TBV(QVariantList& _values);
	QVariant UTC(QVariantList& _values);
	QVariant CBK_CONF(QVariantList& _values);
public slots:
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	OPERATORS_MAP operators_map;
	QTcpSocket* rpc_socket;
	MonAppl* app;
	bool with_return;
	static int obj_num;
};

class monitor_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SLOT_Thread(MonAppl* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<monitor_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<monitor_Socket_RPC_SLOT_Object> rpc_obj;
	MonAppl* app;
	int socketDescriptor;
	static int obj_num;
};

class monitor_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MonAppl* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MonAppl* app;
	QList<std::shared_ptr<monitor_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class monitor_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	monitor_Socket_RPC_SLOT_Server_Thread();
	void set_app(MonAppl* _app)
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
	monitor_Socket_RPC_SLOT_Server* rpc_srv;
	MonAppl* app;
	QString conn_ip;
	int conn_port;

};
#endif
