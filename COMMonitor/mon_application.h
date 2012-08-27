#ifndef APPLICATION_H
#define APPLICATION_H

#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QTimer>
#include <QMap>
#include <QTime>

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
	MonAppl(QObject *parent = 0);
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
	void toLogList(QVariantList message_list);
	void gotSmthng(int subaddr);
private:
	bool time_ended;
public slots:
	void set_awaited_subadresses(QVariantList subadr_list)
	{
		QList<int> tmp_list;
		for (int i =0; i<subadr_list.count(); i++)
			tmp_list << subadr_list[i].toInt();
		SMko_Monitor::Instance().awaited_subadresses = tmp_list;
		SMko_Monitor::Instance().setTpoAwaitFlag(true);
	}
	void clear_awaited_subadresses()
	{
		SMko_Monitor::Instance().setTpoAwaitFlag(false);
		SMko_Monitor::Instance().awaited_subadresses.clear();
	}
	void timeStamp(QString& tim_str)
	{
		tim_str = SMko_Monitor::Instance().timeStamp();
	}
	void set_awaited_msg_cwd(int chan, int cwd)
	{
		OMNI_msg& tmp_msg = SMko_Monitor::Instance().awaited_msg;
		tmp_msg.chan = chan;
		tmp_msg.cwd = cwd;
		tmp_msg.swd = 0xFF;
		SMko_Monitor::Instance().awaited_addr = tmp_msg.get_addr();
		SMko_Monitor::Instance().setRetrievedFlag(false);
	}
	void set_awaited_msg(int chan, int addr)
	{
		OMNI_msg& tmp_msg = SMko_Monitor::Instance().awaited_msg;
		tmp_msg.chan = chan;
		tmp_msg.cwd = 0;
		tmp_msg.swd = 0xFF;
		SMko_Monitor::Instance().awaited_addr = addr;
		SMko_Monitor::Instance().setRetrievedFlag(false);
	}
	void timer_timeout()
	{
		time_ended = true;
	}
	int retrieve_awaited()
	{
		time_ended = false;
		QTimer* resp_timeout = new QTimer;
		resp_timeout->start(500);
		connect(resp_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));
		while(!SMko_Monitor::Instance().getRetrievedFlag())
		{
			QApplication::processEvents();
			if(time_ended)
			{
				break;
			}
		}

		resp_timeout->stop();
		SMko_Monitor::Instance().setRetrievedFlag(true);
		return SMko_Monitor::Instance().getAwaitedMsg().swd; 
	}
	void want_to_get()
	{
		OMNI_msg& tmp_msg = SMko_Monitor::Instance().get_msg;
		tmp_msg.chan = 0;
		tmp_msg.cwd = 0;
		tmp_msg.swd = 0xFF;
		SMko_Monitor::Instance().setWaitFlag(false);
	}
	int retrieve(int& cwd)
	{
		time_ended = false;
		QTimer* resp_timeout = new QTimer;
		resp_timeout->start(500);
		connect(resp_timeout, SIGNAL(timeout()), this, SLOT(timer_timeout()));
		while(!SMko_Monitor::Instance().getWaitFlag())
		{
			QApplication::processEvents();
			if(time_ended)
			{
				break;
			}
		}

		resp_timeout->stop();
		SMko_Monitor::Instance().setWaitFlag(true);
		cwd = SMko_Monitor::Instance().getGetMsg().cwd; 
		return SMko_Monitor::Instance().getGetMsg().swd; 
	}

};
#endif