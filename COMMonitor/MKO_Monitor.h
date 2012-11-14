#pragma once

#pragma warning (push, 0) 
#include <QtCore>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#pragma warning (pop)

#include "omnibus.h"
#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;

/**
*	\class Mko_Monitor
*	\brief Класс потока монитора
*/
class Mko_Monitor : public QThread
{
	Q_OBJECT

private:
	///Список сообщений от монитора
	typedef std::list<OMNI_msg> msg_list;
	/**
	*	\brief Конструктор класса Mko_Monitor
	*	\param parent - родительский объект
	*/
	Mko_Monitor(QObject* parent = 0) : QThread(parent), ended(false), retrieved_flag(true)
	{
		omnibus = boost::shared_ptr<OMNIBUS_INTERFACE>(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
		omnibus->addMonitor(CHANNEL_1)->set_msgs_in_row(8);
		omnibus->addMonitor(CHANNEL_2)->set_msgs_in_row(8);
		//connect(&signal_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
		//signal_timer.start(200);
	}

	friend struct Loki::CreateUsingNew<Mko_Monitor>;

public:
	///Мьютекс на модификацию флагов регистрации сообщения
	QMutex msg_mutex;
	///Мьютекс на модификацию списка сообщений
	QMutex list_mutex;
	///Таймер пакетной обработки
	QTimer signal_timer;
	///Временный список сообщений
	QVariantList timer_msg_list;
	///Флаг успешной регистрации сообщения
	bool retrieved_flag;
	///Сообщение, которое нужно зарегистрировать
	OMNI_msg awaited_msg;
	///Адрес, на котором ожидается сообщение
	int awaited_addr;
	///Останов потока
	void end_thread();
	///Деструктор класса Mko_Monitor
	~Mko_Monitor()
	{
		end_thread();
		omnibus->removeMonitor(CHANNEL_1);
		omnibus->removeMonitor(CHANNEL_2);
	}
	/**
	*	\brief Получение метки времени
	*	\return Строка, содержащая метку времени
	*/
	QString timeStamp();
	/**
	*	\brief Получение зарегистрированного сообщения
	*	\return Зарегистированное сообщение
	*/
	OMNI_msg getAwaitedMsg()
	{
		return awaited_msg;
	}
	/**
	*	\brief Изменение флага успешной регистрации сообщения
	*	\param flag - требуемое значение флага
	*/
	void setRetrievedFlag(bool flag)
	{
		msg_mutex.lock();
		retrieved_flag = flag;
		msg_mutex.unlock();
	}
	/**
	*	\brief Получение флага успешной регистрации сообщения
	*	\return Значение флага успешной регистрации сообщения
	*/
	bool getRetrievedFlag()
	{
		msg_mutex.lock();
		bool flag = retrieved_flag;
		msg_mutex.unlock();
		return flag;
	}

private:
	///Признак окончания ожидания регистрации сообщения
	bool ended;
	///Указатель на объект, позволяющий взаимодействовать с устройством OmniBusBox
	boost::shared_ptr<OMNIBUS_INTERFACE> omnibus;
	/**
	*	\brief Чтение буфера монитора с сохранением новых сообщений
	*	\param chan - номер канала, для которого выполняется чтение
	*/
	void read_chan(CHANNELS chan);
	///Число слов данных в одной строке при формировании сообщения серверу
	static const int msgs_in_row = 4;
	///Список сохраненных сообщений
	QVariantList msgs;
protected:
	///Переопределение основной функции потока
	void run();
signals:
	/**
	*	\brief Сигнал для выдачи сообщения в журнал клиента
	*	\param msg - текст сообщения
	*/
	void toLog(QString msg);
	/**
	*	\brief Сигнал для выдачи пакета сообщений клиенту
	*	\param message_list - пакет сообщений
	*/
	void toLogList(QVariantList message_list);
	/**
	*	\brief Сигнал о наличии сообщений на первом адресе
	*	\param msgs - данные сообщений (имитация двумерного массива [канал, подадрес])
	*/
	void gotSmthng(QVariantList msgs);
public slots:
	///Обработка срабатывания пакетного таймера
	void timer_timeout();

};

SINGLETON_DEF(Mko_Monitor);