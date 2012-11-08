#include "MKO_Monitor.h"
#include "Counters.hpp"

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
	
	for (msg_list::iterator i=tmp_list.begin(); i!=tmp_list.end(); i++)
	{
		if((!retrieved_flag)&&(i->chan == awaited_msg.chan) && (i->get_addr() != 1))
		{
			msg_mutex.lock();
				awaited_msg.swd = i->swd;
				awaited_msg.cwd = i->cwd;
				retrieved_flag = true;
			msg_mutex.unlock();
		}
		if (i->get_addr() == 1 && !i->receive)
		{
			msgs.push_back(chan);
			msgs.push_back(i->get_subaddr());
		}
		
		timer_msg_list.push_back(QVariantList() << i->receive << QString(i->msg.c_str()) << i->get_addr() << i->get_subaddr() << QVariant(i->words)/* << QString(i->time_stamp.c_str())*/);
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

	if(!msgs.isEmpty())
	{
		emit gotSmthng(msgs);
		msgs.clear();
	}

}	