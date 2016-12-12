#ifndef MBK07_SOCKET_RPC_H
#define MBK07_SOCKET_RPC_H

#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>
#include "mbk07_application.h"
#include <boost/shared_ptr.hpp>

#include <QWidget>
#include <QTextEdit>

#include "rpc_loger.h"
class Socket_RPC_SIGNAL_Object : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SIGNAL_Object();
	~Socket_RPC_SIGNAL_Object()
	{
	}
	void set_app(MBK07Appl* _app);

	void set_socket(QTcpSocket* _rpc_socket);
public:
	void send_signal(QByteArray& _arr);
	QVariantList read_signal_data();
public slots:
	void toLog(QString message, int code);
	void toProtocol(QString message);

	void sock_error(QAbstractSocket::SocketError _err);
private:
	QTcpSocket* rpc_socket;
	MBK07Appl* app;
	static int obj_num;
};


class Socket_RPC_SIGNAL_Server : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SIGNAL_Server(QString _conn_ip, int _conn_port);
	void set_app(MBK07Appl* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MBK07Appl* app;
	QList<boost::shared_ptr<Socket_RPC_SIGNAL_Object> > rpc_objects;
};

class Socket_RPC_SIGNAL_Thread : public QThread
{
	Q_OBJECT
public:
	Socket_RPC_SIGNAL_Thread();
	void set_app(MBK07Appl* _app)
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
	MBK07Appl* app;
	QString conn_ip;
	int conn_port;
};

class Socket_RPC_SLOT_Object : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Object();
	~Socket_RPC_SLOT_Object()
	{
	}
	void set_app(MBK07Appl* _app);
	void set_socket(QTcpSocket* _rpc_socket);
	typedef QVariant (Socket_RPC_SLOT_Object::*OPERATOR_EXECUTOR)(QVariantList&);
	typedef QMap<QString, OPERATOR_EXECUTOR> OPERATORS_MAP;
public:
	QVariant QuerySlots(QVariantList& _values);
	QVariant connect_kpa(QVariantList& _values);
	QVariant connect_gen(QVariantList& _values);
	QVariant turn_on(QVariantList& _values);
	QVariant turn_off(QVariantList& _values);
	QVariant set_channel(QVariantList& _values);
	QVariant set_mode(QVariantList& _values);
	QVariant set_psp(QVariantList& _values);
	QVariant set_brtk(QVariantList& _values);
	QVariant reset_decoder(QVariantList& _values);
	QVariant set_lit(QVariantList& _values);
	QVariant send_command(QVariantList& _values);
	QVariant error_Slot(QVariantList& _values);
public slots:
	void read_data();
	void sock_error(QAbstractSocket::SocketError _err);
private:
	OPERATORS_MAP operators_map;
	QTcpSocket* rpc_socket;
	MBK07Appl* app;
	bool with_return;
	static int obj_num;
};

class Socket_RPC_SLOT_Server : public QObject
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Server(QString _conn_ip, int _conn_port);
	void set_app(MBK07Appl* _app)
	{
		app = _app;
	}
public slots:
	void tcp_slot();
private:
	QTcpServer* rpc_server;
	MBK07Appl* app;
	QList<boost::shared_ptr<Socket_RPC_SLOT_Object> > rpc_objects;
};

class Socket_RPC_SLOT_Thread : public QThread
{
	Q_OBJECT
public:
	Socket_RPC_SLOT_Thread();
	void set_app(MBK07Appl* _app)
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
	MBK07Appl* app;
	QString conn_ip;
	int conn_port;

};
#endif
