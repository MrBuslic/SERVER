#pragma once

#ifndef TCP_TRX_H
#define TCP_TRX_H

#include <Qtnetwork/QTcpSocket>
#include <QDataStream>
#include <Qtnetwork/QTcpServer>
#include <QObject>
#include <QByteArray>
#include <QMap>
#include <QTime>
#include <HWModule.h>
//#include <rpc_loger.h>

//typedef SignalClass SSignalClass;

class Tcp_TRX :public QObject
{
	Q_OBJECT

public:
	explicit Tcp_TRX(QObject *parent = nullptr);
	~Tcp_TRX();
	int idusersocs = 0;
	void Set_Network_param(QString adrr, int port);
	QByteArray ANSWER;

private:
	void server_start(QString adrr, int port);
	QTcpServer* server=nullptr;
	int server_status = 0;
	QMap<int, QTcpSocket *>sClients; // структурка для хранения сокетов
	quint16 nextBlockSize;

	friend class KPRDModule;

public slots:
	void slotReadClient();
	void slotDisconnect();
	void sendToClient(/*int socket, */QByteArray str);

private slots:
	void newClient();
	

signals:

	void s_answer();

};

Tcp_TRX& TCP_Serv();

#endif // TCP_TRX_H
