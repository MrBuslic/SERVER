#include "MKO_Monitor.h"
#include "Counters.hpp"
#include "Listeners/OKNPKListener.hpp"

void Mko_Monitor::run()
{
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
			int hhh = 0;
			hhh +=1;
		}
	}

}
QString Mko_Monitor::timeStamp()
{
	OMNI_Monitor* tmp_mon = omnibus->getMonitor(CHANNEL_1);
	return QString(tmp_mon->timeStamp().c_str());
}
void Mko_Monitor::read_chan(CHANNELS chan)
{
	msg_list tmp_list;
	OMNI_Monitor* tmp_mon = omnibus->getMonitor(chan);
	tmp_mon->read_monitor(tmp_list);
	
	for (msg_list::iterator i=tmp_list.begin(); i!=tmp_list.end(); ++i)
	{
		if((!retrieved_flag)&&(i->chan == awaited_msg.chan) && (i->get_addr() != 1))
		{
			msg_mutex.lock();
				awaited_msg.swd = i->swd;
				awaited_msg.cwd = i->cwd;
				retrieved_flag = true;
				retrieve_wait.wakeAll();
			msg_mutex.unlock();
		}
		for(auto itr = listeners.begin(); itr != listeners.end(); ++itr)
		{
			QString msg;
			int code = (*itr)->Commit(*i, msg);
			if(code == 1)
				emit NPKError(code, msg);
			if(code == 2)
				emit TpoDataError(msg);
		}

		timer_msg_list.push_back(QVariantList() << i->receive << QString(i->msg.c_str()) << i->get_addr() << i->get_subaddr() << QVariant(i->words) << QString(i->time_stamp.c_str()));
	}
}

void Mko_Monitor::end_thread()
{
	ended = true;
}

void Mko_Monitor::timer_timeout()
{
	QVariantList tmp_list = timer_msg_list;
	timer_msg_list.clear();

	if(!tmp_list.isEmpty())
		emit toLogList(tmp_list);
}	

void Mko_Monitor::addOKsWatchers(const QVariantList& oks)
{
	//Проверить есть ли обработчики
	auto rec = std::find_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 1;
	});

	//Если нет создать обработчики
	if(rec == listeners.end())
	{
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
		listeners.push_back(std::shared_ptr<MonitorListener>(new OKNPKVerifyer(oks, dynamic_cast<NPKDataReciever*>((*rec).get()))));
}

void Mko_Monitor::resetOKsWatchers()
{
	listeners.erase(std::remove_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 1;
	}), listeners.end());
	listeners.erase(std::remove_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 2;
	}), listeners.end());
}

void Mko_Monitor::addTPOWatcher()
{
	auto rec = std::find_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 3;
	});

	//Если нет создать обработчики
	if(rec == listeners.end())
		listeners.push_back(std::shared_ptr<MonitorListener>(new TPOAnswerListener()));
}

void Mko_Monitor::resetTPOWatcher()
{
	std::remove_if(listeners.begin(), listeners.end(), [](const std::shared_ptr<MonitorListener>& listener)
	{
		return listener->getID() == 3;
	});
}
