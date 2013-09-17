#pragma once

#pragma warning (push, 0) 
#include <QtCore>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <memory>
#pragma warning (pop)

#include "../crashlib/Trace.h"

#include "omnibus.h"
#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;

#include "okmonitor.h"
#include "Listeners/MonitorListener.h"
#include "Listeners/OKNPKListener.h"
#include "Listeners/OKListener.h"
#include "Listeners/TimeListener.h"
#include "Listeners/MCANPKListener.h"
#include "Listeners/XChgListener.h"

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
	Mko_Monitor(QObject* parent = 0);

	friend struct Loki::CreateUsingNew<Mko_Monitor>;
public:
	QWaitCondition retrieve_wait;
	///Мьютекс на модификацию флагов регистрации сообщения
	QMutex msg_mutex;
	QMutex lst_mutex;
	///Мьютекс на модификацию списка сообщений
	QMutex list_mutex;
	QMutex awaited_map_mutex;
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
	~Mko_Monitor();

	/**
	*	\brief Получение метки времени
	*	\return Строка, содержащая метку времени
	*/
	QString timeStamp();

	double onboardTimeStamp();
	void setOnboardTimeTicking(bool active);

	/**
	*	\brief Получение зарегистрированного сообщения
	*	\return Зарегистированное сообщение
	*/
	OMNI_msg getAwaitedMsg();

	/**
	*	\brief Изменение флага успешной регистрации сообщения
	*	\param flag - требуемое значение флага
	*/
	void setRetrievedFlag(bool flag);

	/**
	*	\brief Получение флага успешной регистрации сообщения
	*	\return Значение флага успешной регистрации сообщения
	*/
	bool getRetrievedFlag();

	void setupOKsWatcher(bool activeFlag);
	void setupTPOWatcher(bool activeFlag);
	void setupOKsMonitor(bool activeFlag);
	void setupOKs_MBK04Monitor(bool activeFlag);

	void reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove);
	bool configMCANPK(const QVariantList& cmdToAdd, const QVariantList& cmdToRemove);

	void add_client();
	void remove_client();
	QList<int> awaited_msgs;

	int setupXChgMonitor(int _mkoLine, int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords);

	XChgListener::XChgState getXChgState(int id);

public slots:
	void onTimeTick(unsigned short newTime);
	void onExchangeCompleted(XChgListener* listener, XChgListener::XChgState outcome);

private:
	int latestXChgId;
	int allocXChgId();

	//typedef std::shared_ptr<MonitorListenerInterface>  ListenerPtr;
	typedef MonitorListenerInterface* ListenerPtr;
	QList<ListenerPtr> listeners;

	std::map<int /*ИД операции мониторинга*/, XChgListener* /*монитор*/> activeXChgWatchers;
	std::map<int /*ИД операции мониторинга*/, XChgListener::XChgState> completedXChgResults;

	std::unique_ptr<TPOAnswerListener> pTpoWatcher;
	std::unique_ptr<NPKDataReciever> pNPKDataReciever;
	std::unique_ptr<OKNPKVerifyer> pOKNPKVerifyer;
	std::unique_ptr<TimeListener> pTimeListener;

	std::unique_ptr<MCANPKListener> pMCANPKListener;

	std::unique_ptr<OKMonitorListener> pOKMonitorListener;
	std::unique_ptr<MBK04_OKMonitorListener> pMBK04_OKMonitorListener;

	void setupListener(ListenerPtr pListener, bool activeFlag);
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
	int alive_cycles;
	static int clients;

	OkStorage okStates;
	CbkDataStorage cbkStates;

	bool onboardTimeTicking;
	unsigned short latestOnboardTick;
	LARGE_INTEGER referenceFreq, latestOnboardTimestamp;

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
	void NPKError(int code, QString msg);			//FIXME: remove code (always == 1)
	void TpoDataError(QString msg);
	void checkAliveSignal();
	void KSFound(int KS, QVariantList data);
	void OnboardTimeTick(unsigned short tickId);
public slots:
	///Обработка срабатывания пакетного таймера
	void timer_timeout();
};

SINGLETON_DEF(Mko_Monitor);