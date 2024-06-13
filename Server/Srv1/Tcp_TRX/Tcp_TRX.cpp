#include "Tcp_TRX.h"

#include <QObject>
#include <Qtnetwork/QTcpServer>
#include <Qtnetwork/QTcpSocket>
#include <QHostAddress>


//конструктор
Tcp_TRX::Tcp_TRX(QObject *parent) : QObject(parent)
{

}

Tcp_TRX& TCP_Serv()
{
	static Tcp_TRX L;
	return L;
}

void Tcp_TRX::Set_Network_param(QString adrr, int port)
{
	server_start(adrr, port);
	qDebug() << "adrr=" << adrr;
	qDebug() << "port=" << port;
}

Tcp_TRX::~Tcp_TRX()
{
	if (sClients.size()>0)
		sClients[1]->deleteLater();
	server->deleteLater();
}

void Tcp_TRX::server_start(QString adrr, int port)
{
	server = new QTcpServer(this);

	if (adrr.size() != 0)
	{
		QHostAddress adress = QHostAddress(adrr);
		
		if (!server->listen(adress, port) && server_status == 0)
		{
			SRPCSignalClass::Instance().toLog(QString(QObject::tr("Невозможно запустить сервер: %1.").arg(server->errorString())));
			server->close();
			return;
		}
		else
		{
			server_status = 1;
			SRPCSignalClass::Instance().toLog(QString("TCP_TRX_Message: TCP сервер запущен. Порт: ")+QString::number(port));
		}
	}
	else
	{
		if (!server->listen(QHostAddress::Any, port) && server_status == 0)
		{
			SRPCSignalClass::Instance().toLog(QString(QObject::tr("Невозможно запустить сервер: %1.").arg(server->errorString())));
			server->close();
			return;
		}
		else
		{
			server_status = 1;
			SRPCSignalClass::Instance().toLog(QString("TCP_TRX_Message: TCP сервер запущен. Порт: ") + QString::number(port)+"Адрес: "+ QString(QHostAddress::Any));
		}
	}
	connect(server, SIGNAL(newConnection()), this, SLOT(newClient()));
}

void Tcp_TRX::newClient()
{
	if (server_status == 1)
	{
		SRPCSignalClass::Instance().toLog(QString("TCP_TRX_Message: Подключен новый клиент"));

		QTcpSocket* clientSocket = server->nextPendingConnection();
		clientSocket->waitForConnected(1000);
		QAbstractSocket::SocketState state = clientSocket->state();
		if (state == QAbstractSocket::ConnectedState)
		{
			//qDebug()<<"Server: new socket is connected on an incoming connection request";
			SRPCSignalClass::Instance().toLog(QString("TCP_TRX_Message: Подключен новый сокет по запросу входящего соединения"));
		}
		idusersocs = clientSocket->socketDescriptor();
		sClients[idusersocs] = clientSocket;
		sClients[idusersocs]->setSocketOption(QAbstractSocket::KeepAliveOption, 1);//поддерживать сокет только при активности клиента

		connect(sClients[idusersocs], SIGNAL(readyRead()), this, SLOT(slotReadClient()));
		connect(sClients[idusersocs], SIGNAL(disconnected()), this, SLOT(slotDisconnect()));
		
		QString number_socket = QString::number(idusersocs);
		QString strMessage = "Новое соединение с клиентом #" + number_socket;
		//text_data->append(strMessage);
		//qDebug() << idusersocs;
		SRPCSignalClass::Instance().toLog("TCP_TRX_Message: "+strMessage);

		//sendToClient(SClients[idusersocs], "Server Responce: Connected");
	}
}

void Tcp_TRX::slotReadClient()
{
	QTcpSocket* clientSocket = (QTcpSocket*)sender(); //определяем сокет отправитель посылки
	int idusersocs = clientSocket->socketDescriptor(); //номер сокета

	QByteArray data = sClients[idusersocs]->readAll();

	QString number_socket = QString::number(idusersocs);//перевод номера сокета в стринг

	QString msg = QString("Сервер получил данные от сокета %1 : %2")
						.arg(number_socket).arg(QString(data));
		
	SRPCSignalClass::Instance().toLog("TCP_TRX_Message: " + msg);

	ANSWER.clear();
	ANSWER = data;
	emit s_answer();
}
//метод отправки квитанций и данных клиенту
void Tcp_TRX::sendToClient(/*int socket, */QByteArray str)
{
	if(idusersocs==0)
	{
		SRPCSignalClass::Instance().toLog(QString("TCP_TRX_Message: Отсутствуют TCP клиенты модуля TRX!"));
		return;
	}
	
	sClients[idusersocs]->write((str)); // отправка данных QByteArray в сокет (в клиент)
	bool res = sClients[idusersocs]->waitForBytesWritten(1000);
	QString msg;
	if (res == false)
	{
		msg = QString("Ошибка отправки данных сокету %1")
			.arg(idusersocs);
	}
	else
	{
			msg = QString("Клиенту %1 отправлено сообщение: %2")
				.arg(idusersocs)
				.arg(QString(str));
	}

	SRPCSignalClass::Instance().toLog("TCP_TRX_Message: " + msg);
}

void Tcp_TRX::slotDisconnect()
{
	SRPCSignalClass::Instance().toLog("TCP_TRX_Message: Клиент#"+QString::number(idusersocs)+" отключился от сервера");
	qDebug() << "SOCKETS =" << sClients.size();
	sClients[idusersocs]->deleteLater();
	sClients.clear();
	idusersocs = 0;
}