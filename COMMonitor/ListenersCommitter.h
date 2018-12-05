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
	// Список листенеров
	QLinkedList<MonitorListenerInterface::WPtr> listeners;

	QMutex messages_mutex, listener_mutex;
	WriteLockedLogFile file_prof;

public:
	ListenersCommitter(Mko_Monitor* mon);

	// добавляет базовый листенер без проверок и инициализаций
	void pushListener(MonitorListenerInterface::WPtr pListener);
	bool addListener(BaseXChgListener::SPtr pListener);
	bool disableListener(BaseXChgListener::SPtr pListener);

	// Добавление сообщения в цепочку обработки
	void push_msg(const Mko_Monitor::msg_list::value_type& msg_1);
	// Добавление нескольких сообщений в цепочку обработки
	void push_msgs(const SEQ_Handler::MSGLIST& msgs);

public slots:
	void ProcessMessages();

protected:
	bool haveListener(BaseXChgListener::SPtr pListener);
	void CleanupListeners();
	void timerEvent(QTimerEvent *event) override;
	void run() override;
};

