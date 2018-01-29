// ksusrack.h - заголовочный файл класса KsusRack
//
// KsusRack - базовый класс для объектов, предназначенных для работы со стойками КПА-МЧ.

#ifndef KSUSRACK_H_
#define KSUSRACK_H_


#include <QByteArray>
#include <QDataStream>
#include <QStringList>
#include <QTcpSocket>
#include <windows.h>
#include <boost/assign/list_of.hpp>

//#include <application.h>

class KsusRack : public QTcpSocket
{
	Q_OBJECT

public:
	KsusRack(const QString &name, const QString &ip, quint16 port, QObject *parent = 0);
	// Если стойка подключена, отключает ее.
	virtual ~KsusRack();
	const QStringList &get_message_list() const { return message_list_; }
	void clearMessageList() { message_list_.clear(); }
	void setIp(const QString&ip) { ip_ = ip; }
	void setPort(quint16 port) { port_ = port; }
	void smartSleep(quint16 wait_time); //шаг времени ожидания 100 мсек
	
private:
	QString ip_;
	quint16 port_;

protected:
	enum ERROR_CODES
	{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR
	};
	int waitForEvent(HANDLE *expected_event, int waiting_time_max = 30000, bool reset_event = true);
	int waitForEventNew(HANDLE *expected_event, int waiting_time_max = 30000, bool reset_event = true);
	void toProtocol(QString message) { emit toProtocols(message); }
	// Первый элемент - флаг успешного подключения, второй элемент - флаг ошибки подключения
	HANDLE connection_events_[2];
	HANDLE disconnection_event_;
	HANDLE ready_read_event_;
	QStringList message_list_;
	typedef QAbstractSocket::SocketError KsusRackError;

public slots:
	virtual int connectToRack();
	virtual int disconnectFromRack();

protected slots:
	virtual int send() { return 0; }
	virtual void receive() { SetEvent(ready_read_event_); }
	virtual void connectionEstablished();
	virtual void connectionTerminated();
	virtual void connectionError(KsusRackError error);
	//virtual void connectionError(QAbstractSocket::SocketError error);

signals:
	void toProtocols(QString message);
};

#endif