#ifndef KPA_MCH1_SOCKET_RPC_H
#define KPA_MCH1_SOCKET_RPC_H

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
class kpa_mch1_Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SIGNAL_Object();
	~kpa_mch1_Socket_RPC_SIGNAL_Object()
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
	void toLogs(QString message, int msgType);
	void toLogsList(QVariantList message_list);
	void changeStatus(QString key, QString status, QString time);
	void emitAskReconnect(QString service_name, int& return_code);
	void emitRemoteCall(QString name, QVariantList args, int& res);
	void keepAlive();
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
	static int call_number;
	QMap<QString, std::shared_ptr<SignalData> > data_map;
};


class kpa_mch1_Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MApplication* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MApplication* app;
	QList<std::shared_ptr<kpa_mch1_Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class kpa_mch1_Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SIGNAL_Thread();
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
	kpa_mch1_Socket_RPC_SIGNAL_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;
};

class kpa_mch1_Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SLOT_Object(MApplication* _app, int socketDescriptor);
	~kpa_mch1_Socket_RPC_SLOT_Object()
	{
	}
	typedef QVariant (kpa_mch1_Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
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
	QVariant PODKLYUCHIT_PK_SEP(QVariantList& _values);
	QVariant OTKLYUCHIT_PK_SEP(QVariantList& _values);
	QVariant PODAT_PIT_SHA1140(QVariantList& _values);
	QVariant SNYAT_PIT_SHA1140(QVariantList& _values);
	QVariant IZMENIT_PARAMETRY_IP(QVariantList& _values);
	QVariant CHTENIE_PARAMETROV_PK_SEP(QVariantList& _values);
	QVariant PODKLYUCHIT_IBKUPI(QVariantList& _values);
	QVariant OTKLYUCHIT_IBKUPI(QVariantList& _values);
	QVariant PRIVESTI_IBKUPI_V_ISX(QVariantList& _values);
	QVariant PODKLYUCHIT_MKO_IBKUPI(QVariantList& _values);
	QVariant OTKLYUCHIT_MKO_IBKUPI(QVariantList& _values);
	QVariant USTANOVIT_LINIYA_MKO(QVariantList& _values);
	QVariant ZAPIS_AB_TPO(QVariantList& _values);
	QVariant CHTENIE_AB_TPO(QVariantList& _values);
	QVariant VYDAT_OU_TPO(QVariantList& _values);
	QVariant VYDAT_KU_S(QVariantList& _values);
	QVariant NACHAT_VYDACHU_SEK_METOK(QVariantList& _values);
	QVariant OSTANOVIT_VYDACHU_SEK_METOK(QVariantList& _values);
	QVariant VYDAT_DIR(QVariantList& _values);
	QVariant ZHDAT_SOOBSHHENIE_CBK(QVariantList& _values);
	QVariant RAZRESHIT_PRERYV(QVariantList& _values);
	QVariant ZAGRUZIT_DANNYE_PI8(QVariantList& _values);
	QVariant NACHAT_PEREDACHU_PI8(QVariantList& _values);
	QVariant OSTANOVIT_PEREDACHU_PI8(QVariantList& _values);
	QVariant KONTROL_OK(QVariantList& _values);
	QVariant KONTROL_OKK(QVariantList& _values);
	QVariant CHTENIE_OK(QVariantList& _values);
	QVariant CHTENIE_OKK(QVariantList& _values);
	QVariant KONTROL_TEMP(QVariantList& _values);
	QVariant CHTENIE_TEMP(QVariantList& _values);
	QVariant PUSK_NARABOTKI(QVariantList& _values);
	QVariant PUSK(QVariantList& _values);
	QVariant PUSK_TAJMER(QVariantList& _values);
	QVariant OSTANOV(QVariantList& _values);
	QVariant OSTANOV_NARABOTKI(QVariantList& _values);
	QVariant OZHIDANIE(QVariantList& _values);
	QVariant OBNULENIE_SCHETCHIKA(QVariantList& _values);
	QVariant CHTENIE_SCHETCHIKA(QVariantList& _values);
	QVariant newSEPdata(QVariantList& _values);
	QVariant MKO_buf(QVariantList& _values);
	QVariant prop_OS(QVariantList& _values);
	QVariant IBEP_P(QVariantList& _values);
	QVariant SEP_P(QVariantList& _values);
	QVariant SEP_I(QVariantList& _values);
	QVariant SEP_U(QVariantList& _values);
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

class kpa_mch1_Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SLOT_Thread(MApplication* _app, int _socketDescriptor);
	void run();
	std::shared_ptr<kpa_mch1_Socket_RPC_SLOT_Object> get_obj(){ return rpc_obj; }
private:
	std::shared_ptr<kpa_mch1_Socket_RPC_SLOT_Object> rpc_obj;
	MApplication* app;
	int socketDescriptor;
	static int obj_num;
};

class kpa_mch1_Socket_RPC_SLOT_Server : public QTcpServer
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port, MApplication* _app);
protected:
	void incomingConnection(qintptr socketDescriptor) Q_DECL_OVERRIDE;
private:
	MApplication* app;
	QList<std::shared_ptr<kpa_mch1_Socket_RPC_SLOT_Thread> > rpc_objects;
};

class kpa_mch1_Socket_RPC_SLOT_Server_Thread : public QThread
{
	Q_OBJECT
public:
	kpa_mch1_Socket_RPC_SLOT_Server_Thread();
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
	kpa_mch1_Socket_RPC_SLOT_Server* rpc_srv;
	MApplication* app;
	QString conn_ip;
	int conn_port;

};
#endif
