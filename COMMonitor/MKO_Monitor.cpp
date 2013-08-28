#include "MKO_Monitor.h"
#include "Counters.hpp"
#include "Listeners/OKNPKListener.hpp"
//#include "../crashlib/Trace.h"

int Mko_Monitor::clients = 0;


Mko_Monitor::Mko_Monitor(QObject* parent) : QThread(parent), ended(false), retrieved_flag(true)
{
	omnibus = boost::shared_ptr<OMNIBUS_INTERFACE>(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
	omnibus->addMonitor(CHANNEL_1)->set_msgs_in_row(8);
	omnibus->addMonitor(CHANNEL_2)->set_msgs_in_row(8);
	//connect(&signal_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
	//signal_timer.start(200);

	pTpoWatcher = std::unique_ptr<TPOAnswerListener>(new TPOAnswerListener());
	pNPKDataReciever = std::unique_ptr<NPKDataReciever>(new NPKDataReciever());
	pOKNPKVerifyer = std::unique_ptr<OKNPKVerifyer>(new OKNPKVerifyer(pNPKDataReciever.get()));

	pOKMonitorListener = std::unique_ptr<OKMonitorListener>(
			new OKMonitorListener(&okStates)
		);
	pMBK04_OKMonitorListener = std::unique_ptr<MBK04_OKMonitorListener>(
			new MBK04_OKMonitorListener(&cbkStates)
		);
}

void Mko_Monitor::run()
{
	alive_cycles = 0;
	//Trace T("Mko_Monitor::run");
	//T << "start" << std::endl;
	Counter counter;
	counter.start("мс");
    while(!ended)
	{
		try
		{
			read_chan(CHANNEL_1);
			read_chan(CHANNEL_2);
			if(counter.elapsed() >= 200)
			{
				timer_timeout();
				counter.clear();
				counter.start("мс");
			}
		}
		catch(std::exception& err)
		{
			emit toLog(QString(err.what()));
		}
		catch(...)
		{
			int hhh = 0;//O_o эт че за хня?
			hhh +=1;
		}
	}
	//T << "stop" << std::endl;
}

QString Mko_Monitor::timeStamp()
{
	Trace T("Mko_Monitor::timeStamp");
	OMNI_Monitor* tmp_mon = omnibus->getMonitor(CHANNEL_1);
	QString tmp_str = QString(tmp_mon->timeStamp().c_str());
	T << "time stamp " << tmp_str.toStdString() << std::endl;
	return tmp_str;
}

void Mko_Monitor::read_chan(CHANNELS chan)
{
	Trace T("Mko_Monitor::read_chan");
	T << QString("channel %1").arg(chan).toStdString() << std::endl;

	msg_list tmp_list;
	OMNI_Monitor* tmp_mon = omnibus->getMonitor(chan);
	tmp_mon->read_monitor(tmp_list);
	
	for (msg_list::iterator i=tmp_list.begin(); i!=tmp_list.end(); ++i)
	{
		awaited_map_mutex.lock();
		if (awaited_msgs.contains(i->cwd))
			emit KSFound(i->cwd, i->words);
		awaited_map_mutex.unlock();

		if((!retrieved_flag) && (i->addr != 1))
		{
			msg_mutex.lock();
				awaited_msg.swd = i->swd;
				awaited_msg.cwd = i->cwd;
				retrieved_flag = true;
				retrieve_wait.wakeAll();
			msg_mutex.unlock();
		}
		T << QString("listeners_count %1").arg(listeners.count()).toStdString() << std::endl;
		for(auto itr = listeners.begin(); itr != listeners.end(); ++itr)
		{
			QString msg;
			try
			{
				(*itr)->Commit(*i);
			}
			catch (const NPKException& e)
			{
				emit NPKError(1, e.what());
			}
			catch (const TpoDataException& e)
			{
				emit TpoDataError(e.what());
			}
		}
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

void Mko_Monitor::setupListener(Mko_Monitor::ListenerPtr pListener, bool activeFlag)
{
	auto rec = std::find_if(listeners.begin(), listeners.end(), [&](const ListenerPtr listener)
	{
		return (listener == pListener);
	});

	bool watcherActive = (rec !=  listeners.end()); 

	if (activeFlag && watcherActive)
	{
			listeners.erase(rec);
	}
	else if (!(watcherActive || activeFlag))
	{
			listeners.push_back(pListener);
	}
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
	setupListener(static_cast<ListenerPtr>(pOKMonitorListener.get()), activeFlag);
}

void Mko_Monitor::setupOKs_MBK04Monitor(bool activeFlag)
{
	setupListener(static_cast<ListenerPtr>(pMBK04_OKMonitorListener.get()), activeFlag);
}

void Mko_Monitor::reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove)
{
	pOKNPKVerifyer->UpdateOKList(oksToAdd, oksToRemove);
}

