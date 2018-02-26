// icbk.h - заголовочный файл класса Icbk, имитатора ЦБК для взаимодействия с БАЛОИ

#ifndef ICBK_H_
#define ICBK_H_

#include <boost/lambda/lambda.hpp>
#include <QDataStream>
#include <QVariantList>
#include <QQueue>
#include <QTimer>
//#include "ibkupicommand.h"
//#include "ibkupireport.h"
#include "ksusrack.h"

// Добавлено для совместимости с классом OKFormer из МКПА
namespace bl = boost::lambda;
/*
class Icbk : public KsusRack
{
	Q_OBJECT

public:
	Icbk();
	int sendDirective(QList<quint16> KS, QList<quint16> SD);
	int messageForWait(int message_code, QString message_description, int podadres, int waiting_time);
	
private:
	
	struct ICBK_variables
	{
		QString variable_name;
		quint16 variable_value;
		int load_number;
		QList<QByteArray> data_block;
	};
	void createVariablesList();
	
	

public slots:

private slots:
	
signals:
	
};

*/
#endif