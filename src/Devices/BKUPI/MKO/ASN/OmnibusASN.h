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
	void receive_message(OMNIBUS_INTERFACE* itface, int chan, int addr, int subaddr, int word_count, unsigned short* words)
	{
		if(word_count < 1)
			throw std::exception((boost::format("На канале %i адресе %i подадресе %i ожидалось не менее одного слова") % chan % addr % subaddr).str().c_str());

		if ((word_count == 2)||(word_count > 3))
			throw std::exception((boost::format("Ошибка ТПО. При обработке сообщений о контоле запроса 0 пришло %i слов, а должно быть 1 или 3") % word_count).str().c_str());

		if (words[0] & 0x8000)
			throw std::exception(QString("Ошибка при контоле запроса 0: 0x%1").arg(words[0]).toLocal8Bit().data());

		if (word_count == 3)
		{
			processed = words[0];
			if ((words[1] != 0) || (words[2] != 0))
			{
				successfull = false;
				missed = words[1];
				excess = words[2];
			}
		}
		finished = true;
	}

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

