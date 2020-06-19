#ifndef KPA_MCH2_SOCKET_RPC_H
#define KPA_MCH2_SOCKET_RPC_H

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
class kpa_mch2_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SIGNAL_Object();
	~kpa_mch2_Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MApplication* _app);

	void set_socket(QTcpSocket* _rpc_socket);
signals:
	void send_signal(QByteArray* _arr);
public slots:
	void timeStamp(QString& tim_str);
		void QueryOption(QString message, int& accepted);
		void toProtocols(QString message);
		void toLogs(QString message);
		void toLogsList(QVariantList message_list);
		void changeStatus(QString key, QString status, QString time);
		void emitAskReconnect(QString service_name, int& return_code);
		void emitRemoteCall(QString name, QVariantList& args, int& res);
		void keepAlive();
		void newPI8datas(QVariant new_data);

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


class kpa_mch2_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<kpa_mch2_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class kpa_mch2_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SIGNAL_Thread();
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
	kpa_mch2_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class kpa_mch2_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~kpa_mch2_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (kpa_mch2_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant stopWorking(QVariantList& _values);
	QVariant is_alive(QVariantList& _values);
	QVariant time_stamp(QVariantList& _values);
	QVariant toProtocol(QVariantList& _values);
	QVariant toLog(QVariantList& _values);
	QVariant changeStatusFunc(QVariantList& _values);
	QVariant connect_to_monitor(QVariantList& _values);
	QVariant proceedPI8data(QVariantList& _values);
	QVariant PODKLYUCHIT_PK_MT(QVariantList& _values);
	QVariant OTKLYUCHIT_PK_MT(QVariantList& _values);
	QVariant USTANOVIT_REZHIMY_IMSS_PR(QVariantList& _values);
	QVariant USTANOVIT_REZHIMY_IMSS_OSB(QVariantList& _values);
	QVariant USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList& _values);
	QVariant OTKLYUCHIT_IMSS(QVariantList& _values);
	QVariant OTKLYUCHIT_PEVM_PK_MT(QVariantList& _values);
	QVariant USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList& _values);
	QVariant ZAGRUZIT_DANNYE_KANALOV(QVariantList& _values);
	QVariant ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList& _values);
	QVariant OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList& _values);
	QVariant POLUCHIT_SOST_PK_MT(QVariantList& _values);
	QVariant USTANOVIT_DLINU_TESTA(QVariantList& _values);
	QVariant USTANOVIT_TIP_IDCK(QVariantList& _values);
	QVariant USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList& _values);
	QVariant USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList& _values);
	QVariant VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList& _values);
	QVariant VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList& _values);
	QVariant POLUCHIT_DANNYE_PI8(QVariantList& _values);
	QVariant OSTANOVIT_PRIYOM_DANNYX_PI8(QVariantList& _values);
	QVariant SBROSIT_BUFER_DANNYX_PI8(QVariantList& _values);
	QVariant USTANOVIT_CHASTOTU_BPR(QVariantList& _values);
	QVariant PODKLYUCHIT_IKNS(QVariantList& _values);
	QVariant OTKLYUCHIT_IKNS(QVariantList& _values);
	QVariant NACHAT_RABOTU_IKNS(QVariantList& _values);
	QVariant ZAVERSHIT_RABOTU_IKNS(QVariantList& _values);
	QVariant ZAGRUZIT_SCENARIJ_IKNS(QVariantList& _values);
	QVariant NACHAT_SEANS_IKNS(QVariantList& _values);
	QVariant ZAVERSHIT_SEANS_IKNS(QVariantList& _values);
	QVariant KONTROL_VYP_SCENARIYA_IKNS(QVariantList& _values);
	QVariant VYPOLNIT_SCENARIJ_IKNS(QVariantList& _values);
	QVariant PEREDAT_MASSIV_MDI(QVariantList& _values);
	QVariant PEREDAT_MASSIV_MKI(QVariantList& _values);
	QVariant PEREDAT_IOK_BALOI(QVariantList& _values);
	QVariant KONTROL_BALOI_ZAVERSHEN(QVariantList& _values);
	QVariant PEREDAT_MASSIV_KPI(QVariantList& _values);
	QVariant PODKLYUCHIT_PRIBOR(QVariantList& _values);
	QVariant OTKLYUCHIT_PRIBOR(QVariantList& _values);
	QVariant DOBAVIT_PRIBOR(QVariantList& _values);
	QVariant UDALIT_PRIBOR(QVariantList& _values);
	QVariant ZAGRUZIT_KOMANDU(QVariantList& _values);
	QVariant POLUCHIT_SOOBSHHENIE(QVariantList& _values);
	QVariant USTANOVIT_MARKER(QVariantList& _values);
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

class kpa_mch2_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<kpa_mch2_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<kpa_mch2_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class kpa_mch2_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<kpa_mch2_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class kpa_mch2_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	kpa_mch2_Socket_RPC_SLOT_Server_Thread();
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
	kpa_mch2_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
