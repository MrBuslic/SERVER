// icbk.h - заголовочный файл класса Icbk, имитатора ЦБК для взаимодействия с БАЛОИ

#ifndef ICBK_H_
#define ICBK_H_

//#include "ksusrack.h"
#include "ibkupi.h"
//#include "icbkvariable.h"


class Icbk : public QObject
{
	Q_OBJECT

public:
	Icbk(Ibkupi * ibkupi, QObject* parent = 0);
	~Icbk();
	int sendDirective(QList<quint16> KS, QList<quint16> SD);
	const QList<quint16> &get_message_to_baloi_list_list() const { return message_to_baloi_list_; }
	const QList<quint16> &get_message_from_baloi_list_list() const { return message_from_baloi_list_; }
	//int messageForWait(int message_code, QString message_description, int podadres, int waiting_time);
	
private:
	Ibkupi * ibkupi_;
	QList<quint8> command_code_list_;
	QMap<quint8, QList<quint8>> operation_code_list_;
	//QMap<QString, IcbkVariable>variables_;
	QList<quint16> message_to_baloi_list_;
	QList<quint16> message_from_baloi_list_;
	void createVariables();
	void resetVariables();
	void createCodeLists();
	void makeMessageLists();
	int processDirective(quint8 command_code, quint8 operation_code, QList<quint16> KS, QList<quint16> SD);
	quint16 last_rns_;
	quint16 last_code_;
	

public slots:

private slots:
	void toProtocol(QString message) { emit toProtocols(message); }

signals:
	void toProtocols(QString message);
	void setMkoBufers(quint8 index, QVariantList sd);
};


#endif