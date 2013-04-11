#include "OMNI_abonent.h"
#include "omnibus.h"

#pragma warning (push, 0)
#include <boost/format.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

namespace bl = boost::lambda;

#include <functional>
#include <stdexcept> 
#include <algorithm>
#pragma warning (pop)

OMNI_Abonent::OMNI_Abonent(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel, int addr)
{
	card_interface = omni_interface;
	address = addr;
	cur_channel = channel;
	cur_core = card_interface->getCurCore();

	int errval = BTI1553_RTConfig(RTCFG1553_DEFAULT/*|RTCFG1553_TERMONAB*/, address, cur_channel, cur_core);

	if (errval < 0)
		throw OMNI_AB_Error((boost::format("Ошибка конфигурирования канала %i ядра %i в режиме абонента (код ошибки 0x%X)") % cur_channel % cur_core % errval).str().c_str(),errval);
}
OMNI_Abonent::~OMNI_Abonent()
{
	BTI1553_RTConfig(RTCFG1553_DEFAULT|RTCFG1553_DISABLE, address, cur_channel, cur_core);
}

bool OMNI_Abonent::send_data(int sub_addr, int word_count, unsigned short* words)
{
	MSGADDR f2msg;
	bool res = send_data_async(sub_addr, word_count, words, &f2msg);
	if(res == false)
		return res;

	USHORT typeval;
	ULONG infoval;
	///todo Узнать что произошло с сообщением
	while (!(BTICard_EventLogRd(&typeval, &infoval, NULL, cur_core) && (typeval == EVENTTYPE_1553MSG) && (infoval == f2msg)));

	return true;
}
bool OMNI_Abonent::send_data_async(int sub_addr, int word_count, unsigned short* words)
{
	MSGADDR f2msg;

	return send_data_async(sub_addr, word_count, words, &f2msg);
}
bool OMNI_Abonent::send_data_async(int sub_addr, int word_count, unsigned short* words, MSGADDR* f2msg)
{
	if(f2msg == NULL)
		throw std::invalid_argument("Пустая структура сообщения");

	if(word_count > 32)
		throw OMNI_AB_Error((boost::format("Попытка передать данные превышаюшающие максимальный размер %i слова в режиме абонента") % max_send_words).str().c_str(), -1);

	*f2msg = BTI1553_RTCreateMsg(MSGCRT1553_LOG, SUBADDRESS, address, XMT, sub_addr, cur_channel, cur_core);
	BTI1553_MsgDataWr(words, word_count, *f2msg, cur_core);

	return true;
}

int OMNI_Abonent::read_data_async(int sub_addr, int max_word_count, unsigned short* words, MSGADDR* RTMsg)
{
	if(RTMsg == NULL)
		throw std::invalid_argument("Пустая структура сообщения");
	
	*RTMsg = BTI1553_RTGetMsg(sub_addr, address, RCV, sub_addr, cur_channel, cur_core);

	BTI1553_MsgDataRd(words, max_word_count, *RTMsg, cur_core);

	return 0;
}

void OMNI_Abonent::clear_msg_list(int sub_addr)
{
	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);

	if(itr == listeners.end())
		throw std::invalid_argument("На указанном подадресе нет абонентов");

	MSGFIELDS1553 tmp_data[LIST_SIZE];
	int len = LIST_SIZE;
	BTI1553_ListMultiBlockRd(reinterpret_cast<USHORT*>(tmp_data), &len, itr->second.second, cur_core);
}

bool OMNI_Abonent::read_data(int sub_addr)
{
	MSGFIELDS1553 tmp_data[LIST_SIZE];

	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);

	if(itr == listeners.end())
		throw std::invalid_argument("На указанном подадресе нет абонентов");

	int len = LIST_SIZE;
	if(!BTI1553_ListMultiBlockRd(reinterpret_cast<USHORT*>(tmp_data), &len, itr->second.second, cur_core))
		return false;

	for(int i = 0; i < len; ++i)
	{
		int words_count = tmp_data[i].datacount;
		for(LISTENERS_LIST::iterator clients = itr->second.first.begin(); clients != itr->second.first.end(); ++clients)
			(*clients)->receive_message(card_interface ,cur_channel, address, sub_addr, words_count, tmp_data[i].data);
	}

	return len > 0;
}
bool OMNI_Abonent::read_data(const ADDRESS_LIST& sub_addr)
{
	std::vector<bool> res;
	res.reserve(sub_addr.size());

	std::transform(sub_addr.begin(), sub_addr.end(), std::back_inserter(res), [this](int addr){return this->read_data(addr);});
	
	return std::find(res.begin(), res.end(), true) != res.end(); 
}

bool OMNI_Abonent::read_data()
{
	std::vector<bool> res;
	res.reserve(listeners.size());

	bool (OMNI_Abonent::*rd)(int);
	for(auto listener = listeners.begin(); listener!=listeners.end(); ++listener)
		res.push_back(read_data(listener->first));

	//std::transform(listeners.begin(), listeners.end(), res.begin(), bl::bind(rd, this, (&bl::_1)->*&LISTENERS_BIND::value_type::first));

	return std::find(res.begin(), res.end(), true) != res.end(); 
}

void OMNI_Abonent::add_listener(int sub_addr, boost::shared_ptr<Listener> listener)
{
	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);
	if(itr == listeners.end())
	{
		LISTADDR tmp_addr = BTI1553_RTCreateList(LISTCRT1553_FIFO, LIST_SIZE, MSGCRT1553_DEFAULT, SUBADDRESS, address, RCV, sub_addr, cur_channel, cur_core);
		listeners[sub_addr] = std::make_pair(LISTENERS_LIST(), tmp_addr);
	}
	int tmp_a = BTI1553_ListStatus(listeners[sub_addr].second, cur_core);
	listeners[sub_addr].first.push_back(listener);
	if(listener->isBlocker())
		blocking_listeners.push_back(listeners[sub_addr].first.back());
}

void OMNI_Abonent::clear_listeners(int sub_addr)
{
	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);
	if(itr != listeners.end())
	{
		auto vec = itr->second.first;	
		blocking_listeners.erase(std::remove_if(blocking_listeners.begin(), blocking_listeners.end(), 
												[&vec](const LISTENERS_LIST::value_type& val)
												{
													return std::find_if(vec.begin(), vec.end(), 
																		[&val](const boost::shared_ptr<Listener>& vec_val)
																		{
																			return vec_val == val;
																		}) == vec.end();
												}), blocking_listeners.end());
		listeners[sub_addr].first.clear();
	}
}

void OMNI_Abonent::reset_listeners()
{
	MSGFIELDS1553 tmp_data[LIST_SIZE];
	int len = LIST_SIZE;
	HCORE hc = cur_core;

	std::for_each(listeners.begin(), listeners.end(), [&hc, &tmp_data, &len](LISTENERS_BIND::value_type& val)->void
	{
		//Проходим по всем listeners, ищем те которые возвращают true на clearAll - это те которые ждут событий на подадресе
		if(std::count_if(val.second.first.begin(), val.second.first.end(), std::bind(&Listener::isBlocker, std::placeholders::_1)) > 0)
			BTI1553_ListMultiBlockRd(reinterpret_cast<USHORT*>(tmp_data), &len, val.second.second, hc);//сбрасывает список данных подадреса
	});

	std::for_each(blocking_listeners.begin(), blocking_listeners.end(), std::bind(&Listener::clearAll, std::placeholders::_1));
}

bool OMNI_Abonent::hasBlockingListeners()
{
	return !blocking_listeners.empty();
}

void OMNI_Abonent::setBlockingListener(int sub_adr, const boost::shared_ptr<Listener>& active_listener, int timeout)
{
	active_listener->setTimeOut(timeout);
	LISTENERS_BIND::iterator itr = listeners.find(sub_adr);
	if(itr == listeners.end())
		throw std::exception((boost::format("На указанном подадресе - %1% нет приемников") % sub_adr).str().c_str());

	active_listener->setBlocker();

	if(std::find_if(itr->second.first.begin(), itr->second.first.end(), //Если такого listener'a вообще нет
					[&active_listener](const boost::shared_ptr<Listener>& val)
					{
						return active_listener == val;
					}) == itr->second.first.end())
		add_listener(sub_adr, active_listener);//Добавляем

	if(std::find_if(blocking_listeners.begin(), blocking_listeners.end(), //Если нет в списке активных listener
					[&active_listener](const boost::shared_ptr<Listener>& val)
					{
						return active_listener == val;
					}) == blocking_listeners.end())

		blocking_listeners.push_back(active_listener);
}

void OMNI_Abonent::clearBlockingListeners()
{
	blocking_listeners.clear();
}

void OMNI_Abonent::removeLastActiveListener(int sub_adr)
{
	LISTENERS_BIND::iterator itr = listeners.find(sub_adr);
	if(itr == listeners.end())
		throw std::exception((boost::format("На указанном подадресе - %1% нет приемников") % sub_adr).str().c_str());

	itr->second.first.pop_back();
}