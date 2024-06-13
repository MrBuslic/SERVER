#pragma once

#include <Qtnetwork/QTcpSocket>
#include <QDataStream>
#include <Qtnetwork/QTcpServer>
#include <QObject>
#include <QByteArray>
#include <QMap>
#include <QTime>
#include "SignalClass.h"
//#include <rpc_loger.h>

//typedef SignalClass SSignalClass;

class TcpServer_KPA :public QObject
{
	Q_OBJECT

public:
	explicit TcpServer_KPA(QObject *parent = nullptr);
	~TcpServer_KPA();
	int idusersocs = 0;
	void Set_Network_param(QString adrr, int port);
	
private:
	void server_start(QString adrr, int port);
	QTcpServer* server=nullptr;
	int server_status = 0;
	QMap<int, QTcpSocket *>sClients; // структурка для хранения сокетов
	quint16 nextBlockSize;

public slots:
	void slotReadClient();
	void slotDisconnect();
	void sendToClient(/*int socket, */QByteArray str);

private slots:
	void newClient();
	
};

TcpServer_KPA& TCP_Serv();

