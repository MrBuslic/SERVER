#include "Tcp_Server.h"

#include <QObject>
#include <Qtnetwork/QTcpServer>
#include <Qtnetwork/QTcpSocket>
#include <QHostAddress>


//конструктор
TcpServer_KPA::TcpServer_KPA(QObject *parent) : QObject(parent)
{

}

TcpServer_KPA& TCP_Serv()
{
	static TcpServer_KPA L;
	return L;
}

void TcpServer_KPA::Set_Network_param(QString adrr, int port)
{
	server_start(adrr, port);
	qDebug() << "adrr=" << adrr;
	qDebug() << "port=" << port;
}

TcpServer_KPA::~TcpServer_KPA()
{
	if (sClients.size()>0)
		sClients[1]->deleteLater();
	server->deleteLater();
}

void TcpServer_KPA::server_start(QString adrr, int port)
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
			SRPCSignalClass::Instance().toLog(QString("TCP_Server_Message: TCP сервер запущен. Порт: ")+QString::number(port));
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
			SRPCSignalClass::Instance().toLog(QString("TCP_Server_Message: TCP сервер запущен. Порт: ") + QString::number(port)+"Адрес: "+ QString(QHostAddress::AnyIPv4));
		}
	}
	connect(server, SIGNAL(newConnection()), this, SLOT(newClient()));
}

void TcpServer_KPA::newClient()
{
	if (server_status == 1)
	{
		SRPCSignalClass::Instance().toLog(QString("TCP_Server_Message: Подключен новый клиент"));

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
		SRPCSignalClass::Instance().toLog("TCP_Server_Message: "+strMessage);

		//sendToClient(SClients[idusersocs], "Server Responce: Connected");
	}
}

void TcpServer_KPA::slotReadClient()
{
	QTcpSocket* clientSocket = (QTcpSocket*)sender(); //определяем сокет отправитель посылки
	int idusersocs = clientSocket->socketDescriptor(); //номер сокета
	QDataStream in(sClients[idusersocs]);//создание потока
										 // in.setVersion(QDataStream::Qt_5_10);
										 //цикл ожидания окончания пакета, если он дошел не полностью
	for (;;)
	{
		if (!nextBlockSize)
		{
			if (sClients[idusersocs]->bytesAvailable()<sizeof(quint16))
			{
				break;
			}
			in >> nextBlockSize;

		}
		if (sClients[idusersocs]->bytesAvailable()<nextBlockSize)
		{
			break;
		}
		QString number_socket = QString::number(idusersocs);//перевод номера сокета в стринг
		QTime time;
		QByteArray str;
		in >> time >> str; //получение из потока данных и времени получения
		QString msg = QString("Сервер получил данные от сокета %1 : %2")
			.arg(number_socket)
			.arg(QString(str));
		
		SRPCSignalClass::Instance().toLog("TCP_Server_Message: " + msg);

		nextBlockSize = 0;//следующий размер блока неизвестен
	}
}
//метод отправки квитанций и данных клиенту
void TcpServer_KPA::sendToClient(/*int socket, */QByteArray str)
{
	if(idusersocs==0)
	{
		SRPCSignalClass::Instance().toLog(QString("TCP_Server_Message: Отсутствуют TCP клиенты TCP сервера КПА-МЧ!"));
		return;
	}

	sClients[idusersocs]->write((str)); // отправка данных QByteArray в сокет (в клиент)
	bool res = sClients[idusersocs]->waitForBytesWritten(1000);
	QString msg;
	if (res == false)
	{
		msg = QString("Ошибка отправки данных сокету %1")
			.arg(idusersocs);
		//qDebug() << msg;
		//SRPCSignalClass::Instance().toLog("TCP_TRX_Message: " + msg);

		//return 5;
	}
	else
	{
		msg = QString("Клиенту %1 отправлено сообщение").arg(idusersocs);
	}
	//qDebug()<< msg;
	SRPCSignalClass::Instance().toLog("TCP_Server_Message: " + msg);
	//return 1;
}

void TcpServer_KPA::slotDisconnect()
{
	SRPCSignalClass::Instance().toLog("TCP_Server_Message: Клиент#"+QString::number(idusersocs)+" отключился от сервера");
	qDebug() << "SOCKETS =" << sClients.size();
	sClients[idusersocs]->deleteLater();
	sClients.clear();
	idusersocs = 0;
}