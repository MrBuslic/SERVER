// ksusrack.cpp - реализация функций класса KsusRack

#include "ksusrack.h"

#include <QtCore>


KsusRack::KsusRack(const QString &name, const QString &ip, quint16 port, QObject *parent) :
	QTcpSocket(parent),
	ip_(ip),
	port_(port)
{
	this->setObjectName(name);

	qRegisterMetaType<KsusRackError>("KsusRackError");

	connect(this, SIGNAL(connected()), this, SLOT(connectionEstablished()));
	connect(this, SIGNAL(error(QAbstractSocket::SocketError)), this, SLOT(connectionError(KsusRackError)));
	connect(this, SIGNAL(disconnected()), this, SLOT(connectionTerminated()));
	connect(this, SIGNAL(readyRead()), this, SLOT(receive()));

	connection_events_[0] = CreateEvent(NULL, TRUE, FALSE, NULL);
	connection_events_[1] = CreateEvent(NULL, TRUE, FALSE, NULL);
	disconnection_event_ = CreateEvent(NULL, TRUE, FALSE, NULL);
	ready_read_event_ = CreateEvent(NULL, TRUE, FALSE, NULL);
}

KsusRack::~KsusRack()
{
	if(state() == QAbstractSocket::ConnectedState)
		disconnectFromRack();
	CloseHandle(connection_events_[0]);
	CloseHandle(connection_events_[1]);
	CloseHandle(disconnection_event_);
	CloseHandle(ready_read_event_);
}

int KsusRack::connectToRack()
{
	if(state() == QAbstractSocket::ConnectedState) {
		message_list_.append(QString("Соединение с %1 уже установлено").arg(objectName()));
		return SUCCESS;
	}

	// Сброс флага ошибки подключения
	ResetEvent(connection_events_[1]);
	connectToHost(ip_, port_);

	QTime connection_time;
	connection_time.start();

	DWORD result = MsgWaitForMultipleObjects(2, connection_events_, FALSE, INFINITE, QS_ALLEVENTS);
	while(result == 2)
	{	
		QCoreApplication::processEvents();
		result = MsgWaitForMultipleObjects(2, connection_events_, FALSE, INFINITE, QS_ALLEVENTS);
	}

	switch(result) {
	case 0: ResetEvent(connection_events_[0]);
			return SUCCESS;
	case 1: ResetEvent(connection_events_[1]);
			return DRIVER_ERROR;
	case WAIT_TIMEOUT: message_list_.append(QString("Превышено время ожидания ответного сообщения %1").arg(objectName()));
					   return DRIVER_ERROR;
	default: message_list_.append(QString("Ошибка при получения сообщения %1").arg(objectName()));
			 return OTHER_ERROR;
	}
}

int KsusRack::disconnectFromRack()
{
	if(state() == QAbstractSocket::UnconnectedState){
		return SUCCESS;
	}
	ResetEvent(disconnection_event_);
	disconnectFromHost();
	if(int res = waitForEvent(&disconnection_event_))
		return res;
	// Пауза для корректной работы сервера стойки
	Sleep(300);
	return SUCCESS;
}

void KsusRack::connectionEstablished()
{
	SetEvent(connection_events_[0]);
}

void KsusRack::connectionTerminated()
{
	if(error() == RemoteHostClosedError)
		SetEvent(connection_events_[0]);
	SetEvent(disconnection_event_);
}

void KsusRack::connectionError(KsusRackError error)
{
	if(error != QAbstractSocket::RemoteHostClosedError)
		message_list_.append(QString("Ошибка подключения к %1").arg(objectName()));
	switch(error)
	{
	case ConnectionRefusedError:
		message_list_.append("Программное обеспечение не запущено");
		break;
	case NetworkError:
		message_list_.append(QString("%1 не подключен к локальной сети").arg(objectName()));
		break;
	}
	SetEvent(connection_events_[1]);
}

int KsusRack::waitForEvent(HANDLE *expected_event, int waiting_time_max, bool reset_event)
{
	qDebug("entered waitForEvent, event: %d, time: %d", expected_event, QTime::currentTime());
	QTime waiting_time;
	waiting_time.start();

	//DWORD result = MsgWaitForMultipleObjects(1, expected_event, FALSE, waiting_time_max, QS_ALLEVENTS);
	DWORD result = 1;
	while (result == 1)
	{
		QCoreApplication::processEvents();
		if (waiting_time.elapsed() >= waiting_time_max) {
			result = WAIT_TIMEOUT;
			break;
		}
		result = MsgWaitForMultipleObjects(1, expected_event, FALSE, waiting_time_max - waiting_time.elapsed(), QS_ALLEVENTS);
	}

	switch (result) {
	case 0: if (reset_event)
		ResetEvent(*expected_event);
		return SUCCESS;
	case WAIT_TIMEOUT: message_list_.append(QString("Превышено время ожидания ответного сообщения %1").arg(objectName()));
		return DRIVER_ERROR;
	default: message_list_.append(QString("Ошибка при получения сообщения %1").arg(objectName()));
		return OTHER_ERROR;
	}
	qDebug("exited waitForEvent, event: %d, time: %d", expected_event, QTime::currentTime().toString());
}

void KsusRack::smartSleep(quint16 wait_time)
{
	for (DWORD i = 0; i <= wait_time; i += 100)
	{
		Sleep(100);
		QCoreApplication::processEvents();
	}
}

int KsusRack::waitForEventNew(HANDLE *expected_event, int waiting_time_max = 30000, bool reset_event = true)
{
	qDebug("entered waitForEvent, event: %d, time: %d", expected_event, QTime::currentTime());
	QTime waiting_time;
	waiting_time.start();
	QEventLoop event_wait_loop;

	return 0;
}