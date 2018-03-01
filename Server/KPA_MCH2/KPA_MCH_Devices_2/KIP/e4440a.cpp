// e4440a.cpp - реализация функций класса E4440A

#include "e4440a.h"

#include <QtCore>


E4440A::E4440A(const QString &ip, quint16 port, QObject *parent) :
	KsusRack("E4440A", ip, port, parent)
{
	message_ready_ = CreateEvent(NULL, TRUE, FALSE, NULL);
	sa_map_.insert("МТ", 1);
	sa_map_.insert("АТ", 2);
}

E4440A::~E4440A()
{
	CloseHandle(message_ready_);
}

int E4440A::sendCommand(const QString &command, bool wait_for_reply, int max_waiting_time)
{
	/*if(connectToRack())
		return DRIVER_ERROR;*/

	received_message_.clear();

	write(QByteArray().append(command).append('\n'));
	
	if(wait_for_reply)
	{
		/*if(waitForEvent(&message_ready_, max_waiting_time))
			return DRIVER_ERROR;*/
	}
	else
		Sleep(300);

	/*disconnectFromRack();*/
	return SUCCESS;
}

//void E4440A::receive()
//{
//	received_message_.append(readAll());
//	if(received_message_.endsWith('\n')) {
//		received_message_.chop(1);
//		SetEvent(message_ready_);
//	}
//}

QByteArray E4440A::makeQuery(const QString &command)
{
	QString query = command;
	query.chop(query.size() - query.indexOf(" "));
	query.append('?');
	return QByteArray().append(query);
}

bool E4440A::checkAnswer(const QString &answer)
{
	return received_message_ == answer;
}

const int E4440A::get_freq_output(int freq_input) const
{
	int delta = freq_input - 7955;

	if(delta < 0)
		return 7515 - delta;
	else
		return 7515 + delta;
}