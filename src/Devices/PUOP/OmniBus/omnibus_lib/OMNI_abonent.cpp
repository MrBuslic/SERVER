#include "OMNI_abonent.h"
#include "omnibus.h"

#include <boost/format.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>

namespace bl = boost::lambda;

#include <functional>
#include <stdexcept> 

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

	///todo Анализ причитанного сообщения

	return 0;
}

void OMNI_Abonent::clear_msg_list(int sub_addr)
{
	MSGFIELDS1553 tmp_data[LIST_SIZE];

	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);

	if(itr == listeners.end())
		throw std::invalid_argument("На указанном подадресе нет абонентов");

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

	for(int i = len-1; i >= 0; --i)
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

	//std::transform(sub_addr.begin(), sub_addr.end(), res.begin(), std::bind1st(std::mem_fun1_t<bool, OMNI_Abonent, int>(&OMNI_Abonent::read_data), this));
	std::transform(sub_addr.begin(), sub_addr.end(), std::back_inserter(res), [this](int addr){return this->read_data(addr);});
	
	return std::find(res.begin(), res.end(), true) != res.end(); 
}

bool OMNI_Abonent::read_data()
{
	std::vector<bool> res;
	res.reserve(listeners.size());

	bool (OMNI_Abonent::*rd)(int);
	std::transform(listeners.begin(), listeners.end(), res.begin(), bl::bind(rd, this, (&bl::_1)->*&LISTENERS_BIND::value_type::first));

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
	listeners[sub_addr].first.push_back(listener);

	//LISTENERS_LIST::iterator itr2 = std::find(listeners[sub_addr].first.begin(), listeners[sub_addr].first.end(), boost::shared_ptr<Listener>(listener));
	//if(itr2 == listeners[sub_addr].first.end())
	//	listeners[sub_addr].first.push_back(boost::shared_ptr<Listener>(listener));

}

void OMNI_Abonent::clear_listeners(int sub_addr)
{
	LISTENERS_BIND::iterator itr = listeners.find(sub_addr);
	if(itr != listeners.end())
	{
		listeners[sub_addr].first.clear();
	}
}

unsigned short OMNI_Abonent::getAmplitude()
{
	unsigned short tmp;
	BTI1553_ParamAmplitudeGet(&tmp, cur_channel, cur_core);
	return tmp;
}

void OMNI_Abonent::setAmplitude(unsigned short ampl)
{
	BTI1553_ParamAmplitudeConfig(PARAMCFG1553_DEFAULT, ampl, cur_channel, cur_core);
}