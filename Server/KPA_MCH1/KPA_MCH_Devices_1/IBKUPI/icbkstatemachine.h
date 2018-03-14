// icbkstatemachine.h - заголовочный файл класса IcbkStateMachine, конечного автомата для работы имитатора ЦБК (Icbk)

#ifndef ICBKSTATEMACHINE_H_
#define ICBKSTATEMACHINE_H_

#include <QState>
#include <QFinalState>
#include <QStateMachine>
#include <QTimer>
#include "ksusrackcommand.h"

class IcbkStateMachine : public QStateMachine
{
	Q_OBJECT

public:
	IcbkStateMachine(QString name, int state_number, QObject* parent = 0);
	~IcbkStateMachine();
	void startTimer(int time) { timer_.start(time); }
	const QList<QState*> getStates() { return states_; }
	void setCommandNumber(quint16 command_number) { command_number_ = command_number; }

public slots:
	void checkCommand(KsusRackCommand* command);
	
private:
	QList<QState*> states_;
	int current_state_;
	QTimer timer_;
	quint32 command_number_;
	void sendCommand(QString command_name, QVariantList arg) { emit sendCommands(this->objectName(), command_name, arg); }

signals:
	void nexts();
	void sendCommands(QString machine_name, QString command_name, QVariantList arg);

};


#endif