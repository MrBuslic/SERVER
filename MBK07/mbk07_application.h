#ifndef APPLICATION_H
#define APPLICATION_H

#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QTimer>
#include <QMap>
#include <QTime>

#include "KPAdefines.h"

/**
 *	\brief Основной объект монитора, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой OmniBusBox
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MBK07Appl : public QObject
{
    Q_OBJECT

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{B50292B7-C942-4FDC-AB73-817A971A2EA0}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{A0ABCBFE-A7FC-4201-B3FE-97F832357991}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{C8E39B98-71E0-4C24-B910-6650645FD9DE}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

public:
	MBK07Appl(QObject *parent = 0);
	~MBK07Appl()
	{
	}

signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLog(QString message);

//public slots:
	
};
#endif