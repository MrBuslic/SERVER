#include "MKO_Monitor.h"
#include "Counters.hpp"
#include "Listeners/OKNPK.h"
#include "../../Vendor/crashlib/Trace.h"
#include <QAxFactory>
#include <QTextCodec>
#include <QAtomicInt>

#include "Cycle/CycleCore.h"

using namespace BUCycle;

class MonCyclogramInterface : public BUCycle::ILineAccessor
{
public:
	MonCyclogramInterface(Mko_Monitor* parent)
		: pParent(parent) {	}

	void setupListener(BaseXChgListener* pListener, bool state) override
	{
		pParent->setupXChgListener(pListener, state);
	}

	QVariantList getOkValues(const QVariantList& ids) override
	{
		return pParent->getOKs_MKO(ids,
			static_cast<double>(pParent->latestOnboardTick) * 4 - 1);
	}

	QVariantList getArray(const BU_Data::DataArrayId arrId) override
	{
		return pParent->getMArray_MKO(static_cast<int>(arrId), 
			static_cast<double>(pParent->latestOnboardTick) * 4 - 1);
	}

private:
	Mko_Monitor* pParent;
};

int Mko_Monitor::clients = 0;

Mko_Monitor::Mko_Monitor(QObject* parent) 
	: QThread(parent), ended(false), retrieved_flag(true), 
	latestXChgId(0), pRunningCyclogram(nullptr), latestOnboardTick(-1)
{
	omnibus = boost::shared_ptr<OMNIBUS_INTERFACE>(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
	omnibus->addMonitor(CHANNEL_1)->set_msgs_in_row(8);
	omnibus->addMonitor(CHANNEL_2)->set_msgs_in_row(8);

	QueryPerformanceFrequency(&referenceFreq);

	pTpoWatcher = std::unique_ptr<TPOAnswerListener>(new TPOAnswerListener());
	pBU_TimeStamp_Listener = std::unique_ptr<BU_TimeStamp_Listener>(new BU_TimeStamp_Listener());
	pNPKDataReciever = std::unique_ptr<NPKDataReciever>(new NPKDataReciever());

	pMCANPKListener = std::unique_ptr<MCANPKListener>(new MCANPKListener());

	pOKNPKVerifyer = std::unique_ptr<OKNPKVerifyer>(new OKNPKVerifyer(pNPKDataReciever.get()));

	pBU_OKCollector_Listener = std::unique_ptr<BU_OKCollector_Listener>(
			new BU_OKCollector_Listener(&okStates)
		);

	pBU_MBK04Data_Listener = std::unique_ptr<BU_MBK04Data_Listener>(
			new BU_MBK04Data_Listener(&mbk04ArrayStates)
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
			new BU_MkoData_Listener(&mkoArrayStates)
		);

	// TODO: hedger: use BlockingQueuedConnection? 
	connect(pBU_TimeStamp_Listener.get(), SIGNAL(timeTick(int, QDateTime)),
		this, SLOT(onTimeTick(int, QDateTime)), Qt::DirectConnection);
	setupListener(pBU_TimeStamp_Listener.get(), true);

	connect(pBU_MBK04Data_Listener.get(), SIGNAL(getTime(double*)),
		this, SLOT(getOnboardTimeStamp(double*)), Qt::DirectConnection);
	setupListener(pBU_MBK04Data_Listener.get(), true);

	connect(pBU_MkoData_Listener.get(), SIGNAL(getTime(double*)),
		this, SLOT(getOnboardTimeStamp(double*)), Qt::DirectConnection);
	setupListener(pBU_MkoData_Listener.get(), true);

	setupListener(pBU_OKCollector_Listener.get(), true);
	setupListener(pMCANPKListener.get(), true);

	pHelper = new MonCyclogramInterface(this);
}

Mko_Monitor::~Mko_Monitor()
{
	delete pHelper;

	setupListener(pBU_TimeStamp_Listener.get(), false);
	setupListener(pBU_MBK04Data_Listener.get(), false);
	setupListener(pBU_MkoData_Listener.get(), false);

	setupListener(pBU_OKCollector_Listener.get(), false);
	setupListener(pMCANPKListener.get(), false);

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
		toLogList(QVariantList() << QString("Шаг БВ = %1 (№%2, +%3 мс, UTC %4)")\
			.arg(tickToTime(newTime)).arg(newTime).arg(step * 1000.0)\
			.arg(newUTCTime.toString("yyyy.MM.dd hh:mm:ss")));
	}
	else
	{
		toLogList(QVariantList() << QString("Первый шаг БВ = %1 (№%2)")\
			.arg(tickToTime(newTime)).arg(newTime));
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

class ListenersCommiter : public QThread
{
	//Mko_Monitor::msg_list msgs_1;
	static const int MSG_POLLING_DELAY = 50; // in ms
	Mko_Monitor::msg_list msgs_1;
	Mko_Monitor* mmon;
	QLinkedList<Mko_Monitor::ListenerPtr>& listeners;
	QAtomicInt run_it;
public:
	void push_msg(const Mko_Monitor::msg_list::value_type& msg_1) 
	{
		msgs_1.push_back(msg_1);
	}
	void reset()
	{
		run_it = 0;
	}
	ListenersCommiter(Mko_Monitor* mon, QLinkedList<Mko_Monitor::ListenerPtr>& extern_listeners) : mmon(mon), listeners(extern_listeners)
	{
		run_it = 1;
	}
protected:
	void run()
	{
		while(run_it == 1)
		{
			if(msgs_1.empty())
			{
				Sleep(MSG_POLLING_DELAY);
				//this->yieldCurrentThread();

				continue;
			}
			OMNI_msg msg_1 = msgs_1.front();
			msgs_1.pop_front();

			for(auto itr = listeners.begin(); itr != listeners.end(); ++itr)//todo Проверить не нужна ли защита
			{
				static QTextCodec* codec = QTextCodec::codecForName("CP1251");
				try
				{
					(*itr)->Commit(msg_1);
				}
				catch (const NPKException& e)
				{
					mmon->sendNPK(e);
				}
				catch (const TpoDataException& e)
				{
					mmon->sendTpoDataError(e);
				}
				catch (const ListenerMessage& msg)
				{
					mmon->sendToLog(QVariantList() 
						<< "МОНИТОР МКО: сообщение от обработчика сообщений:"
						<< QString::fromLocal8Bit(msg.what()));
				}
				catch (const std::exception& other)
				{
					mmon->sendToLog(QVariantList() 
						<< "МОНИТОР МКО: ошибка при обработке сообщений:"
						<< QString::fromLocal8Bit(other.what()));
				}
			}
		}
	}
};

void Mko_Monitor::run()
{
	alive_cycles = 0;
	//Trace T("Mko_Monitor::run");
	//T << "start" << std::endl;
	Counter counter;
	counter.start("мс");
	ListenersCommiter commiter(this, listeners);
	commiter.start();
	while(!ended)
	{
		try
		{
			read_chan(CHANNEL_1, &commiter);
			read_chan(CHANNEL_2, &commiter);
			if(counter.elapsed() >= 200)
			{
				timer_timeout();
				counter.clear();
				counter.start("мс");
			}
			Sleep(MSG_POLL_DELAY);
		}
		catch(const std::exception& err)
		{
			emit toLogList(QVariantList() << err.what());
		}
		catch(...)
		{
			emit toLogList(QVariantList() << "НЕИЗВЕСТНОЕ ИСКЛЮЧЕНИЕ!");
		}
	}
	//T << "stop" << std::endl;
	commiter.reset();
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
void Mko_Monitor::sendToLog(const QVariantList& err_list)
{
	emit toLogList(err_list);
};

void Mko_Monitor::read_chan(CHANNELS chan, ListenersCommiter* commiter)
{
	Trace T("Mko_Monitor::read_chan");
	T << QString("channel %1").arg(chan).toStdString() << std::endl;

	SEQ_Handler::MSGLIST tmp_list;
	OMNI_Monitor* tmp_mon = omnibus->getMonitor(chan);
	tmp_mon->read_monitor(tmp_list);
	
	for (SEQ_Handler::MSGLIST::iterator i=tmp_list.begin(); i!=tmp_list.end(); ++i)
	{
		awaited_map_mutex.lock();
		if (awaited_msgs.contains(i->cwd))
			emit KSFound(i->cwd, i->chan, (QVariantList() << i->words) << i->swd);
		awaited_map_mutex.unlock();

		if((!retrieved_flag) && (i->addr != 1))
		{
			msg_mutex.lock();
				awaited_swd = i->swd;
				awaited_cwd = i->cwd;
				retrieved_flag = true;
				retrieve_wait.wakeAll();
			msg_mutex.unlock();
		}
		
		T << QString("listeners_count %1").arg(listeners.count()).toStdString() << std::endl;
		commiter->push_msg(*i);
/*
		for(auto itr = listeners.begin(); itr != listeners.end(); ++itr)
		{
			QString msg;
			static QTextCodec* codec = QTextCodec::codecForName("CP1251");
			try
			{
				(*itr)->Commit(*i);
			}
			catch (const NPKException& e)
			{
				emit NPKError(static_cast<int>(e.npkCode()), e.what());
			}
			catch (const TpoDataException& e)
			{
				emit TpoDataError(e.what());
			}
			catch (const ListenerMessage& msg)
			{
				emit toLogList(QVariantList() 
					<< "МОНИТОР МКО: сообщение от обработчика сообщений:"
					<< QString::fromLocal8Bit(msg.what()));
			}
			catch (const std::exception& other)
			{
				emit toLogList(QVariantList() 
					<< "МОНИТОР МКО: ошибка при обработке сообщений:"
					<< QString::fromLocal8Bit(other.what()));
			}
		}
*/		
		T << QString("receive %1 msg %2 addr %3 subaddr %4 words_count %5 time_stamp %6")
			.arg(i->receive ? "true" : "false")
			.arg(i->msg.c_str())
			.arg(i->addr)
			.arg(i->saddr)
			.arg(i->words.count())
			.arg(i->time_stamp.c_str())
			.toStdString() 
		<< std::endl;
		timer_msg_list.push_back(QVariantList() << i->receive << QString(i->msg.c_str()) 
			<< i->addr << i->saddr << QVariant(i->words) << QString(i->time_stamp.c_str()));
	}
}

void Mko_Monitor::end_thread()
{
	ended = true;
}

void Mko_Monitor::timer_timeout()
{
	Trace T("Mko_Monitor::timer_timeout");
	QVariantList tmp_list = timer_msg_list;
	timer_msg_list.clear();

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
	bool watcherActive = (rec != listeners.end()); 

	if (!activeFlag && watcherActive)
	{
			disconnect(pListener, SIGNAL(getTime(double*)),
				this, SLOT(getOnboardTimeStamp(double*)));

			listeners.erase(rec);
	}
	else if (activeFlag && !watcherActive)
	{
			connect(pListener, SIGNAL(getTime(double*)),
				this, SLOT(getOnboardTimeStamp(double*)), Qt::DirectConnection);

			listeners.push_back(pListener);
	}
}

void Mko_Monitor::setupListener(Mko_Monitor::ListenerPtr pListener, bool activeFlag)
{
	auto rec = std::find(listeners.begin(), listeners.end(), pListener);
	bool watcherActive = (rec != listeners.end()); 

	if (!activeFlag && watcherActive)
	{
			listeners.erase(rec);
	}
	else if (activeFlag && !watcherActive)
	{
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
		toLogList(QVariantList() << "Ошибка обновления конфигурации НПК КС" << e.what());
		return false;
	}
}

int Mko_Monitor::setupMkoXChgWatch(int _line, int _addr, int _saddr, 
	double _timeStart, double _timeEnd, double _waitTime, 
	const QVariantList& _dataWords, bool _rxFlag)
{
	DataXChgListener* newListener = new DataXChgListener(allocXChgId(), false);
	newListener->setup(_line, _addr, _saddr, _dataWords, _rxFlag);
	newListener->setupTimeBoundaries(_timeStart, _timeEnd, _waitTime);

	activeXChgWatchers[newListener->getId()] = newListener;
	connect(newListener, SIGNAL(Completed(BaseXChgListener*)),
		this, SLOT(onExchangeCompleted(BaseXChgListener*)));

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

	assert(completedXChgResults.find(xchId) == completedXChgResults.cend());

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
	toLogList(xchgResult);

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

void Mko_Monitor::setupMCANPK( bool activeFlag )
{
	setupListener(static_cast<ListenerPtr>(pMCANPKListener.get()), activeFlag);
}

void Mko_Monitor::setupTPOWatcher(bool activeFlag)
{
	setupListener(static_cast<ListenerPtr>(pTpoWatcher.get()), activeFlag);
}

void Mko_Monitor::setupOKsWatcher(bool activeFlag)
{
	setupListener(static_cast<ListenerPtr>(pNPKDataReciever.get()), activeFlag);
	setupListener(static_cast<ListenerPtr>(pOKNPKVerifyer.get()), activeFlag);
}

void Mko_Monitor::setupOKsMonitor(bool activeFlag)
{
	setupListener(static_cast<ListenerPtr>(pBU_OKCollector_Listener.get()), activeFlag);
}

void Mko_Monitor::setupMBK04Monitor(bool activeFlag)
{
	setupListener(static_cast<ListenerPtr>(pBU_MBK04Data_Listener.get()), activeFlag);
}

void Mko_Monitor::setupMKOArrayMonitor( bool activeFlag )
{
	setupListener(static_cast<ListenerPtr>(pBU_MkoData_Listener.get()), activeFlag);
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
		throw std::exception("Массив ОК с заданной отметкой времени не зарегистрирован");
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
		throw std::exception("Массив ОК с заданной отметкой времени не зарегистрирован");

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
		toLogList(QVariantList() << "Ошибка обновления конфигурации НПК ОК: " << e.what());
		return false;
	}
}

bool Mko_Monitor::startCyclogram( const QString& fname, const QVariantList& stepsToRun )
{
	QString xmlPath = QAxFactory::serverDirPath() + QString("/cyclogram/");
	QString fullPath = xmlPath + fname;

	if (!QFile::exists(fullPath))
		return false;

	if (isRunningCyclogram())
		return false;

	pRunningCyclogram = Cyclogram_LoadFromFile(
		QTextCodec::codecForName("CP1251")->fromUnicode(fullPath).data()
		);
	if (!pRunningCyclogram)
		return false;

	pRunningCyclogram->SetExternalInterface(pHelper);
	if (!stepsToRun.empty())
		pRunningCyclogram->FilterStages(stepsToRun);

	pRunningCyclogram->Setup();
	if (!connect(pRunningCyclogram, SIGNAL(EmitStageMessages(QVariantList)),
		this, SIGNAL(toProtocolList(QVariantList))))
			return false;

	return (connect(pRunningCyclogram, SIGNAL(Completed(bool, QVariantList)),
		this, SLOT(onCyclogramCompleted(bool, QVariantList))));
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
		return pRunningCyclogram->getSuccess();
	}

	messages = latestCyclogramMessages;
	return latestCyclogramResults;
}

void Mko_Monitor::onCyclogramCompleted( bool result, QVariantList messages )
{
	latestCyclogramResults = result;
	latestCyclogramMessages = messages;

	pRunningCyclogram->deleteLater();
	pRunningCyclogram = nullptr;
}

bool Mko_Monitor::stopCyclogram()
{
	if (!isRunningCyclogram())
		return false;

	pRunningCyclogram->ForceStop();
	return true;
}

