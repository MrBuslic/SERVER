#ifndef OMNI_MON_H
#define OMNI_MON_H

#include "defines.h"

#pragma warning (push, 0)
#include <boost/noncopyable.hpp>

#include <exception>
#include <list>
#include <string>
#pragma warning (pop)

class OMNIBUS_INTERFACE;

/**
*	\struct OMNI_msg
*	\brief Структура сообщений МКО
*/
struct OMNI_msg
{
	///Конструктор структры OMNI_msg
	OMNI_msg(): chan(0), receive(false), cwd(0), swd(0xFF) {}
	/**
	*	\brief Получение адреса абонента из сообщения
	*	\return Адрес абонента
	*/
	int get_addr()
	{
		int taval = 0;

		BTI1553_ValUnpackCWD(cwd, &taval, NULL, NULL, NULL);
		return taval;
	}
	/**
	*	\brief Получение подадреса абонента из сообщения
	*	\return Подадрес абонента
	*/
	int get_subaddr()
	{
		int saval = 0;
		
		BTI1553_ValUnpackCWD(cwd, NULL, NULL, &saval, NULL);
		return saval;
	}
	///Номер канала
	int chan;
	///Признак приема/передачи
	bool receive;
	///Командное слово
	unsigned short cwd;
	///Ответное слово
	int swd;
	///Текстовая интерпритация
	std::string msg;
	///Метка времени
	std::string time_stamp;
	///Слова данных
	QVariantList words;
};

/**
*	\class OMNI_MON_Error
*	\brief Класс, обрабатывающий ошибки монитора МКО
*/
class OMNI_MON_Error : public std::exception
{
public:
	/**
	*	\brief Конструктор класса OMNI_MON_Error
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	OMNI_MON_Error(const char* msg, int err_code) : std::exception(msg), code(err_code){}
public:
	///Код ошибки
	int code;
};


class SEQ_Handler : public boost::noncopyable
{
	
	SEQ_Handler(OMNIBUS_INTERFACE* omni_interface);
public:
	typedef std::list<OMNI_msg> MSGLIST;
	typedef std::map<CHANNELS, MSGLIST> MSGMAP;
	~SEQ_Handler()
	{

	}
	static SEQ_Handler& Instance(OMNIBUS_INTERFACE* omni_interface)
	{
		static SEQ_Handler a(omni_interface);
		return a;
	}
	void read_list(CHANNELS chan, std::list<OMNI_msg>& msg_list);
	void read_seq();
	void set_msgs_in_row(int _msgs)
	{
		msgs_in_row = _msgs;
	}
	std::string timeStamp();
private:
	MSGMAP               msg_map;
	OMNIBUS_INTERFACE  *card_interface;
	HCORE				 cur_core;
	BOOL				 timetagIsBCD;
	static const int BUF_SIZE = 2048;
	int msgs_in_row;
};

class OMNI_Monitor : public boost::noncopyable
{
	friend class OMNIBUS_INTERFACE;

	OMNI_Monitor(OMNIBUS_INTERFACE* omni_interface, CHANNELS channel);
public:	
	~OMNI_Monitor();
	void read_monitor(std::list<OMNI_msg>& msg_list);
	void set_msgs_in_row(int _msgs)
	{
		seq_handler->set_msgs_in_row(_msgs);
	}
	std::string timeStamp();
private:
	OMNIBUS_INTERFACE  *card_interface;
	CHANNELS			cur_channel;
	HCORE				cur_core;
	BOOL				timetagIsBCD;

	mutable int BUS;
	SEQ_Handler* seq_handler;

};

#endif