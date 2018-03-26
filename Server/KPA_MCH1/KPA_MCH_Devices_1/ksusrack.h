// ksusrack.h - заголовочный файл класса KsusRack
//
// KsusRack - базовый класс для объектов, предназначенных для работы со стойками КПА-МЧ.

#ifndef KSUSRACK_H_
#define KSUSRACK_H_


#include <QByteArray>
#include <QDataStream>
#include <QStringList>
#include <QQueue>
#include <QTcpSocket>
#include <QTime>
#include <QTimer>
#include <QStateMachine>
#include <QMutex>
#include <QWaitCondition>
#include <QSignalTransition>
#include <windows.h>
#include <boost/assign/list_of.hpp>
#include "ksusrackcommand.h"

class CommandSignalTransition : public QSignalTransition
{
	Q_OBJECT

public:
	CommandSignalTransition(const QObject* sender, const char* signal, QState* target_state, QString command_name, quint16 result = 0xFFFF) :
		QSignalTransition(sender, signal),
		command_name_(command_name),
		result_(result)
	{
		this->setTargetState(target_state);
	}
	void setCommandName(QString command_name) { command_name_ = command_name; }
	QString getCommandName() const { return command_name_; }
	void setResult(quint16 result) { result_ = result; }
	quint16 getResult() const { return result_; }

protected:
	virtual bool eventTest(QEvent* e)
	{
		if(!QSignalTransition::eventTest(e))
			return false;
		QStateMachine::SignalEvent* signal_event = static_cast<QStateMachine::SignalEvent*>(e);
		//qDebug() << "commandSignalTransition started";
		QString name = signal_event->arguments().at(0).value<KsusRackCommand *>()->getName();
		quint16 result = signal_event->arguments().at(0).value<KsusRackCommand *>()->getStatus();
		//qDebug() << "eventTest" << command_name_ << name << result;
		if((name != "connect") && (name != "disconnect"))
			name = "ksusrack";
		return ((name == command_name_) && ((result_ == 0xFFFF) ? true : (result == result_)));
	}

private:
	QString command_name_;
	quint16 result_;
};

class KsusRack : public QTcpSocket
{
	Q_OBJECT

public:
	KsusRack(const QString &name, const QString &ip, quint16 port, QObject *parent = 0);
	virtual ~KsusRack();
	void setIp(const QString&ip) { ip_ = ip; }
	void setPort(quint16 port) { port_ = port; }
	void smartSleep(quint16 wait_time); //шаг времени ожидания 100 мсек
	QString timeStamp() { return QTime::currentTime().toString("hh:mm:ss.zzz"); }
	int sendCommand(QString name, bool mutex_mode, QVariantList arg = QList<QVariant>(), bool chain = false, int waiting_time = 30000);
	void setAwaitedCommand(quint32 number) { awaited_command_ = number; }
	void setConnectionTimeout(quint16 connection_timeout) { connection_timeout_ = connection_timeout; }
	void setReportTimeout(quint16 report_timeout) { report_timeout_ = report_timeout; }
	const QQueue<KsusRackCommand *> & getCommandQueue() { return command_queue_; }
	const QStringList & getConnectionCommandList() { return connection_commands_list_; }

public slots:
	KsusRackCommand * addCommand(QString name, QVariantList arg, bool chain = false);
	void toProtocol(QString message) { emit toProtocols(message); }
	void toLog(QString message) { emit toLogs(message); }

private:
	QString ip_;
	quint16 port_;
	QTimer timer_;
	QMutex report_wait_mutex_;
	QMutex command_queue_mutex_;
	QWaitCondition report_received_;
	QQueue<KsusRackCommand *> command_queue_;
	quint16 command_counter_;
	quint32 awaited_command_;
	quint16 connection_timeout_;
	quint16 report_timeout_;
	QStringList connection_commands_list_;
	void clearCommandQueue();
	quint16 makeNewCommandNumber();

protected:
	virtual KsusRackCommand * makeCommand(quint16 number, QString name, QVariantList arg, bool chain = false) { return nullptr; }
	virtual int processReport(KsusRackCommand * command) { return ksus_rack_codes::success; }
	QByteArray report_; // Блок байт донесения, заполняется в функции receive
	QDataStream report_stream_;
	QStateMachine machine_;

protected slots:
	virtual void disconnectedOnEntry();
	virtual void connectingOnEntry();
	virtual void connectedOnEntry();
	virtual void sendingOnEntry();
	virtual void waitingReportOnEntry();
	virtual void processingReportOnEntry();
	virtual void disconnectingOnEntry();
	virtual void readyReadWaitingOnEntry();
	virtual void timeoutOnEntry();
	void test(QByteArray message) { qDebug() << "message: " << message.size() << timeStamp(); }
	virtual QString receive() { return ""; }
	virtual void ksusrackError(QString error_string = "", bool emit_signal = true);
	void removeCommandFromQueue(bool emit_signal = true);

signals:
	void toProtocols(QString message);
	void toLogs(QString message);
	void commands(QObject* command);
	void reports();
	void messages(QByteArray message);
	void ksusRackErrors();
};

#endif