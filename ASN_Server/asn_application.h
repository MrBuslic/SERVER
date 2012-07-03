#ifndef ASN_APPLICATION_H
#define ASN_APPLICATION_H

#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QTimer>
#include <QMap>
#include <QTime>
#include <QString>

#include "MASNServ.h"

class ASNAppl : public QObject
{
    Q_OBJECT

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{75616CBF-97C2-4504-B3B5-DF5427AB2CA0}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{E9F6F862-3696-4151-98E4-D7E41017362E}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{D7BEF8D0-5F35-4380-92B1-87252911B803}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

public:
	ASNAppl(QObject *parent = 0) : QObject(parent), serv(Loki::SingletonHolder<MASNServ>::Instance())
	{
		connect(&serv, SIGNAL(MKPAction(int, QString)), this, SIGNAL(SRVExecute(int, QString)));
		connect(&serv, SIGNAL(cbk_interupt()), this, SIGNAL(cbk_interupt()));
	};
	~ASNAppl()
	{
		disconnect(&serv, SIGNAL(MKPAction(int, QString)), this, SIGNAL(SRVExecute(int, QString)));
	};

signals:
	void SRVExecute(int cmd, QString msg);
	void cbk_interupt();
public slots:
	int Run(QString script);
private:
	MASNServ& serv;
};
#endif