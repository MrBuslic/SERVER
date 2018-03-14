// icbk.h - заголовочный файл класса Icbk, имитатора ЦБК для взаимодействия с БАЛОИ

#ifndef ICBK_H_
#define ICBK_H_

#include "ibkupi.h"
#include "icbkvariable.h"
#include "icbkstatemachine.h"
#include <QFinalState>


class Icbk : public QObject
{
	Q_OBJECT

public:
	Icbk(Ibkupi * ibkupi, QObject* parent = 0);
	~Icbk();
	// функция для отправки директив из оператора ВЫДАТЬ_ДИР
	int sendDirective(QList<quint16> KS, QList<quint16> SD, int waiting_time = 30000);
	const QList<quint16> &get_message_to_baloi_list_list() const { return message_to_baloi_list_; }
	const QList<quint16> &get_message_from_baloi_list_list() const { return message_from_baloi_list_; }
	//int messageForWait(int message_code, QString message_description, int podadres, int waiting_time);
	
private:
	Ibkupi * ibkupi_;
	QList<quint8> command_code_list_;
	QMap<quint8, QList<quint8>> operation_code_list_;
	// переменные, используемые имитатором ЦБК
	QMap<QString, IcbkVariable>variables_;
	QList<quint16> message_to_baloi_list_;
	QList<quint16> message_from_baloi_list_;
	QList<quint16> KS_;
	QList<quint16> SD_;
	quint8 command_code_;
	quint8 operation_code_;
	quint16 last_rns_;
	quint16 last_code_;
	// мьютекс 
	QMutex report_wait_mutex_;
	QWaitCondition report_received_;
	QList <quint16> ignored_messages_;
	QList <quint16> messages_with_iok_reading_;
	int result_;
	quint16 awaited_message_;
	// контейнер с конечными автоматами для выполнения различных действий
	QMap<QString, IcbkStateMachine*> machines_;
	QString getVariableName(quint8 number);
	void createVariables();
	void resetVariables();
	void createCodeLists();
	void makeMessageLists();
	void sendIbkupiCommand(QString machine, QString command_name, QVariantList arg);

public slots:
	void processBaloiMessage(QByteArray message);

private slots:
	void toProtocol(QString message) { emit toProtocols(message); }
	void toLog(QString message) { emit toLogs(message); }
	int processDirective();

signals:
	void toProtocols(QString message);
	void toLogs(QString message);
	void setMkoBufers(quint8 index, QVariantList sd);
	void directive();
};


#endif