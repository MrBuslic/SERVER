#pragma once

#include "MKO_Monitor.h"

// Обработчик сообщений МКО
// Работает в отдельном потоке и прогоняет каждое сообщение 
// через цепочку листенеров
class ListenersCommiter : public QThread
{
	//Mko_Monitor::msg_list msgs_1;
	// Интервал ожидания, в мс, если очередь сообщений пуста
	static const int MSG_POLLING_DELAY = 4; // in ms

	// Список сообщений
	Mko_Monitor::msg_list msgs_1;
	// Указатель на родительский объект монитора
	Mko_Monitor* mmon;
	// Ссылка на список листенеров
	QLinkedList<Mko_Monitor::ListenerPtr>& listeners;
	// Флаг завершения работы
	QAtomicInt run_it;
public:
	// Добавление сообщения в цепочку обработки
	void push_msg(const Mko_Monitor::msg_list::value_type& msg_1) 
	{
		msgs_1.push_back(msg_1);
	}
	// Остановка потока
	void reset()
	{
		run_it = 0;
	}
	ListenersCommiter(Mko_Monitor* mon, QLinkedList<Mko_Monitor::ListenerPtr>& extern_listeners) 
		: mmon(mon), listeners(extern_listeners), run_it(1)
	{	}
protected:
	void run();
};

