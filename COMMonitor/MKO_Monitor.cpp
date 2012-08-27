#include "MKO_Monitor.h"

void Mko_Monitor::run()
{
	while(!ended)
	{
		try
		{
			read_chan(CHANNEL_1);
			read_chan(CHANNEL_2);
		}
		catch(std::exception& err)
		{
			emit toLog(QString(err.what()));
		}
	}

}
QString Mko_Monitor::timeStamp()
{
	OMNI_Monitor* tmp_mon;
	tmp_mon = omnibus->getMonitor(CHANNEL_1);
	return QString(tmp_mon->timeStamp().c_str());
}
void Mko_Monitor::read_chan(CHANNELS chan)
{
	msg_list tmp_list;
	OMNI_Monitor* tmp_mon;
	tmp_mon = omnibus->getMonitor(chan);
	tmp_mon->read_monitor(tmp_list);
	list_mutex.lock();
	for (msg_list::iterator i=tmp_list.begin(); i!=tmp_list.end(); i++)
	{
		if(!get_msg_flag)
		{
			msg_mutex.lock();
			get_msg = *i;
			get_msg_flag = true;
			msg_mutex.unlock();
		}
		if((!retrieved_flag)&&(i->chan == awaited_msg.chan)&&(i->get_addr() == awaited_addr))
		{
			msg_mutex.lock();
			awaited_msg.swd = i->swd;
			retrieved_flag = true;
			msg_mutex.unlock();
		}
		if (tpo_await_flag && (i->get_addr() == 1) && awaited_subadresses.contains(i->get_subaddr()))
		{
			msg_mutex.lock();
			tpo_await_flag = false;
			msg_mutex.unlock();
			emit gotSmthng(i->get_subaddr());
		}
		//toLog(QString(i->msg.c_str()));
		QVariantList tmp_list;
		tmp_list << i->receive << QString(i->msg.c_str()) << i->get_addr() << i->get_subaddr() << QVariant(i->words);
		timer_msg_list.push_back(tmp_list);
		//timer_msg_list.push_back("MEssage!");
	}
	list_mutex.unlock();
}

void Mko_Monitor::end_thread()
{
	ended = true;
}

void Mko_Monitor::timer_timeout()
{
	list_mutex.lock();
	QVariantList tmp_list = timer_msg_list;
	timer_msg_list.clear();
	list_mutex.unlock();
	if(tmp_list.count())
	{
		emit toLogList(tmp_list);
	}
	
}	