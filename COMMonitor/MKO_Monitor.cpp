#include "MKO_Monitor.h"
#include "Listeners/OKNPK.h"
//#include "../../Vendor/crashlib/Trace.h"
#include <QTextCodec>
#include <QMutexLocker>
#include <exception>
#include "ListenersCommitter.h"
#include "ResManager.h"
#include "MArrayReader.h"
#include <QDateTime>

#include "UKP/ukp_receiver.h"

int Mko_Monitor::clients = 0;

class MessageDumper : public MonitorListenerInterface, public MonitorServicesConsumer
{
	QFile msg_log;
	unsigned int msg_count;
public:
	MessageDumper(MonitorServicesInterface* _pService) 
		: MonitorServicesConsumer(_pService), msg_count(0)
	{
		QDir dir(QCoreApplication::applicationDirPath() + "/mko_msgs");
		if(!dir.exists())
			dir.mkpath(dir.absolutePath());

		QString tm_log = QString("%1/%2_debug.log").arg(dir.absolutePath())
			.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss"));
		msg_log.setFileName(tm_log);
		msg_log.open(QIODevice::WriteOnly | QIODevice::Text);
	};

	~MessageDumper()
	{
		msg_log.close();
	}

	bool IsFinished() const override { return false; }
	void Commit(const OMNI_msg& mko_msg) override
	{
		msg_log.write(QString("#%1: %2 (%3 words)\n")\
				.arg(++msg_count).arg(mko_msg.msg.c_str()).arg(mko_msg.words.length())\
			.toUtf8());
		if (msg_count % 100 == 0)
			msg_log.flush();

		pService->AppendToLog(
			QVariantList() << mko_msg.receive \
				<< QString(mko_msg.msg.c_str()) \
				<< mko_msg.addr \
				<< mko_msg.saddr \
				<< QVariant(mko_msg.words) \
				<< QString(mko_msg.time_stamp.c_str()) \
				<< mko_msg.chan \
				<< (mko_msg.reserveBus ? 1 : 0) \
				<< mko_msg.cwd \
				<< mko_msg.swd \
				<<( ((mko_msg.errProtocol==1) ? (1 << 0) : 0) \
					+ ((mko_msg.errSync==1) ? (1 << 1) : 0) \
					+ ((mko_msg.errDatacount==1) ? (1 << 2) : 0) \
					+ ((mko_msg.errManchester==1) ? (1 << 3) : 0) \
					+ ((mko_msg.errParity==1) ? (1 << 4) : 0) \
					+ ((mko_msg.errWord==1) ? (1 << 5) : 0) \
					+ ((mko_msg.errRetry==1) ? (1 << 6) : 0) \
					+ ((mko_msg.errSystem==1) ? (1 << 7) : 0) ),
				ClientMessage::msgMkoMessage
			);
	}
};

class TMCI_Listener : public BU_MkoData_ArrayReceiver, public MonitorServicesConsumer
{

	class CurrentReceiver : public ukp_data::TMCI_Array_Receiver
	{
		static const int FRAME_ID = 0x84;
		static const int FRAME_LEN = 0x31;
		static const int FRAME_TYPE = 0x1;

		static const int CURRENT_WORDS = 2;
		static const int CURRENT_ARRAY_OFFSET = 28;

		union CurrentInfo
		{
			float	 currentVal;
			uint16_t raw_data[CURRENT_WORDS];
		};
		static_assert(sizeof(CurrentInfo) == sizeof(uint16_t) * CURRENT_WORDS, 
			"Failed on CurrentInfo!");

		TMCI_Listener* parent;
	public:
		CurrentReceiver(TMCI_Listener* _parent) : parent(_parent)
		{

		}
		void Process(const ukp_data::TMCI_Array* arr) override 
		{ }

		void ProcessFrame(const ukp_data::TMCI_Frame_base* frame) override
		{
			const auto& descr = frame->GetDescr();

			if ((descr.flag != FRAME_TYPE) || (descr.NM != FRAME_ID) ||
				(descr.Dl != FRAME_LEN))
				return;

			FindCurrent(frame->GetData());
		}

		void FindCurrent(const ukp_data::UKP_WORDS& data)
		{
			//assert(data.length() == FRAME_LEN - 1);
			if (data.length() != FRAME_LEN - 1)
				throw std::out_of_range("Неверная длина кадра с током!");

			CurrentInfo curr;
			auto it = data.begin();
			std::advance(it, CURRENT_ARRAY_OFFSET);
			std::copy(it, it + CURRENT_WORDS, &curr.raw_data[0]);

			//std::cout << "FOUND CURRENT: " << curr.currentVal << " amps! " << std::endl;
			parent->AddDebugLog(QString("Ток потребления от УКП: %1 А").arg(curr.currentVal));
		}
	};

	std::unique_ptr<CurrentReceiver> currReceiver;
	ukp_data::Ukp_Dispatcher disp;
public:
	TMCI_Listener(MonitorServicesInterface* _pService) 
		: currReceiver(std::unique_ptr<CurrentReceiver>(new CurrentReceiver(this))),
		  MonitorServicesConsumer(_pService)
	{
		disp.RegisterReceiver(currReceiver.get());
	};

	void ProcessArray(BU_Data::DataArrayId arrType, const double& arrTime,
		const QVariantList& msgData)
	{
		if (arrType != BU_Data::M6)
			return;

		disp.AddDataBlock(msgData);
	};
};

Mko_Monitor::Mko_Monitor(QObject* parent) 
	: QThread(parent), ended(false), 
		latestXChgId(0), pRunningCyclogram(nullptr), latestOnboardTick(-1),
		m_arrayDataHolder(nullptr), okStates(nullptr), m4MessageCount(0),
		alive_cycles(0),
		file_prof(QString("c:/%1_monitor_core_profiler.txt")
			.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss")))
{
	this->setObjectName("Mko_Monitor");
	pHelper = std::unique_ptr<MonCyclogramService>(new MonCyclogramService(this));
	pListenerHelper = std::unique_ptr<MonListenerService>(new MonListenerService(this));

	InitOmniInterface();
	QueryPerformanceFrequency(&referenceFreq);

	try
	{
		//loadConfig(std::string(codec->fromUnicode(descPath)));
		loadArrayConfig();
		auto m4msgs = m_arrayDataHolder->getMessagesForArray(static_cast<int>(BU_Data::M4));
		m4MessageCount = m4msgs.size();
	}
	catch (const std::exception&)
	{
		//MessageBox(0, L"mca_desc.xml not found!", L"Error!", MB_ICONINFORMATION);
		// nothing to do; MBK04 will throw exceptions later
	}

	MKO_Db_Writer* mko_db_writer = new MKO_Db_Writer();
	connect(this, &Mko_Monitor::hasMkoDbData, mko_db_writer, &MKO_Db_Writer::add_message_db);
	connect(this, &Mko_Monitor::bvDbData, mko_db_writer, &MKO_Db_Writer::add_message_bv);
	mko_db_writer->start();

	okStates = new BU_Data::MkoOKsStorage();

	pTpoWatcher = std::unique_ptr<TPOAnswerListener>(new TPOAnswerListener());
	pBU_TimeStamp_Listener = std::unique_ptr<BU_TimeStamp_Listener>(new BU_TimeStamp_Listener(pListenerHelper.get()));
	pPUPS_732_Listener = std::unique_ptr<PUPS_732_Listener>(new PUPS_732_Listener(pListenerHelper.get()));
	pBAO_Listener = std::unique_ptr<BAO_Listener>(new BAO_Listener(pListenerHelper.get()));
	pNPKDataReciever = std::unique_ptr<NPKDataReciever>(new NPKDataReciever());

	pMCANPKListener = std::unique_ptr<MCANPKListener>(new MCANPKListener());

	pOKNPKVerifyer = std::unique_ptr<OKNPKVerifyer>(new OKNPKVerifyer(pNPKDataReciever.get()));

	pBU_OKCollector_Listener = std::unique_ptr<BU_OKCollector_Listener>(
			new BU_OKCollector_Listener(okStates)
		);

	pBU_MBK04Data_Listener = std::unique_ptr<BU_MBK04Data_Listener>(
			new BU_MBK04Data_Listener(&mbk04ArrayStates, pListenerHelper.get(), m_arrayDataHolder.get())
		);

	pTMS_Listener = std::unique_ptr<TMS_Listener>(new TMS_Listener());

	pMessageDumper = std::unique_ptr<MessageDumper>(
		new MessageDumper(pListenerHelper.get())
		);
	
	mko_db_Listener = std::unique_ptr<MKO_DB_Listener>(new MKO_DB_Listener());
	//"d://migrate//projects//env//ServerSide//mca_desc.xml"
	//QString descPath = QAxFactory::serverDirPath() + QString("/mca_desc.xml"); //QCoreApplication::applicationDirPath();
	//QTextCodec* codec = QTextCodec::codecForName("CP1251");

	pBU_MkoData_Listener = std::unique_ptr<BU_MkoData_Listener>(
			new BU_MkoData_Listener(&mkoArrayStates, pListenerHelper.get())
		);

	pTMCI_CurrentParser = std::unique_ptr<BU_MkoData_ArrayReceiver>(
		new TMCI_Listener(pListenerHelper.get())
		);

	listeners.push_back(pMessageDumper.get());
	listeners.push_back(pBU_TimeStamp_Listener.get());
	listeners.push_back(pPUPS_732_Listener.get());
	listeners.push_back(pBAO_Listener.get());
	listeners.push_back(pBU_MBK04Data_Listener.get());
	listeners.push_back(pBU_MkoData_Listener.get());
	listeners.push_back(pBU_OKCollector_Listener.get());
	listeners.push_back(pMCANPKListener.get());
	listeners.push_back(pTMS_Listener.get());
	listeners.push_back(mko_db_Listener.get());

	pTpoWatcher->SetActive(true);
	pNPKDataReciever->SetActive(true);
	pOKNPKVerifyer->SetActive(true);

	pCommitter = std::unique_ptr<ListenersCommitter>(new ListenersCommitter(this, listeners));
#ifdef MULITHREADED_LISTENERS
	pCommitter->start();
#endif

//	startTimer(MSG_POLL_DELAY);
	connect(&log_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
	connect(&log_timer, &QTimer::timeout, this, &Mko_Monitor::mko_db_timer_timeout);
	log_timer.start(KEEP_ALIVE_DELAY);

	connect(pTMS_Listener.get(), SIGNAL(tmChanged(QVariantList)), this, SIGNAL(tmChanged(QVariantList)), Qt::DirectConnection);
	connect(pTMS_Listener.get(), SIGNAL(toProtocolList(QVariantList)), this, SIGNAL(toProtocolList(QVariantList)), Qt::DirectConnection);
}

Mko_Monitor::~Mko_Monitor()
{
	pTpoWatcher->SetActive(false);
	pNPKDataReciever->SetActive(false);
	pOKNPKVerifyer->SetActive(false);

	disconnect(this);

	end_thread();
	DeinitOmniInterface();

	for (auto it = activeXChgWatchers.begin(); it != activeXChgWatchers.end(); ++it)
	{
		delete it->second;
	}

	delete okStates;

#ifdef MULITHREADED_LISTENERS
	pCommitter->quit();
#endif
	pCommitter.reset();
}

void Mko_Monitor::run()
{
	alive_cycles = 0;
	counter.start("мс");
	while(!ended)
	{
		ReadMKOMessages();
		Sleep(MSG_POLL_DELAY);
	}
	//exec();
}

QString Mko_Monitor::timeStamp()
{
	//Trace T("Mko_Monitor::timeStamp");
	if (!omnibus)
		return "<нет подкл.> ";

	OMNI_Monitor* tmp_mon = omnibus->getMonitor();
	QString tmp_str = QString(tmp_mon->timeStamp().c_str());
	if (latestOnboardTick > -1)
		tmp_str += tickToTime(latestOnboardTick);
	//T << "time stamp " << tmp_str.toStdString() << std::endl;
	return tmp_str;
}

void Mko_Monitor::sendToLog(const QVariantList& singleMessageContents, ClientMessage::MsgTypes type)
{
	QMutexLocker locker(&log_mutex);
	QVariantList tmp;
	tmp << static_cast<int>(type) << singleMessageContents;
	//while(tmp.count() < 11)
	//	tmp << 0;

	timer_msg_list.append(QVariant(tmp));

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
	throw std::runtime_error("not supported!");
}

void Mko_Monitor::get_messages(SEQ_Handler::MSGLIST& msgs)
{
	if (!omnibus)
	{
		sendToLog(QVariantList() << "Монитор не инициализирован!", ClientMessage::msgWarning);
		return;
	}

	OMNI_Monitor* tmp_mon = omnibus->getMonitor();
	tmp_mon->fetch_all_chans(msgs);

	if (omnibus2 != OMNI_PTR())
	{
		tmp_mon = omnibus2->getMonitor();
		tmp_mon->fetch_all_chans(msgs);
	}

}

void Mko_Monitor::end_thread()
{
	ended = true;
}

void Mko_Monitor::timer_timeout()
{
	CallProfiler pf_timer(&file_prof, "timer_timeout", 100000);

	QVariantList tmp_list;
	{
		QMutexLocker locker(&log_mutex);
		tmp_list.swap(timer_msg_list);
	}

	if (clients != 0)
	{
		alive_cycles++;
		if ((alive_cycles % 100 ) == 0)
		{
			CallProfiler pf_timer(&file_prof, "emit checkAliveSignal", 100000);
			emit checkAliveSignal();
		}

		if(!tmp_list.isEmpty())
		{
			tmp_list.push_back(QVariant(QVariantList() << static_cast<int>(ClientMessage::msgDebugLogging) << ("===================================================== "+timeStamp())  ));
			{
				CallProfiler pf_timer(&file_prof, "emit toLogList", 100000);
				emit toLogList(tmp_list);
			}
		}
	}
}	

int Mko_Monitor::add_client()
{
	return clients++;
}

int Mko_Monitor::remove_client()
{
	return clients--;
}

// FIXME: переделать на листенера
void Mko_Monitor::CheckAwaitedKSs(const SEQ_Handler::MSGLIST& msgs)
{
	//Trace T("Mko_Monitor::CheckAwaitedKSs");

	for (SEQ_Handler::MSGLIST::const_iterator it=msgs.begin(); it!=msgs.end(); ++it)
	{
		bool _flag = false;
		{
			QMutexLocker lock(&awaited_map_mutex);
			if (!awaited_msgs.isEmpty())
				_flag = awaited_msgs.contains(it->cwd);
		}
		if (_flag)
		{
			CallProfiler pf_timer(&file_prof, "emit KSFound", 2000);
			emit KSFound(it->cwd, it->chan, (QVariantList() << it->words), it->swd);
		}

		//T << QString("listeners_count %1").arg(listeners.count()).toStdString() << std::endl;

		//T << QString("receive %1 msg %2 addr %3 subaddr %4 words_count %5 time_stamp %6")
		//	.arg(it->receive ? "true" : "false")
		//	.arg(it->msg.c_str())
		//	.arg(it->addr)
		//	.arg(it->saddr)
		//	.arg(it->words.count())
		//	.arg(it->time_stamp.c_str())
		//	.toStdString() 
		//	<< std::endl;
	}
}

void Mko_Monitor::addDebugMessages(QVariantList msgs)
{
	sendToLog(msgs, ClientMessage::msgDebugLogging);
}

void Mko_Monitor::sendToProtocol(QVariantList messages)
{
	CallProfiler pf_timer(&file_prof, "emit toProtocolList", 2000);
	emit toProtocolList(messages);
}

void Mko_Monitor::loadArrayConfig()
{
	auto rl = ResourceLoader();

	const char* pDataRes = static_cast<const char*>\
		(rl.GetResourcePtr(L"IDR_FRAME_FORMAT", L"FRAME_FORMAT"));
	if (!pDataRes)
		throw std::runtime_error("FRAME_FORMAT is missing!");

	int size = rl.GetResourceSize(L"IDR_FRAME_FORMAT", L"FRAME_FORMAT") / sizeof(char);

	std::stringstream dataStream;
	dataStream.write(pDataRes, size);

	m_arrayDataHolder.reset(new MArrayReader());
	m_arrayDataHolder->load(dataStream);
}

void Mko_Monitor::loadArrayConfig(const std::string& path)
{
	m_arrayDataHolder.reset(new MArrayReader());
	m_arrayDataHolder->load(std::string(path));
}

void Mko_Monitor::timerEvent(QTimerEvent *event)
{
	ReadMKOMessages();
}

void Mko_Monitor::ReadMKOMessages()
{
	try
	{
		//if(counter.elapsed() >= KEEP_ALIVE_DELAY)
		//{
		//	timer_timeout();
		//	counter.clear();
		//	counter.start("мс");
		//}
		SEQ_Handler::MSGLIST msgs;


		{
			CallProfiler pf_timer(&file_prof, "get_messages from omnibus", 20000);
			get_messages(msgs);
		}
		//read_chan(CHANNEL_1, msgs);
		//read_chan(CHANNEL_2, msgs);

		if (msgs.empty())
			return;

		// упорядочиваем по реальному времени регистрации
		//msgs.sort([](const OMNI_msg& l, const OMNI_msg& r)
		//{
		//	return l.raw_time_stamp < r.raw_time_stamp;	
		//});

		//for (SEQ_Handler::MSGLIST::iterator i=msgs.begin(); i!=msgs.end(); ++i)
		//{
		//	pCommitter->push_msg(*i);
		//}
		pCommitter->push_msgs(msgs);
#ifndef MULITHREADED_LISTENERS
		pCommitter->ProcessMessages();
#endif
		CheckAwaitedKSs(msgs);
		//addDebugMessages(QVariantList() << QVariant(QString("read_mko %1").arg(msgs.size())));
		//emit ProcessMessages();
	}
	catch(const OMNI_MON_Error& mon_err)
	{
		switch (mon_err.reason)
		{
		case OMNI_MON_Error::Mon_BufferFull:
		case OMNI_MON_Error::Mon_BufferHalted:
		case OMNI_MON_Error::Mon_OtherHardFailure:
			sendToLog(QVariantList() << mon_err.what(), ClientMessage::msgWarning);
			DeinitOmniInterface();
			InitOmniInterface();
		}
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

void Mko_Monitor::InitOmniInterface()
{
//	omnibus = std::unique_ptr<OMNIBUS_INTERFACE>(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
	omnibus = OMNI_PTR(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
	omnibus->addMonitor();
	try
	{
		omnibus2 = OMNI_PTR(new OMNIBUS_INTERFACE(CARD_2, CORE_2));
		omnibus2->addMonitor();
	}
	catch (std::exception)
	{
	}
}

void Mko_Monitor::DeinitOmniInterface()
{
	omnibus->removeMonitor();
	omnibus.reset();

	if (omnibus2 != OMNI_PTR())
	{
		omnibus2->removeMonitor();
		omnibus2.reset();
	}
}

void Mko_Monitor::reset_monitor()
{
	DeinitOmniInterface();
	InitOmniInterface();
}

void Mko_Monitor::onNewPUPS(int pups)
{
	CallProfiler pf_timer(&file_prof, "emit newPUPS", 2000);
	emit newPUPS(pups);
}

void Mko_Monitor::onBvDbData(long long msk, int tickId, QDateTime utcTime)
{
	emit bvDbData(msk, tickId, utcTime);
}


void Mko_Monitor::onNewBAOData(QString name, int com_code)
{
	CallProfiler pf_timer(&file_prof, "emit onNewBAOData", 2000);
	if (type_BAO)
	{
		work_bao = QCoreApplication::applicationDirPath() + "/work_BAO_Pr.ini";
	}
	else
	{
		work_bao = QCoreApplication::applicationDirPath() + "/work_BAO_4OO.ini";
	}
	
	QSettings list_work_bao(work_bao, QSettings::IniFormat);
//	list_work_bao.remove("");
	if (warm_BAO)
		list_work_bao.beginGroup("warm");
	else
		list_work_bao.beginGroup("cold");
	list_work_bao.setValue(name, com_code);
	list_work_bao.endGroup();

	emit newBAOData(name, com_code);
}

void Mko_Monitor::setBAOFlags(bool flag, bool warm)
{
	warm_BAO = warm;
	pBAO_Listener.get()->setBAOFlags_control(flag, warm);
}
void Mko_Monitor::setBAOType(bool bao_type)
{
	type_BAO = bao_type;
	pBAO_Listener.get()->set_type_BAO(bao_type);
}

void Mko_Monitor::updateCBKConfig(const QVariantList& words)
{
	cbk_config = words;
}

QVariantList Mko_Monitor::getCBKConfig() const
{
	return cbk_config;
}

void Mko_Monitor::getPanelNames(QStringList& panel_list)
{
	pTMS_Listener.get()->getPanelNames(panel_list);
}

void Mko_Monitor::mko_db_timer_timeout()
{
	std::vector<MsgFromMonitorDB> tmp_msg = mko_db_Listener->get_mko_msg_list();
	if (tmp_msg.size() > 0)
		emit hasMkoDbData(tmp_msg);
}