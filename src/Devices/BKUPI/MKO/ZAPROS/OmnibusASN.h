#pragma once

#include "OMNIBUSModule.h"

class ASNMonitor : public Listener
{
public:
	ASNMonitor()
	{
		successfull = true;
		finished = false;
		processed = 0;
		missed = 0;
		excess = 0;
	}
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words);

	bool get_successfull()
	{
		return successfull;
	}
	bool get_finished()
	{
		return finished;
	}
	int get_processed()
	{
		return processed;
	}
	int get_missed()
	{
		return missed;
	}
	int get_excess()
	{
		return excess;
	}
private:
	bool successfull;
	bool finished;
	int processed;
	int missed;
	int excess;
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

