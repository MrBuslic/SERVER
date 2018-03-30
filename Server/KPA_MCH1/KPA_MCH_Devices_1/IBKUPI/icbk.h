// icbk.h - заголовочный файл класса Icbk, имитатора ЦБК для взаимодействия с БАЛОИ

#ifndef ICBK_H_
#define ICBK_H_

#include "ksusrackcommand.h"
#include "icbkvariable.h"
#include "icbkstatemachine.h"
#include <QFinalState>


class Icbk : public QObject
{
	Q_OBJECT

public:
	Icbk(QObject* parent = 0);
	~Icbk();
	// функция для отправки директив из оператора ВЫДАТЬ_ДИР
	int sendDirective(QList<quint16> KS, QList<quint16> SD, int waiting_time = 30000);
	const QList<quint16> &get_message_to_baloi_list() const { return message_to_baloi_list_; }
	const QList<quint16> &get_message_from_baloi_list() const { return message_from_baloi_list_; }
	const QList<quint16> &getMessage() const { return message_; }
	QMap<QString, IcbkVariable> &getVariables() { return variables_; }
	void setMachinesInterface(StateMachineInterface* machines_interface);
	QVariantList makeBaloiMessage(quint16 message_code, quint16 length);
	//QString makeSdString(QList<quint16> sd);
	//QString makeBaloiString(quint16 crc, quint16 ticket, QList<quint16> sd) { return QString("КС: %1; Квитанция: %2\n%3").arg(crc, 4, 16, QChar('0')).arg(ticket, 4, 16, QChar('0')).arg(makeSdString(sd)); }

private:
	QList<quint8> command_code_list_;
	// Для каждого кода команды хранится список из допустимых кодов операции и количества дополнительных слов данных (кроме первого) выполнения операции
	QMap<quint8, QMap<quint8, quint8>> operation_code_list_;
	void insertOperation(quint8 command, quint8 operation, quint8 arguments_number);
	// переменные, используемые имитатором ЦБК
	QMap<QString, IcbkVariable>variables_;
	QList<quint16> message_to_baloi_list_;
	QList<quint16> message_from_baloi_list_;
	QList<quint16> KS_;
	QList<quint16> SD_;
	quint8 command_code_;
	quint8 operation_code_;
	// мьютекс для оператора ВЫДАТЬ_ДИР
	QMutex report_wait_mutex_;
	QWaitCondition report_received_;
	QList <quint16> ignored_messages_;
	int result_;
	QList<quint16> message_;
	quint16 awaited_message_;
	// контейнеры с конечными автоматами для выполнения различных действий
	QMap<QString, TopLevelMachine*> operator_machines_;
	QMap<quint16, MessageMachine*> message_machines_;
	QMap<quint32, IcbkStateMachine*> cycle_reading_machines_;
	StateMachineInterface* machines_interface_;
	QString getVariableName(quint8 number);
	void createVariables();
	void resetVariables();
	void createCodeLists();
	void makeMessageLists();
	void makeMachinesMap();
	quint32 makeCycleReadingId(quint16 address, quint16 subaddress, quint16 sd_number, quint16 time);
	//QString makeSdString(QList<quint16> sd);

public slots:
	void processBaloiMessage(quint16 ticket, QList<quint16> sd);

private slots:
	void toProtocol(QString message) { emit toProtocols(message); }
	void toLog(QString message) { emit toLogs(message); }
	void processDirective();
	void operatorMachineEnded(int result);

signals:
	void toProtocols(QString message);
	void toLogs(QString message);
	void mkoBuferData(QVariantList sd);
	void directive();
	void ibkupiCommands(QObject* command);
};


#endif