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

	///Список сообщений от монитора
	typedef QLinkedList<OMNI_msg::SPtr> msg_list_t;

	// Список сообщений
	msg_list_t msgs;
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
	// добавляет "продвинутый" листенер
	bool addListener(BaseXChgListener::SPtr pListener);

	// Добавление нескольких сообщений в цепочку обработки
	void push_msgs(const SEQ_Handler::MSGLIST& in_msgs);

public slots:
	void ProcessMessages();

protected:
	void run() override;
};

