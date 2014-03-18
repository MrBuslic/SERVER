#pragma once

#include "MKO_Monitor.h"

class ListenersCommiter : public QThread
{
	//Mko_Monitor::msg_list msgs_1;
	static const int MSG_POLLING_DELAY = 21; // in ms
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
	ListenersCommiter(Mko_Monitor* mon, QLinkedList<Mko_Monitor::ListenerPtr>& extern_listeners) 
		: mmon(mon), listeners(extern_listeners)
	{
		run_it = 1;
	}
protected:
	void run();
};

