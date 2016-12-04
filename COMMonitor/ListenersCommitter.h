#pragma once

#include "MKO_Monitor.h"
#include "profiler.h"

#include <QTimer>
// Обработчик сообщений МКО
// Работает в отдельном потоке и прогоняет каждое сообщение 
// через цепочку листенеров
class ListenersCommitter : public QThread
{
	Q_OBJECT
	static const int TIMER_DELAY = 20; // in ms // DELAYS: try 13

	// Список сообщений
	Mko_Monitor::msg_list msgs_1;
	// Указатель на родительский объект монитора
	Mko_Monitor* mmon;
	// Ссылка на список листенеров
	QLinkedList<Mko_Monitor::ListenerPtr>& listeners;
	QMutex list_mutex, listener_mutex;
	WriteLockedLogFile file_prof;

public slots:
	void ProcessMessages();

public:
	// Добавление сообщения в цепочку обработки
	void push_msg(const Mko_Monitor::msg_list::value_type& msg_1);
	// Добавление нескольких сообщений в цепочку обработки
	void push_msgs(const SEQ_Handler::MSGLIST& msgs);
	// Остановка потока
	ListenersCommitter(Mko_Monitor* mon, QLinkedList<Mko_Monitor::ListenerPtr>& extern_listeners);

protected:
	void CleanupListeners();
	void timerEvent(QTimerEvent *event) override;
	void run() override;
};

