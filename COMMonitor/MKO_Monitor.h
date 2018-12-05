#pragma once

#pragma warning (push, 0) 
#include <QtCore>
#include <QFile>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <memory>
#pragma warning (pop)

//#include "../../vendor/crashlib/Trace.h"

#include <omnibus.h>
#ifndef SINGLETON_DEF
#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::NoDestroy> S##x;
#endif 

#include "Counters.hpp"

#include "BU_DataStructs.h"
#include "Listeners/OKNPK.h"
#include "Listeners/MCANPK.h"
#include "Listeners/XChg.h"
#include "Listeners/BU_TimeStamp.h"
#include "Listeners/BU_OKCollector.h"
#include "Listeners/BU_MBK04Data.h"
#include "Listeners/BU_MkoData.h"
#include "Listeners/PUPS_732.h"
#include "Listeners/Control_BAO.h"
#include "Listeners/TMSensor.h"
#include "Listeners/MKO_db.h"

#include "Cycle/CycleXMLReader.h"
#include "Cycle/CycleCore.h"

#include "log_message.hpp"
#include "profiler.h"
#include "MkoDbWriter.h"

class MonCyclogramService;
class MonListenerService;
class ListenersCommitter;
class MessageDumper;
class MArrayReader;

/**
*	\class Mko_Monitor
*	\brief Класс потока монитора
*/
class Mko_Monitor : public QThread
{
	Q_OBJECT

public:
	static const int MSG_POLL_DELAY = 75; // in ms // DELAYS: try 40-50
	static const int KEEP_ALIVE_DELAY = 200; // in ms

	//typedef std::list<OMNI_msg> msg_list;
	///Список сообщений от монитора
	typedef QLinkedList<OMNI_msg> msg_list;

	//typedef std::weak_ptr<MonitorListenerInterface> MonitorListenerInterface::WPtr;
	//typedef std::shared_ptr<BaseXChgListener> XChgListenerPtr;

	friend class MonCyclogramService;
	friend class MonListenerService;
	friend class ListenersCommitter;

	///Деструктор класса Mko_Monitor
	~Mko_Monitor();

	///Останов потока
	void end_thread();

	/**
	*	\brief Получение метки времени
	*	\return Строка, содержащая метку времени
	*/
	QString timeStamp();

	/// Обновление информации о конфигурации цбк
	void updateCBKConfig(const QVariantList& words);
	QVariantList getCBKConfig() const;

	/// Компоненты монитора
	void setupOKsWatcher(bool activeFlag);
	void setupTPOWatcher(bool activeFlag);

	/// Конфигурация функций НПК
	void reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove);
	bool configMCANPK(const QVariantList& cmdToAdd, const QVariantList& cmdToRemove);
	bool configMCAOkNPK(const QVariantList& oksToAdd, const QVariantList& oksToRemove);

	template <class StateStorage, typename TM>
	QVariantList getMArray( 
		typename BU_Data::MArrayHolder<BU_Data::SnapshotStorage<StateStorage> >* pHolder,
		const int arrayID, const double timeAt, TM meth);

	/// Доступ к информационным массивам СПО БУ, передаваемым по МКО
	// Массив на пути в УФК, без заголовков и паддинга
	QVariantList getMArray_MBK04(const int arrayID, const double timeAt);

	// Массив на пути в УФК, со всеми заголовками и паддингом
	QVariantList getMArray_MBK04_Full(const int arrayID, const double timeAt);

	// Массив при чтении его с устройства
	QVariantList getMArray_MKO(const int arrayID, const double timeAt);
	QVariantList getOKs_MKO(const QVariantList& okIDs, const double timeAt);
	int getOKRawWord(const int okId);

	/// Управление мониторингом обменов
	int setupMkoXChgWatch(int _line, int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, bool _rxFlag, int _swd);
	bool terminateMkoXChgWatch(int xchgId, XChgMon::XChgState* outState);
	XChgMon::XChgState getXChgState(int id);
	bool getMkoXChgMessages(int xchgId, QVariantList& outMsgs);

	/// Управление проверкой циклограммы
	void resetOnboardTimeTracker();
	bool startCyclogram(const QString& fname, const QVariantList& stepsToRun);
	bool stopCyclogram();
	bool isRunningCyclogram();
	bool getCyclogramResult(QVariantList& messages);
	bool getCyclogramStepsState(const QVariantList& steps);
	bool getCyclogramDeviceState(const QString& device);

	double onboardTimeStamp(QDateTime* utcStamp = nullptr);
	void setOnboardTimeTicking(bool active);

	void processMcaOkNKPSnapshot(BU_Data::MkoOKSnapshot::Ptr pState);

	/// Вывод в протокол клиента сообщений
	void sendToProtocol(QVariantList messages);

public slots:
	void onCyclogramCompleted(bool result, QVariantList messages, 
		BUCycle::Cyclogram::STEP_TO_RESULT stepResults, 
		BUCycle::Cyclogram::DEVICE_TO_RESULT deviceResults);

//private slots:
//	void CyclogramCleanedUp();

public:
	/// Счётчик подключённых клиентов
	int add_client();
	int remove_client();
	void sendNPK(const NPKException& err);
	void sendTpoDataError(const TpoDataException& err);
	void sendToLog(const QVariantList& msg_list, 
		ClientMessage::MsgTypes type);
	void getPanelNames(QStringList& panel_list);
	QSet<int> awaited_msgs;
	QMutex awaited_map_mutex;
	QMutex log_mutex;
	void reset_monitor();
	void setBAOFlags(bool flag, bool warm);
	void setBAOType(bool bao_type);
private:
	WriteLockedLogFile file_prof;
	QTimer log_timer;
	std::unique_ptr<MonCyclogramService> pHelper;
	std::unique_ptr<MonListenerService> pListenerHelper;
	std::unique_ptr<ListenersCommitter> pCommitter;
	// Выполняемая в настоящий момент циклограмма
	std::unique_ptr<BUCycle::Cyclogram> pRunningCyclogram;
	// Признак успешного завершения последней циклограммы
	bool latestCyclogramResults;
	// Сообщения от последнего запуска циклограммы
	QVariantList latestCyclogramMessages;
	BUCycle::Cyclogram::STEP_TO_RESULT latestCyclogramStepResults;
	BUCycle::Cyclogram::DEVICE_TO_RESULT latestCyclogramDeviceResults;

	static int clients;
	std::unique_ptr<MArrayReader> m_arrayDataHolder;

	friend struct Loki::CreateUsingNew<Mko_Monitor>;

	/**
	*	\brief Конструктор класса Mko_Monitor
	*	\param parent - родительский объект
	*/
	explicit Mko_Monitor(QObject* parent = 0);

	MonListenerService* getListenerService() const { return pListenerHelper.get(); }

	void InitOmniInterface();
	void DeinitOmniInterface();

	static QString tickToTime( int tickId );

	int allocXChgId();

	//void setupXChgListener(BaseXChgListener::SPtr pListener, bool activeFlag);
	/**
	*	\brief Чтение буфера монитора с сохранением новых сообщений
	*	\param chan - номер канала, для которого выполняется чтение
	*/
	void read_chan(CHANNELS chan, SEQ_Handler::MSGLIST& msgs);
	void get_messages(SEQ_Handler::MSGLIST& msgs);
	void CheckAwaitedKSs(const SEQ_Handler::MSGLIST& msgs);


	void loadArrayConfig( const std::string& path );
	void loadArrayConfig();

	std::map<int /*ИД операции мониторинга*/, BaseXChgListener::SPtr /*монитор*/> activeXChgWatchers;
	std::map<int /*ИД операции мониторинга*/, XChgMon::XChgState> completedXChgResults;

	std::shared_ptr<TPOAnswerListener> pTpoWatcher;
	std::shared_ptr<NPKDataReciever> pNPKDataReciever;
	std::shared_ptr<OKNPKVerifyer> pOKNPKVerifyer;

	std::shared_ptr<MCANPKListener> pMCANPKListener;

	std::shared_ptr<BU_TimeStamp_Listener> pBU_TimeStamp_Listener;
	std::shared_ptr<BU_OKCollector_Listener> pBU_OKCollector_Listener;
	std::shared_ptr<BU_MBK04Data_Listener> pBU_MBK04Data_Listener;
	std::shared_ptr<BU_MkoData_Listener> pBU_MkoData_Listener;
	std::shared_ptr<PUPS_732_Listener> pPUPS_732_Listener;
	std::shared_ptr<BAO_Listener> pBAO_Listener;
	std::shared_ptr<TMS_Listener> pTMS_Listener;
	std::shared_ptr<MessageDumper> pMessageDumper;
	std::shared_ptr<MKO_DB_Listener> mko_db_Listener;

	std::unique_ptr<BU_MkoData_ArrayReceiver> pTMCI_CurrentParser;

	std::unique_ptr<MKO_Db_Writer> db_writer;

	int alive_cycles;
	int latestOnboardTick;

	int latestXChgId;
	LARGE_INTEGER referenceFreq, latestOnboardTimestamp;

	///Признак окончания ожидания регистрации сообщения
	bool ended;
	bool onboardTimeTicking;

	QDateTime latestOnboardUTC;

	BU_Data::MkoArraysHolder mkoArrayStates;
	BU_Data::MBK04ArraysHolder mbk04ArrayStates;
	std::unique_ptr<BU_Data::MkoOKsStorage> okStates;
	int m4MessageCount;

	typedef std::unique_ptr<OMNIBUS_INTERFACE> OMNI_PTR;
	///Указатель на объект, позволяющий взаимодействовать с устройством OmniBusBox
	//std::unique_ptr<OMNIBUS_INTERFACE> omnibus;
	OMNI_PTR omnibus;
	OMNI_PTR omnibus2;

	///Временный список сообщений
	QVariantList timer_msg_list;

	/// Текущая конфигурация ЦБК
	QVariantList cbk_config;
	QMutex cbk_config_lock;

	typedef std::pair<int, int> OK_KVPAIR;
	typedef std::list<OK_KVPAIR> OK_WATCHLIST;

	OK_WATCHLIST buOkNPKList;

	bool warm_BAO;
	bool type_BAO;
	QString work_bao;
protected:
	///Переопределение основной функции потока
	void run() override;
	void timerEvent(QTimerEvent *event) override;
	void ReadMKOMessages();
signals:
	/**
	*	\brief Сигнал для выдачи пакета сообщений клиенту
	*	\param message_list - пакет сообщений
	*/
	void toLogList(QVariantList message_list);
	void toProtocolList(QVariantList message_list);
	void NPKError(int code, QString msg);
	void TpoDataError(QString msg);
	void checkAliveSignal();
	void KSFound(int KS, int chan, QVariantList data, int os);
	void OnboardTimeTick(int tickId, QDateTime utcTime);
	void newPUPS(int pups);
	void newBAOData(QString name, int com_code);
	void tmChanged(QVariantList tm_list);
	void hasMkoDbData(std::vector<MsgFromMonitorDB> msg);

	void bvDbData(long long msk, int tickId, QDateTime utcTime);

	void InitCyclogramSteps();
	void ForceCyclogramStop();

	void ProcessMessages();

public slots:
	void onTimeTick(int newTime, QDateTime newUTC);
	void onBvDbData(long long msk, int tickId, QDateTime utcTime);
	void onExchangeCompleted(BaseXChgListener* listener);
	void onNewPUPS(int pups);
	void onNewBAOData(QString name, int com_code);
	///Обработка срабатывания пакетного таймера
	void timer_timeout();
	void mko_db_timer_timeout();
	void getOnboardTimeStamp(double* time);
	void addDebugMessages(QVariantList msgs);	
};

template <class StateStorage, typename TM>
QVariantList Mko_Monitor::getMArray( 
	typename BU_Data::MArrayHolder<BU_Data::SnapshotStorage<StateStorage> >* pHolder,
	const int arrayID, const double timeAt, 
	TM meth)
{
	BU_Data::DataArrayId arrBUID = static_cast<BU_Data::DataArrayId>(arrayID);
	if ((arrBUID < BU_Data::M1) || (arrBUID >= BU_Data::DATA_MAX))
		throw std::invalid_argument("Неверный идентификатор массива");

	typename StateStorage::Ptr sshot = (timeAt < 0) ? 
		(*pHolder)[arrBUID]->Current() :
		(*pHolder)[arrBUID]->Get(timeAt);

	if (sshot == nullptr)
		throw std::runtime_error("Массив с заданной отметкой времени не зарегистрирован");

	if (sshot->getId() != arrBUID)
		throw std::logic_error("ОШИБКА: В снимке сохранён неверный идентификатор массива");

	return (sshot.get()->*meth)();
}

SINGLETON_DEF(Mko_Monitor);

class MonCyclogramService : public BUCycle::ILineAccessor
{
	Q_OBJECT
public:
	MonCyclogramService(Mko_Monitor* parent);
	void enableListener(std::shared_ptr<BaseXChgListener> pListener) override;
	void disableListener(std::shared_ptr<BaseXChgListener> pListener) override;

	QVariantList getOkValues(const QVariantList& ids) override;
	QVariantList getArray(const BU_Data::DataArrayId arrId) override;
	void addDebugMessages(const QVariantList& msgs) override;
private:
	Mko_Monitor* pParent;
};

class MonListenerService : public MonitorServicesInterface
{
public:
	MonListenerService(Mko_Monitor* parent);
	virtual void SetTimeStamp(int tickId, QDateTime utc) override;
	virtual void SetNewPUPS(int pups) override;
	virtual void SetBVData(long long msk, int tickId, QDateTime utc) override;
	virtual void SetBAOData(QString name, int com_code) override;
	virtual double GetTime() override;
	virtual void AppendToLog(const QVariantList& what, 
		ClientMessage::MsgTypes msgtype) override;
	virtual void SetCBKConfig(const QVariantList& words) override;

private:
	Mko_Monitor* pParent;
};