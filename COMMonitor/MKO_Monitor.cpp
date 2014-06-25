#include "MKO_Monitor.h"
#include "Counters.hpp"
#include "Listeners/OKNPK.h"
#include "../../Vendor/crashlib/Trace.h"
#include <QAxFactory>
#include <QTextCodec>
#include <QAtomicInt>
#include <QMutexLocker>

#include "Cycle/CycleCore.h"
#include "ListenersCommiter.h"

using namespace BUCycle;

class MessageDumper : public MonitorListenerInterface, public MonitorServicesConsumer
{
public:
	MessageDumper(MonitorServicesInterface* _pService) 
		: MonitorServicesConsumer(_pService) { };

	bool IsFinished() const override { return false; }
	void Commit(const OMNI_msg& mko_msg) override
	{
		pService->AppendToLog(QVariantList() << QVariant(
				QVariantList() << mko_msg.receive \
					<< QString(mko_msg.msg.c_str()) << mko_msg.addr \
					<< mko_msg.saddr << QVariant(mko_msg.words) \
					<< QString(mko_msg.time_stamp.c_str())
					)
				);
	}
};

MonCyclogramService::MonCyclogramService(Mko_Monitor* parent)
	: pParent(parent) 
{
	connect(parent, SIGNAL(OnboardTimeTick(int, QDateTime)),
		this, SIGNAL(OnboardTimeTick(int, QDateTime)), Qt::DirectConnection);
}

void MonCyclogramService::setupListener(BaseXChgListener* pListener, bool state)
{
	pParent->setupXChgListener(pListener, state);
}

QVariantList MonCyclogramService::getOkValues(const QVariantList& ids)
{
	return pParent->getOKs_MKO(ids,
		static_cast<double>(pParent->latestOnboardTick) * 4 - 1);
}

QVariantList MonCyclogramService::getArray(const BU_Data::DataArrayId arrId)
{
	return pParent->getMArray_MKO(static_cast<int>(arrId), 
		static_cast<double>(pParent->latestOnboardTick) * 4 - 1);
}

void MonCyclogramService::addDebugMessages(const QVariantList& msgs)
{
	pParent->sendToLog(msgs, ClientMessage::msgDebugLogging);
}

class MonListenerService : public MonitorServicesInterface
{
public:
	MonListenerService(Mko_Monitor* parent)
		: pParent(parent) {	}

	virtual void SetTimeStamp(int tickId, QDateTime utc) override
	{
		pParent->onTimeTick(tickId, utc);
	}

	virtual double GetTime() override
	{
		double ret;
		pParent->getOnboardTimeStamp(&ret);
		return ret;
	}

	virtual void AppendToLog(const QVariantList& what) override
	{
		pParent->sendToLog(what, ClientMessage::msgWarning);
	}

private:
	Mko_Monitor* pParent;
};

int Mko_Monitor::clients = 0;

Mko_Monitor::Mko_Monitor(QObject* parent) 
	: QThread(parent), ended(false), retrieved_flag(true), 
	latestXChgId(0), pRunningCyclogram(nullptr), latestOnboardTick(-1)
{
	pHelper = std::unique_ptr<MonCyclogramService>(new MonCyclogramService(this));
	pListenerHelper = std::unique_ptr<MonListenerService>(new MonListenerService(this));

	omnibus = boost::shared_ptr<OMNIBUS_INTERFACE>(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
	omnibus->addMonitor(CHANNEL_1);
	omnibus->addMonitor(CHANNEL_2);

	QueryPerformanceFrequency(&referenceFreq);

	pTpoWatcher = std::unique_ptr<TPOAnswerListener>(new TPOAnswerListener());
	pBU_TimeStamp_Listener = std::unique_ptr<BU_TimeStamp_Listener>(new BU_TimeStamp_Listener(pListenerHelper.get()));
	pNPKDataReciever = std::unique_ptr<NPKDataReciever>(new NPKDataReciever());

	pMCANPKListener = std::unique_ptr<MCANPKListener>(new MCANPKListener());

	pOKNPKVerifyer = std::unique_ptr<OKNPKVerifyer>(new OKNPKVerifyer(pNPKDataReciever.get()));

	pBU_OKCollector_Listener = std::unique_ptr<BU_OKCollector_Listener>(
			new BU_OKCollector_Listener(&okStates)
		);

	pBU_MBK04Data_Listener = std::unique_ptr<BU_MBK04Data_Listener>(
			new BU_MBK04Data_Listener(&mbk04ArrayStates, pListenerHelper.get())
		);

	pMessageDumper = std::unique_ptr<MessageDumper>(
		new MessageDumper(pListenerHelper.get())
		);

	//"d://migrate//projects//env//ServerSide//mca_desc.xml"
	
	QString descPath = QAxFactory::serverDirPath() + QString("/mca_desc.xml"); //QCoreApplication::applicationDirPath();
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	try
	{
		pBU_MBK04Data_Listener->loadConfig(std::string(codec->fromUnicode(descPath)));
	}
	catch (const std::exception&)
	{
		//MessageBox(0, L"mca_desc.xml not found!", L"Error!", MB_ICONINFORMATION);
		// nothing to do; MBK04 will throw exceptions later
	}

	pBU_MkoData_Listener = std::unique_ptr<BU_MkoData_Listener>(
			new BU_MkoData_Listener(&mkoArrayStates, pListenerHelper.get())
		);

	listeners.push_back(pMessageDumper.get());
	listeners.push_back(pBU_TimeStamp_Listener.get());
	listeners.push_back(pBU_MBK04Data_Listener.get());
	listeners.push_back(pBU_MkoData_Listener.get());
	listeners.push_back(pBU_OKCollector_Listener.get());
	listeners.push_back(pMCANPKListener.get());

	pTpoWatcher->SetActive(true);
	pNPKDataReciever->SetActive(true);
	pOKNPKVerifyer->SetActive(true);
}

Mko_Monitor::~Mko_Monitor()
{
	pTpoWatcher->SetActive(false);
	pNPKDataReciever->SetActive(false);
	pOKNPKVerifyer->SetActive(false);

	disconnect(this);

	end_thread();
	omnibus->removeMonitor(CHANNEL_1);
	omnibus->removeMonitor(CHANNEL_2);

	for (auto it = activeXChgWatchers.begin(); it != activeXChgWatchers.end(); ++it)
	{
		delete it->second;
	}
}

double Mko_Monitor::onboardTimeStamp(QDateTime* utcStamp)
{
	if (latestOnboardTick < 0)
		return -1;

	LARGE_INTEGER current;
	double timeOffset;
	const double TIME_EPSILON = 0.01;
	if (onboardTimeTicking)
	{
		QueryPerformanceCounter(&current);
		timeOffset = (static_cast<double>(current.QuadPart - latestOnboardTimestamp.QuadPart))\
			/(referenceFreq.QuadPart);

		if (timeOffset > 4.0 + TIME_EPSILON)
		{
			/*emit toLogList(QVariantList() <<
				QString("Mko_Monitor::onboardTimeStamp: превышено максимальное время "
				"ожидания синхронизации. Последняя достоверная метка БВ №%1").arg(latestOnboardTick)
				);*/
			timeOffset = 4.0 - TIME_EPSILON;
		}
	}
	else
	{
		timeOffset = static_cast<double>(latestOnboardTimestamp.QuadPart)/referenceFreq.QuadPart;
	}

	if (utcStamp != nullptr)
	{
		*utcStamp = latestOnboardUTC;
		utcStamp->addMSecs(static_cast<qint64>(timeOffset * 1000));
	}

	return static_cast<double>(latestOnboardTick) * 4 + timeOffset;
}

void Mko_Monitor::resetOnboardTimeTracker()
{
	onboardTimeTicking = false;
	latestOnboardTimestamp.QuadPart = 0;
	latestOnboardTick = -1;
	latestOnboardUTC = QDateTime();

	emit OnboardTimeTick(0, latestOnboardUTC);
}

static QString tickToTime( int tickId )
{
	return QTime(0,0,0).addSecs(tickId*4).toString("hh:mm:ss ");
}

void Mko_Monitor::onTimeTick( int newTime, QDateTime newUTCTime )
{
	setOnboardTimeTicking(true);

	LARGE_INTEGER prevStamp = latestOnboardTimestamp;
	QueryPerformanceCounter(&latestOnboardTimestamp);
	latestOnboardTick = newTime;
	latestOnboardUTC = newUTCTime;

	BU_Data::MkoOKSnapshot::Ptr currentState = okStates.Current();
	pBU_OKCollector_Listener->newBlock(onboardTimeStamp());

	if (prevStamp.QuadPart != 0)
	{
		double step = (static_cast<double>(latestOnboardTimestamp.QuadPart - prevStamp.QuadPart))\
			/(referenceFreq.QuadPart);
		//toLogList(QVariantList() << QString("Шаг БВ №%1 (%2 мс), UTC %3")\
		//	.arg(newTime).arg(step * 1000.0).arg(newUTCTime.toString("dd.MM.yyyy hh:mm:ss")));
		sendToLog(QVariantList() << QString("Шаг БВ = %1 (№%2, +%3 мс, UTC: %4)")\
			.arg(tickToTime(newTime)).arg(newTime).arg(step * 1000.0)\
			.arg(newUTCTime.isValid() ? newUTCTime.toString("yyyy.MM.dd hh:mm:ss") 
				: QString("некорректная метка")),
				ClientMessage::msgTimestamp);
	}
	else
	{
		sendToLog(QVariantList() << QString("Первый шаг БВ = %1 (№%2)")\
			.arg(tickToTime(newTime)).arg(newTime),
			ClientMessage::msgTimestamp);
	}

	emit OnboardTimeTick(newTime, newUTCTime);

	processMcaOkNKPSnapshot(currentState);
}

void Mko_Monitor::processMcaOkNKPSnapshot(BU_Data::MkoOKSnapshot::Ptr pState)
{
	if (!pState.get())
		return;

	std::for_each(buOkNPKList.cbegin(), buOkNPKList.cend(), 
		[&pState,this](const OK_KVPAIR& npkPair)
		{
			try
			{
				int okID = std::get<0>(npkPair);
				int okVal = std::get<1>(npkPair);
				if (pState->getOK(okID) == okVal)
				{
					emit NPKError(static_cast<int>(NPKException::OK), 
					QString("НПК ОК: зафиксировано чтение ОК #%1 (%2) с значением 0x%3").\
						arg(okID).
						arg(OKController().getDescByNom(okID)->get<3>().full_comment).
						arg(okVal, 0, 16));
				}
			}
			catch (const BU_Data::OkSnapshotException&)
			{
				// чтение ОКа не зафиксировано, ничего не делаем
			}
		});
}

void Mko_Monitor::run()
{
	alive_cycles = 0;
	//Trace T("Mko_Monitor::run");
	//T << "start" << std::endl;
	Counter counter;
	counter.start("мс");
	pCommitter = std::unique_ptr<ListenersCommitter>(new ListenersCommitter(this, listeners));
	pCommitter->start();
	while(!ended)
	{
		try
		{
			SEQ_Handler::MSGLIST msgs;
			read_chan(CHANNEL_1, msgs);
			read_chan(CHANNEL_2, msgs);
			
			// упорядочиваем по реальному времени регистрации
			msgs.sort([](const OMNI_msg& l, const OMNI_msg& r)
				{
					return l.raw_time_stamp < r.raw_time_stamp;	
				});

			for (SEQ_Handler::MSGLIST::iterator i=msgs.begin(); i!=msgs.end(); ++i)
			{
				pCommitter->push_msg(*i);
			}

			if (!msgs.empty())
			{
				CheckAwaitedKSs(msgs);
				emit ProcessMessages();
			}

			if(counter.elapsed() >= KEEP_ALIVE_DELAY)
			{
				timer_timeout();
				counter.clear();
				counter.start("мс");
			}

			Sleep(MSG_POLL_DELAY);
		}
		catch(const std::exception& err)
		{
			sendToLog(QVariantList() << err.what(), ClientMessage::msgWarning);
		}
		catch(...)
		{
			sendToLog(QVariantList() << "НЕИЗВЕСТНОЕ ИСКЛЮЧЕНИЕ!", ClientMessage::msgWarning);
		}
	}
	//T << "stop" << std::endl;
	//pCommitter->reset();
	pCommitter.reset();
}

QString Mko_Monitor::timeStamp()
{
	Trace T("Mko_Monitor::timeStamp");
	OMNI_Monitor* tmp_mon = omnibus->getMonitor(CHANNEL_1);
	QString tmp_str = QString(tmp_mon->timeStamp().c_str());
	if (latestOnboardTick > -1)
		tmp_str += tickToTime(latestOnboardTick);
	T << "time stamp " << tmp_str.toStdString() << std::endl;
	return tmp_str;
}

void Mko_Monitor::sendNPK(const NPKException& err)
{
	emit NPKError(static_cast<int>(err.npkCode()), err.what());
};

void Mko_Monitor::sendTpoDataError(const TpoDataException& err)
{
	emit TpoDataError(err.what());
};

void Mko_Monitor::sendToLog(const QVariantList& singleMessageContents, ClientMessage::MsgTypes type)
{
	QMutexLocker locker(&log_mutex);
	timer_msg_list.append(QVariant(QVariantList() << static_cast<int>(type) << singleMessageContents));

	//OutputDebugStringA(QString("Adding %1 lines\n").arg(msg_list.count()).toLocal8Bit());
	//for (auto it = msg_list.begin(); it != msg_list.end(); ++it)
	//{
	//	if (it->type() == QVariant::String)
	//	{
	//		OutputDebugStringA(it->toString().toLocal8Bit());
	//		OutputDebugStringA("\n");
	//	}
	//}
};

void Mko_Monitor::read_chan(CHANNELS chan, SEQ_Handler::MSGLIST& msgs)
{
	Trace T("Mko_Monitor::read_chan");
	T << QString("channel %1").arg(chan).toStdString() << std::endl;

	OMNI_Monitor* tmp_mon = omnibus->getMonitor(chan);
	tmp_mon->read_monitor(msgs);
}

void Mko_Monitor::end_thread()
{
	ended = true;
}

void Mko_Monitor::timer_timeout()
{
	Trace T("Mko_Monitor::timer_timeout");

	QVariantList tmp_list;
	{
		QMutexLocker locker(&log_mutex);
		tmp_list = timer_msg_list;
		timer_msg_list.clear();
	}

	if (clients != 0)
	{
		alive_cycles++;
		if ((alive_cycles % 100 ) == 0)
			emit checkAliveSignal();

		T << QString("tmp_list_count %1").arg(tmp_list.count()).toStdString() << std::endl;

		if(!tmp_list.isEmpty())
			emit toLogList(tmp_list);
	}
}	

void Mko_Monitor::setupXChgListener(BaseXChgListener* pListener, bool activeFlag)
{
	auto rec = std::find(listeners.begin(), listeners.end(), pListener);
	bool listenerActive = (rec != listeners.end()); 

	if (!activeFlag && listenerActive)
	{
		// помечаем для сборки в цикле обработки сообщений
		pListener->EnforceFinalization();
	}
	else if (activeFlag && !listenerActive)
	{
		pListener->SetMonitorService(pListenerHelper.get());
		listeners.push_back(pListener);
	}
}

void Mko_Monitor::reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove)
{
	pOKNPKVerifyer->UpdateOKList(oksToAdd, oksToRemove);
}

void Mko_Monitor::add_client()
{
	clients++;
}

void Mko_Monitor::remove_client()
{
	clients--;
}

void Mko_Monitor::setRetrievedFlag( bool flag )
{
	retrieved_flag = flag;
}

bool Mko_Monitor::getRetrievedFlag()
{
	return retrieved_flag;
}

void Mko_Monitor::setOnboardTimeTicking( bool active )
{
	onboardTimeTicking = active;
	if (onboardTimeTicking)
		return;

	//save current offset
	LARGE_INTEGER current;
	QueryPerformanceCounter(&current);
	latestOnboardTimestamp.QuadPart = current.QuadPart - latestOnboardTimestamp.QuadPart;
}

bool Mko_Monitor::configMCANPK( const QVariantList& cmdToAdd, const QVariantList& cmdToRemove )
{
	try
	{
		pMCANPKListener->UpdateConfiguration(cmdToAdd, cmdToRemove);
		return true;
	}
	catch(const std::exception& e)
	{
		sendToProtocol(QVariantList() <<\
			QString("Ошибка обновления конфигурации НПК КС: %1").arg(e.what()));
		return false;
	}
}

int Mko_Monitor::setupMkoXChgWatch(int _line, int _addr, int _saddr, 
	double _timeStart, double _timeEnd, double _waitTime, 
	const QVariantList& _dataWords, bool _rxFlag, int _swd)
{
	DataXChgListener* newListener = new DataXChgListener(allocXChgId(), false);
	newListener->setup(_line, _addr, _saddr, _dataWords, _rxFlag);
	newListener->setupTimeBoundaries(_timeStart, _timeEnd, _waitTime);
	newListener->setupAwaitedSWD(_swd);

	activeXChgWatchers[newListener->getId()] = newListener;
	connect(newListener, SIGNAL(Completed(BaseXChgListener*)),
		this, SLOT(onExchangeCompleted(BaseXChgListener*)), Qt::DirectConnection);

	setupXChgListener(newListener, true);

	return newListener->getId();
}

bool Mko_Monitor::terminateMkoXChgWatch( int xchId, XChgMon::XChgState* outState )
{
	auto xchgIt = activeXChgWatchers.find(xchId);
	if (xchgIt == activeXChgWatchers.cend())
	{
		if (outState != nullptr)
			*outState = XChgMon::XS_Invalid;
		return false;
	}

	BaseXChgListener* listener = xchgIt->second;
	setupXChgListener(listener, false);

	if (completedXChgResults.find(xchId) == completedXChgResults.cend())
		throw std::logic_error("Дублирующийся идентификатор обмена");

	activeXChgWatchers.erase(xchId);
	
	if (outState != nullptr)
		*outState = listener->getCurrentState();

	completedXChgResults[xchId] = listener->getCurrentState();

	QVariantList xchgResult;
	xchgResult.append( QString("Завершен мониторинг обмена #%1. Результат: %2")\
		.arg(xchId).arg(XChgMon::XChgStateNameResolver::getStateDescr(listener->getCurrentState())) );
	for (auto it = listener->getMatchedMessages().begin(); 
		it != listener->getMatchedMessages().end(); ++it)
	{
		QString tmpStr = QString("(%1/%2/%3), СД")\
			.arg(it->time_stamp.c_str()).arg(it->addr).arg(it->saddr);
		for (auto it2 = it->words.begin(); 
			it2 != it->words.end(); ++it2)
		{
			tmpStr += QString(" %1").arg(it2->toUInt(), 4, 16, QChar('0'));
		}

		xchgResult.append(tmpStr);
	}
	sendToLog(xchgResult, ClientMessage::msgOther);

	listener->disconnect();
	listener->deleteLater();

	return true;
}

void Mko_Monitor::onExchangeCompleted( BaseXChgListener* listener )
{
	terminateMkoXChgWatch(listener->getId(), nullptr);
}

int Mko_Monitor::allocXChgId()
{
	return latestXChgId++;
}

XChgMon::XChgState Mko_Monitor::getXChgState( int id )
{
	auto it = completedXChgResults.find(id);
	if (it != completedXChgResults.end())
		return it->second;

	auto it2 = activeXChgWatchers.find(id);
	if (it2 != activeXChgWatchers.end())
		return it2->second->getCurrentState();

	return XChgMon::XS_Invalid;
}

void Mko_Monitor::getOnboardTimeStamp( double* time )
{
	*time = onboardTimeStamp();
}

void Mko_Monitor::setupTPOWatcher(bool activeFlag)
{
	pTpoWatcher->SetActive(activeFlag);
}

void Mko_Monitor::setupOKsWatcher(bool activeFlag)
{
	pNPKDataReciever->SetActive(activeFlag);
	pOKNPKVerifyer->SetActive(activeFlag);
}

QVariantList Mko_Monitor::getMArray_MBK04( const int arrayID, const double timeAt )
{
	return getMArray<BU_Data::MBK04MArraySnapshot>(&mbk04ArrayStates, arrayID, timeAt);
}

QVariantList Mko_Monitor::getMArray_MKO( const int arrayID, const double timeAt )
{
	return getMArray<BU_Data::MkoMArraySnapshot>(&mkoArrayStates, arrayID, timeAt);
}

int Mko_Monitor::getOKRawWord(const int okId)
{
	BU_Data::MkoOKSnapshot::Ptr sshot = okStates.Current();
	if (sshot == nullptr)
		throw std::runtime_error("Массив ОК с заданной отметкой времени не зарегистрирован");
	try
	{
		return sshot->getOKRawWord(okId);
	}
	catch (const BU_Data::OkSnapshotException&)
	{
		return -1;
	}
}

QVariantList Mko_Monitor::getOKs_MKO( const QVariantList& okIDs, const double timeAt )
{
	BU_Data::MkoOKSnapshot::Ptr sshot = (timeAt < 0) ? okStates.Current() : okStates.Get(timeAt);

	if (sshot == nullptr)
		throw std::runtime_error("Массив ОК с заданной отметкой времени не зарегистрирован");

	QVariantList ret;
	std::transform(okIDs.constBegin(), okIDs.constEnd(), std::back_inserter(ret),
		[&sshot](const QVariant& okID) -> QVariant
		{
			try
			{
				return sshot->getOK(okID.toUInt());
			}
			catch (const BU_Data::OkSnapshotException&)
			{
				return QVariant();
			}
		});

	return ret;
}

bool Mko_Monitor::configMCAOkNPK( const QVariantList& oksToAdd, const QVariantList& oksToRemove )
{
	try
	{
		for (auto it = oksToAdd.constBegin(); it != oksToAdd.constEnd(); ++it)
		{
			QVariantList elem = it->toList();
			if (elem.length() != 2)
				throw std::invalid_argument("Неверный формат данных (1)");

			int okId = elem.at(0).toInt();
			int okForbiddenValue = elem.at(1).toInt();

			OK_KVPAIR newOkNPK = OK_KVPAIR(okId, okForbiddenValue);

			auto existOkNPKIt = std::find(buOkNPKList.cbegin(), buOkNPKList.cend(), newOkNPK);
			if (existOkNPKIt == buOkNPKList.cend())
				buOkNPKList.push_back(newOkNPK);
		}

		if (!oksToRemove.empty())
		{
			// неинициализированный QVariant() как единственное значение - флаг очистки списка
			if (!oksToRemove.at(0).isValid())
			{
				buOkNPKList.clear();
				return true;
			}

			for (auto it = oksToRemove.constBegin(); it != oksToRemove.constEnd(); ++it)
			{
				QVariantList elem = it->toList();
				if (elem.length() != 2)
					throw std::invalid_argument("Неверный формат данных (2)");

				int okId = elem.at(0).toInt();
				int okForbiddenValue = elem.at(1).toInt();

				OK_KVPAIR newOkNPK = OK_KVPAIR(okId, okForbiddenValue);

				buOkNPKList.remove(newOkNPK);
			}
		}
		return true;
	}
	catch (const std::exception& e)
	{
		sendToProtocol(QVariantList() <<\
			QString("Ошибка обновления конфигурации НПК ОК: %1").arg(e.what()));
		return false;
	}
}

bool Mko_Monitor::startCyclogram( const QString& fname, const QVariantList& stepsToRun) 
{
	QString xmlPath = QAxFactory::serverDirPath() + QString("/cyclogram/");
	QString fullPath = xmlPath + fname;

	if (!QFile::exists(fullPath))
		return false;

	if (isRunningCyclogram())
		return false;

	pRunningCyclogram = Cyclogram_LoadFromFile(
		QTextCodec::codecForName("CP1251")->fromUnicode(fullPath).data(),
		pCommitter.get());
	if (!pRunningCyclogram)
		return false;

	pRunningCyclogram->SetExternalInterface(pHelper.get());
	if (!stepsToRun.empty())
		pRunningCyclogram->FilterStages(stepsToRun);

	if (!connect(pRunningCyclogram, SIGNAL(EmitStageMessages(QVariantList)),
		this, SIGNAL(toProtocolList(QVariantList))/*, Qt::DirectConnection*/))
			return false;

	qRegisterMetaType<BUCycle::Cyclogram::STEP_TO_RESULT>("BUCycle::Cyclogram::STEP_TO_RESULT");
	if (!connect(pRunningCyclogram, SIGNAL(Completed(bool, QVariantList, BUCycle::Cyclogram::STEP_TO_RESULT)),
		this, SLOT(onCyclogramCompleted(bool, QVariantList, BUCycle::Cyclogram::STEP_TO_RESULT))/*, Qt::DirectConnection*/))
			return false;

	if (!connect(this, SIGNAL(InitCyclogramSteps()),
		pRunningCyclogram, SLOT(Setup())))
			return false;

	if (!connect(this, SIGNAL(ForceCyclogramStop()),
		pRunningCyclogram, SLOT(ForceStop())))
			return false;

	// Сброс результатов предыдушего запуска
	latestCyclogramResults = false;
	latestCyclogramMessages = QVariantList();
	latestCyclogramStepResults = Cyclogram::STEP_TO_RESULT();

	emit InitCyclogramSteps();
	return true;
}

bool Mko_Monitor::isRunningCyclogram()
{
	return (pRunningCyclogram != nullptr);
}

bool Mko_Monitor::getCyclogramResult(QVariantList& messages)
{
	if (isRunningCyclogram())
	{
		messages = pRunningCyclogram->getMessages();
		return pRunningCyclogram->GetSuccess();
	}

	messages = latestCyclogramMessages;
	return latestCyclogramResults;
}

void Mko_Monitor::onCyclogramCompleted( bool result, QVariantList messages, 
	Cyclogram::STEP_TO_RESULT stepResults )
{
	latestCyclogramResults = result;
	latestCyclogramMessages = messages;
	latestCyclogramStepResults = stepResults;

	QTimer::singleShot(1000, pRunningCyclogram, SLOT(SafeToDelete()));
	pRunningCyclogram = nullptr;
}

bool Mko_Monitor::stopCyclogram()
{
	if (!isRunningCyclogram())
		return false;

	//pRunningCyclogram->ForceStop();
	emit ForceCyclogramStop();
	return true;
}

// FIXME: переделать на листенера
void Mko_Monitor::CheckAwaitedKSs(const SEQ_Handler::MSGLIST& msgs)
{
	Trace T("Mko_Monitor::CheckAwaitedKSs");

	for (SEQ_Handler::MSGLIST::const_iterator it=msgs.begin(); it!=msgs.end(); ++it)
	{
		awaited_map_mutex.lock();
		if (awaited_msgs.contains(it->cwd))
			emit KSFound(it->cwd, it->chan, (QVariantList() << it->words) << it->swd);
		awaited_map_mutex.unlock();

		if((!retrieved_flag) && (it->addr != 1))
		{
			msg_mutex.lock();
			awaited_swd = it->swd;
			awaited_cwd = it->cwd;
			retrieved_flag = true;
			retrieve_wait.wakeAll();
			msg_mutex.unlock();
		}

		//T << QString("listeners_count %1").arg(listeners.count()).toStdString() << std::endl;

		T << QString("receive %1 msg %2 addr %3 subaddr %4 words_count %5 time_stamp %6")
			.arg(it->receive ? "true" : "false")
			.arg(it->msg.c_str())
			.arg(it->addr)
			.arg(it->saddr)
			.arg(it->words.count())
			.arg(it->time_stamp.c_str())
			.toStdString() 
			<< std::endl;
	}
}

void Mko_Monitor::addDebugMessages(QVariantList msgs)
{
	sendToLog(msgs, ClientMessage::msgDebugLogging);
}

bool Mko_Monitor::getCyclogramStepsState(const QVariantList& steps)
{
	if (isRunningCyclogram())
	{
		return pRunningCyclogram->GetStagesSuccess(steps);
	}

	return Cyclogram::GetStagesSuccess(latestCyclogramStepResults, steps);
}

void Mko_Monitor::sendToProtocol(QVariantList messages)
{
	emit toProtocolList(messages);
}

