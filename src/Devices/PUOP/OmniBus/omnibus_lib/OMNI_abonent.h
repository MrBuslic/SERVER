#ifndef OMNI_AB_H
#define OMNI_AB_H

#pragma warning (push, 0)
#include <boost/shared_ptr.hpp>
#include <boost/noncopyable.hpp>

#include <vector>
#include <map>
#pragma warning (pop)

#include "defines.h"

class OMNIBUS_INTERFACE;

class Listener
{
public:
	virtual ~Listener(){}
	virtual void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words) = 0;
};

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

	bool send_data(int sub_addr, int word_count, unsigned short* WORDS);
	bool send_data_async(int sub_addr, int word_count, unsigned short* words);

	void clear_msg_list(int sub_addr);

	bool read_data(int sub_addr);
	bool read_data(const ADDRESS_LIST& sub_addr);
	bool read_data();

	void add_listener(int sub_addr, boost::shared_ptr<Listener>);
	void clear_listeners(int sub_addr);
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
	unsigned short getAmplitude();
	void setAmplitude(unsigned short ampl);
protected:
	int read_data_async(int sub_addr, int max_word_count, unsigned short* words, MSGADDR* RTMsg);
	bool send_data_async(int sub_addr, int word_count, unsigned short* WORDS, MSGADDR* f2msg);


private:
	OMNIBUS_INTERFACE *card_interface;
	CHANNELS cur_channel;
	int address;
	HCORE cur_core;
	LISTENERS_BIND listeners;

	mutable int BUS;

	static const int max_send_words = 32;
	static const int LIST_SIZE = 511;
};

#endif