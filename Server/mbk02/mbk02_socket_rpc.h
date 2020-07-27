#ifndef MBK02_SOCKET_RPC_H
#define MBK02_SOCKET_RPC_H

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
class mbk02_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SIGNAL_Object();
	~mbk02_Socket_RPC_SIGNAL_Object()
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
	void toLogs(QString message);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void client_list_updated(QStringList addr_list);
	void emitRemoteCall(QString name, QVariantList args, int& res);
	void keepAlive();
	void NPKError(int code, QString msg);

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


class mbk02_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<mbk02_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class mbk02_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SIGNAL_Thread();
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
	mbk02_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class mbk02_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~mbk02_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (mbk02_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant stopWorking(QVariantList& _values);
	QVariant is_alive(QVariantList& _values);
	QVariant time_stamp(QVariantList& _values);
	QVariant toProtocol(QVariantList& _values);
	QVariant toLog(QVariantList& _values);
	QVariant changeStatusFunc(QVariantList& _values);
	QVariant TestModules(QVariantList& _values);
	QVariant SetDepModules(QVariantList& _values);
	QVariant ReconfigModules(QVariantList& _values);
	QVariant TestAllModules(QVariantList& _values);
	QVariant USTANOVIT_MOSHHNOST_KPRD(QVariantList& _values);
	QVariant PODKLYUCHIT_KPRD_VXOD(QVariantList& _values);
	QVariant IMYA_DISKA_KPRD(QVariantList& _values);
	QVariant SFORMIROVAT_LITERY_KPRD(QVariantList& _values);
	QVariant USTANOVIT_KPRD_CHASTOTA(QVariantList& _values);
	QVariant USTANOVIT_SKOROST_KPI(QVariantList& _values);
	QVariant USTANOVIT_DLINA_KPI(QVariantList& _values);
	QVariant USTANOVIT_ISKAZHENIE_KPI(QVariantList& _values);
	QVariant USTANOVIT_NORMA_KPI(QVariantList& _values);
	QVariant USTANOVIT_NKL_SINXR(QVariantList& _values);
	QVariant USTANOVIT_NKP_SINXR(QVariantList& _values);
	QVariant USTANOVIT_NVS_SINXR(QVariantList& _values);
	QVariant USTANOVIT_SCHZK_SINXR(QVariantList& _values);
	QVariant USTANOVIT_NK_KPI(QVariantList& _values);
	QVariant AVTO_SINXR(QVariantList& _values);
	QVariant USTANOVIT_PK1(QVariantList& _values);
	QVariant USTANOVIT_PK2(QVariantList& _values);
	QVariant PEREDAT_PK1(QVariantList& _values);
	QVariant PEREDAT_PK2(QVariantList& _values);
	QVariant KONTROL_KPI1(QVariantList& _values);
	QVariant KONTROL_KPI2(QVariantList& _values);
	QVariant KONTROL_NET_SCHZK(QVariantList& _values);
	QVariant KONTROL_NET_KPI(QVariantList& _values);
	QVariant KONTROL_KPI2_DINAMIKA(QVariantList& _values);
	QVariant KONTROL_RKN(QVariantList& _values);
	QVariant VYDAT_VX1_RKN(QVariantList& _values);
	QVariant VYDAT_KPRD(QVariantList& _values);
	QVariant VYDAT_KPI_NEPRER(QVariantList& _values);
	QVariant VYDAT_KPI(QVariantList& _values);
	QVariant VYDAT_KPI_TEXN(QVariantList& _values);
	QVariant KONFIG_PAUZA_KPRD(QVariantList& _values);
	QVariant MOSHHNOST_KPRD_DINAMIKA(QVariantList& _values);
	QVariant CHTENIE_PARAMETROV_KPI(QVariantList& _values);
	QVariant CHTENIE_PARAMETROV_SINXR(QVariantList& _values);
	QVariant CHTENIE_NK(QVariantList& _values);
	QVariant VKLYUCHIT_PIT_MBK02(QVariantList& _values);
	QVariant VYKLYUCHIT_PIT_MBK02(QVariantList& _values);
	QVariant VKLYUCHIT_MBK02(QVariantList& _values);
	QVariant VYKLYUCHIT_MBK02(QVariantList& _values);
	QVariant IZMERIT_TOK(QVariantList& _values);
	QVariant USTANOVIT_LITERU_MBK02(QVariantList& _values);
	QVariant USTANOVIT_LITERU_MBK02_KOD(QVariantList& _values);
	QVariant SMENIT_ANTENNU_MBK02(QVariantList& _values);
	QVariant CHTENIE_LITERY_MBK02(QVariantList& _values);
	QVariant CHTENIE_LITERY_MBK02_KOD(QVariantList& _values);
	QVariant CHTENIE_OK_MBK02(QVariantList& _values);
	QVariant START_REG_MBK02(QVariantList& _values);
	QVariant STOP_REG_MBK02(QVariantList& _values);
	QVariant STAT_MBK02(QVariantList& _values);
	QVariant SLOVO_MBK02(QVariantList& _values);
	QVariant OZHIDANIE(QVariantList& _values);
	QVariant CHTENIE_ARU_MBK02(QVariantList& _values);
	QVariant getStatus(QVariantList& _values);
	QVariant Modules(QVariantList& _values);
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

class mbk02_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<mbk02_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<mbk02_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class mbk02_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<mbk02_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class mbk02_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	mbk02_Socket_RPC_SLOT_Server_Thread();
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
	mbk02_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
