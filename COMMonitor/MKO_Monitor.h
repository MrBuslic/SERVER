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
#include "Listeners/OKNPK.h"
#include "Listeners/MCANPK.h"
#include "Listeners/XChg.h"
#include "Listeners/BU_TimeStamp.h"
#include "Listeners/BU_OKCollector.h"
#include "Listeners/BU_MBK04Data.h"
#include "Listeners/BU_DataCollector.h"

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

	double onboardTimeStamp(QDateTime* utcStamp = nullptr);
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

	int setupXChgMonitor(int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, bool _rxFlag);

	XChgListener::XChgState getXChgState(int id);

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

	std::unique_ptr<MCANPKListener> pMCANPKListener;

	std::unique_ptr<BU_TimeStamp_Listener> pTimeListener;
	std::unique_ptr<BU_OKCollector_Listener> pOKMonitorListener;
	std::unique_ptr<BU_MBK04Data_Listener> pMBK04Data_Listener;
	std::unique_ptr<BU_MkoData_Listener> pBU_DataCollector_Listener;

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

	BU_Data::OkStorage okStates;
	BU_Data::MkoStateStorage sourceStates;
	BU_Data::MkoStateStorage mbk04States;

	bool onboardTimeTicking;
	int latestOnboardTick;
	QDateTime latestOnboardUTC;
	LARGE_INTEGER referenceFreq, latestOnboardTimestamp;

protected:
	///Переопределение основной функции потока
	void run();
signals:
	/**
	*	\brief Сигнал для выдачи пакета сообщений клиенту
	*	\param message_list - пакет сообщений
	*/
	void toLogList(QVariantList message_list);
	void NPKError(int code, QString msg);
	void TpoDataError(QString msg);
	void checkAliveSignal();
	void KSFound(int KS, QVariantList data);
	void OnboardTimeTick(int tickId, QVariant utcTime);

public slots:
	void onTimeTick(int newTime, QDateTime newUTC);
	void onExchangeCompleted(XChgListener* listener, XChgListener::XChgState outcome);
	///Обработка срабатывания пакетного таймера
	void timer_timeout();
	void getOnboardTimeStamp(double& time);
};

SINGLETON_DEF(Mko_Monitor);