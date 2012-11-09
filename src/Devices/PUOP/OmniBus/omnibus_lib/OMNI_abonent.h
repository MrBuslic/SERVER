#ifndef OMNI_AB_H
#define OMNI_AB_H

#pragma warning (push, 0)
#include <boost/shared_ptr.hpp>
#include <boost/noncopyable.hpp>

#include <vector>
#include <map>
#include <algorithm>

#include <QList>
#include <QVariant>
#pragma warning (pop)

#include "defines.h"

class OMNIBUS_INTERFACE;

template<class RESULT_SAVER>
class Base_Listener
{
public:
	typedef RESULT_SAVER SAVER;

	explicit Base_Listener(int time_out) : isBlocker_flag(false), timeout(time_out){}

	virtual ~Base_Listener(){}
	
	virtual bool Commit(bool timed_out, SAVER& sav) = 0;
	virtual void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) throw() = 0;
	virtual bool clearAll() = 0;
	
	bool isBlocker()
	{
		return isBlocker_flag;
	}

	void setBlocker()
	{
		isBlocker_flag = true;
	}

	void resetBlocker()
	{
		isBlocker_flag = false;
	}

	int getTimeout()
	{
		return timeout;
	}
	
	void setTimeOut(int time_out)
	{
		timeout = time_out;
	}

private:
	bool isBlocker_flag;
	int timeout;
};

class BaseSaver;
typedef Base_Listener<BaseSaver> Listener;

class OMNI_AB_Error : public std::exception
{
public:
	OMNI_AB_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	int code;
};

class OMNI_Abonent : public boost::noncopyable
{
protected:
	typedef std::vector<int> ADDRESS_LIST;
	typedef std::vector<boost::shared_ptr<Listener> > LISTENERS_LIST;
	typedef std::map<int/*подадрес*/, std::pair<LISTENERS_LIST, LISTADDR> > LISTENERS_BIND;
	
	friend class OMNIBUS_INTERFACE;
	
	OMNI_Abonent(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel, int addr);
public:
	~OMNI_Abonent();

	int get_next_wait_time()
	{
		auto res = std::find_if(blocking_listeners.begin(), blocking_listeners.end(), [](const LISTENERS_LIST::value_type& val){return val->isBlocker();});
		return res == blocking_listeners.end() ? 0 : (*res)->getTimeout();//todo убрать в настройки 3000
	};

	bool send_data(int sub_addr, int word_count, unsigned short* WORDS);
	bool send_data_async(int sub_addr, int word_count, unsigned short* words);

	void clear_msg_list(int sub_addr);
	
	void FormListenersData(bool timed_out, Listener::SAVER& sav)
	{
		std::for_each(blocking_listeners.begin(), blocking_listeners.end(), 
			[&timed_out, &sav](LISTENERS_LIST::value_type& val)
		{
			return val->Commit(timed_out, sav);
		});
		
		blocking_listeners.erase(
			std::remove_if(blocking_listeners.begin(), blocking_listeners.end(), [](LISTENERS_LIST::value_type& val)
			{
				return !val->isBlocker();
			}), 
			blocking_listeners.end());
	}

	bool read_data(int sub_addr);
	bool read_data(const ADDRESS_LIST& sub_addr);
	bool read_data();
	bool hasBlockingListeners();

	void add_listener(int sub_addr, boost::shared_ptr<Listener>);
	void setBlockingListener(int sub_adr, const boost::shared_ptr<Listener>& active_listener, int timeout = 3000);
	void clear_listeners(int sub_addr);
	void clearBlockingListeners();
	void reset_listeners();
	void removeLastActiveListener(int sub_adr);
	CHANNELS get_channel() const
	{
		return cur_channel;
	}

	int get_address() const
	{
		return address;
	}
	void wait_for_sending(int sub_addr)
	{
		MSGADDR f2msg = BTI1553_RTGetMsg(SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
		USHORT typeval;
		ULONG infoval;
		///todo Узнать что произошло с сообщением
		while (!(BTICard_EventLogRd(&typeval, &infoval, NULL, cur_core) && (typeval == EVENTTYPE_1553MSG) && (infoval == f2msg)));
	}
	bool has_listeners(int sub_addr)
	{
		return listeners.find(sub_addr) != listeners.end();
	}
protected:
	int read_data_async(int sub_addr, int max_word_count, unsigned short* words, MSGADDR* RTMsg);
	bool send_data_async(int sub_addr, int word_count, unsigned short* WORDS, MSGADDR* f2msg);


private:
	OMNIBUS_INTERFACE *card_interface;
	CHANNELS cur_channel;
	int address;
	HCORE cur_core;
	LISTENERS_BIND listeners;
	LISTENERS_LIST blocking_listeners;
	mutable int BUS;

	static const int max_send_words = 32;
	static const int LIST_SIZE = 511;
};

#endif