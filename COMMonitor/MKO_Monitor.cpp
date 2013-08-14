#include "MKO_Monitor.h"
#include "Counters.hpp"
#include "Listeners/OKNPKListener.hpp"
//#include "../crashlib/Trace.h"

int Mko_Monitor::clients = 0;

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
		QMap<int, AWAITED_MSG>::iterator awaited_itr = awaited_msgs.find(i->cwd);
		if (awaited_itr != awaited_msgs.end())
		{
			awaited_itr->flag++;
			awaited_itr->data << QVariant(i->words);
		}
		awaited_map_mutex.unlock();

		if((!retrieved_flag) && (i->get_addr() != 1))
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
			int code = (*itr)->Commit(*i, msg);
			if(code == 1)
				emit NPKError(code, msg);
			if(code == 2)
				emit TpoDataError(msg);
		}
		T << QString("receive %1 msg %2 addr %3 subaddr %4 words_count %5 time_stamp")
			.arg(i->receive ? "true" : "false")
			.arg(i->msg.c_str())
			.arg(i->get_addr())
			.arg(i->get_subaddr())
			.arg(i->words.count())
			.arg(i->time_stamp.c_str())
			.toStdString() 
		<< std::endl;
		timer_msg_list.push_back(QVariantList() << i->receive << QString(i->msg.c_str()) << i->get_addr() << i->get_subaddr() << QVariant(i->words) << QString(i->time_stamp.c_str()));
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

void Mko_Monitor::addOKsWatchers(const QVariantList& oks)
{
	Trace T("Mko_Monitor::addOKsWatchers");
	T << QString("listeners_count %1").arg(listeners.count()).toStdString() << std::endl;
	//Проверить есть ли обработчики
	auto rec = std::find_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 1;
	});
	;
	//Если нет создать обработчики
	if(rec == listeners.end())
	{
		//T << "no find listeners (ID == 1)" << std::endl;
		listeners.push_back(std::shared_ptr<MonitorListener>(new NPKDataReciever()));
		rec = listeners.begin() + listeners.size() - 1; 
	}

	//Проверить есть ли обработчики
	auto ver = std::find_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 2;
	});
		
	//Если нет создать обработчики
	if(ver == listeners.end())
	{
		T << "no find listeners (ID == 2)" << std::endl;
		listeners.push_back(std::shared_ptr<MonitorListener>(new OKNPKVerifyer(oks, dynamic_cast<NPKDataReciever*>((*rec).get()))));
	}
}

void Mko_Monitor::resetOKsWatchers()
{
	Trace T("Mko_Monitor::resetOKsWatchers");
	T << QString("listeners count (ID == 1 before) %1").arg(listeners.count()).toStdString() << std::endl;

	listeners.erase(std::remove_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 1;
	}), listeners.end());

	T << QString("listeners count (ID == 1 after) %1").arg(listeners.count()).toStdString() << std::endl;
	T << QString("listeners count (ID == 1 before) %1").arg(listeners.count()).toStdString() << std::endl;

	listeners.erase(std::remove_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 2;
	}), listeners.end());

	//T << QString("listeners count (ID == 2 after) %1").arg(listeners.count()).toStdString() << std::endl;
}

void Mko_Monitor::addTPOWatcher()
{
	Trace T("Mko_Monitor::addTPOWatcher");
	T << QString("listeners count (ID == 3 before) %1").arg(listeners.count()).toStdString() << std::endl;

	auto rec = std::find_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 3;
	});

	
	//Если нет создать обработчики
	if(rec == listeners.end())
	{
		T << "no find listeners (ID == 3)" << std::endl;
		listeners.push_back(std::shared_ptr<MonitorListener>(new TPOAnswerListener()));
	}

	T << QString("listeners count (ID == 3 after) %1").arg(listeners.count()).toStdString() << std::endl;
}

void Mko_Monitor::resetTPOWatcher()
{
	Trace T("Mko_Monitor::resetTPOWatcher");
	T << QString("listeners count (ID == 3 before) %1").arg(listeners.count()).toStdString() << std::endl;

	std::remove_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 3;
	});

	T << QString("listeners count (ID == 3 after) %1").arg(listeners.count()).toStdString() << std::endl;
}
