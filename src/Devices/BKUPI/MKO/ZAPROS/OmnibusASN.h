#pragma once

#include "OMNIBUSModule.h"

class ASNMonitor : public Listener
{
public:
	ASNMonitor()
	{
		finished = false;
	}
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words);

	bool get_finished()
	{
		return finished;
	}
private:
	bool finished;
};


class OmnibusASN : public QObject
{
	Q_OBJECT
public:
	OmnibusASN();
	///Ожидание окончания контроля запроса 0
	bool waitASN(int timeout = 2000);
private:
	OMNIBUSModuleDevice* omnibus_handler;
	bool time_ended;
	QTimer ASN_timeout;
	void reset();
	int processed;
	int missed;
	int excess;
	QString msg;
public slots:
	QString get_string()
	{
		return msg;
	}
	void timer_timeout()
	{
		time_ended = true;
	}
};

