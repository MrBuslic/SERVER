#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0) 
#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QTimer>
#include <QMap>
#include <QTime>
#pragma warning (pop)

#include "MKO_Monitor.h"

/**
 *	\brief Основной объект монитора, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой OmniBusBox
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MonAppl : public QObject
{
    Q_OBJECT

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{E05BE27A-D9B9-4898-9589-5008B0CBED55}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{F30F69A2-89AD-4b46-A98C-88A68E6EBD72}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{466C278B-F61D-4f0b-B814-DC15986432AA}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

public:
	///Конструктор класса MonAppl
	MonAppl(QObject *parent = 0);
	///Деструктор класса MonAppl
	~MonAppl()
	{
		//SMko_Monitor::Instance().end_thread();
		disconnect(&SMko_Monitor::Instance(), SIGNAL(toLog(QString)), this, SIGNAL(toLog(QString)));
	}

signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLog(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту пакет сообщений в журнал
	 *	\param message_list - пакет сообщений
	 */
	void toLogList(QVariantList message_list);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение о приходе данных на перывй адрес
	 *	\param msgs - сообщения
	 *	\param err_msg - возвращаемая по ссылке строка с сообщением об ошибке. если ошибок нет, то вернется пустая строка
	 */
	void gotSmthng(QVariantList msgs, QString& err_msg);
private:
	///Экземпяр монитора
	Mko_Monitor& mko_monitor;
public slots:
	/**
	*	\brief Обработчик сигнала gotSmthng объекта mko_monitor
	*	\param msgs - сообщения
	*/
	void gotSmthngSlot(QVariantList msgs)
	{
		QString tmp = "";
		emit gotSmthng(msgs, tmp);
		if(!tmp.isEmpty())
			emit toLog(tmp);
	}
	/**
	*	\brief Запрос метки времени
	*	\param tim_str - возвращаемая по ссылке строка, содержащая метку времени
	*/
	void timeStamp(QString& tim_str)
	{
		tim_str = mko_monitor.timeStamp();
	}
	/**
	*	\brief Установка признака ожидания сообщения
	*	\param chan - номер канала, на котором ожидается сообщение
	*/
	void set_awaited_msg(int chan)
	{
		OMNI_msg& tmp_msg = mko_monitor.awaited_msg;
		tmp_msg.chan = chan;
		tmp_msg.cwd = 0;
		tmp_msg.swd = 0xFF;
		mko_monitor.setRetrievedFlag(false);
	}
	/**
	*	\brief Получение зарегистрированного сообщения
	*	\param cwd - возвращаемое по ссылке командное слово сообщения
	*	\return Ответное слово сообщения
	*/
	int retrieve(int& cwd)
	{
		mko_monitor.setRetrievedFlag(true);
		cwd =  mko_monitor.getAwaitedMsg().cwd;
		return mko_monitor.getAwaitedMsg().swd; 
	}
};
#endif