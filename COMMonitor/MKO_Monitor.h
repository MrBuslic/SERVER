#pragma once
#include <QtCore>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include "omnibus.h"
#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;
class Mko_Monitor : public QThread
{
	Q_OBJECT

private:
	typedef std::list<OMNI_msg> msg_list;
	Mko_Monitor(QObject* parent = 0) : QThread(parent), ended(false), get_msg_flag(true), retrieved_flag(true)
	{
		omnibus = boost::shared_ptr<OMNIBUS_INTERFACE>(new OMNIBUS_INTERFACE(CARD_1, CORE_2));
		omnibus->addMonitor(CHANNEL_1)->set_msgs_in_row(8);
		omnibus->addMonitor(CHANNEL_2)->set_msgs_in_row(8);
		connect(&signal_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
		signal_timer.start(200);
	}

	friend struct Loki::CreateUsingNew<Mko_Monitor>;

public:
	QMutex msg_mutex;
	QMutex list_mutex;
	QTimer signal_timer;
	QVariantList timer_msg_list;
	bool get_msg_flag;
	bool retrieved_flag;
	bool tpo_await_flag;
	QList<int> awaited_subadresses;
	OMNI_msg awaited_msg;
	int awaited_addr;
	OMNI_msg get_msg;
	void end_thread();
	~Mko_Monitor()
	{
		end_thread();
		omnibus->removeMonitor(CHANNEL_1);
		omnibus->removeMonitor(CHANNEL_2);
	}

	QString timeStamp();

	OMNI_msg getGetMsg()
	{
		return get_msg;
	}

	OMNI_msg getAwaitedMsg()
	{
		return awaited_msg;
	}
	void setTpoAwaitFlag(bool flag)
	{
		msg_mutex.lock();
		tpo_await_flag = flag;
		msg_mutex.unlock();
	}
	void setRetrievedFlag(bool flag)
	{
		msg_mutex.lock();
		retrieved_flag = flag;
		msg_mutex.unlock();
	}
	bool getRetrievedFlag()
	{
		msg_mutex.lock();
		bool flag = retrieved_flag;
		msg_mutex.unlock();
		return flag;
	}
	void setWaitFlag(bool flag)
	{
		msg_mutex.lock();
		get_msg_flag = flag;
		msg_mutex.unlock();
	}
	bool getWaitFlag()
	{
		msg_mutex.lock();
		bool flag = get_msg_flag;
		msg_mutex.unlock();
		return flag;
	}

private:
	bool ended;
	boost::shared_ptr<OMNIBUS_INTERFACE> omnibus;
	void read_chan(CHANNELS chan);
	static const int msgs_in_row = 4;
protected:
	void run();
signals:
	void toLog(QString msg);
	void toLogList(QVariantList message_list);
	void gotSmthng(int subaddr);
public slots:
	void timer_timeout();

};

SINGLETON_DEF(Mko_Monitor);