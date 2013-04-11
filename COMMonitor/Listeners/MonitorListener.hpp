#ifndef MONLISTENER_HPP
#define MONLISTENER_HPP

#include <QString>
#include "OMNI_monitor.h"
#include "CrcUnit.h"

class MonitorListener
{
public:
	virtual int Commit(const OMNI_msg& mko_msg, QString& msg) = 0;
	virtual int getID() const = 0;
};

class NPKDataReciever : public MonitorListener
{
public:
	class Wiper
	{
	public:
		Wiper(NPKDataReciever* dr) : _dr(dr){}
		~Wiper()
		{
			_dr->data.clear();
		}
	private:
		NPKDataReciever* _dr;
	};
	int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		if(mko_msg.get_addr() != 1 || mko_msg.get_subaddr() != 5)
			return 0;

		for(auto itr = mko_msg.words.begin(); itr != mko_msg.words.end(); ++itr)
			data.append(itr->toInt());

		return 0;
	}
	Wiper* ClearOnExit()
	{
		return new Wiper(this);
	}
	const unsigned short* get_data(int& size) const
	{
		size = data.size();
		return data.data();
	}
	int getID() const
	{
		return 1;
	}
private:
	QVector<unsigned short> data;
};

class NPKVerifyer : public MonitorListener
{
public:
	NPKVerifyer(NPKDataReciever* rec) : MonitorListener(), _rec(rec)
	{
		assert(rec);
	}
	virtual int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		if(mko_msg.get_addr() != 1 || mko_msg.get_subaddr() != 4 || mko_msg.words[0].toInt() != 0x0004)
			return 0;

		int size = 0;
		const unsigned short* data = _rec->get_data(size);
		auto clr = std::auto_ptr<NPKDataReciever::Wiper>(_rec->ClearOnExit());

		if(mko_msg.words.size() != 3)
		{
			msg = QString("Нераспознанный ответ от ТТПО. Ошибка обработки НПК ОК.");
			return 1;
		}

		int CRC = CalcCrc16((void*)(data + (size - mko_msg.words[1].toInt()/2)), mko_msg.words[1].toInt());

		if(mko_msg.words[2].toInt() != CRC)
		{
			msg = QString("Несравнение контрольных сумм сообщения НПК ОК. Ожидалось %1, принято %2").arg(CRC).arg(mko_msg.words[2].toInt());
			return 1;
		}

		return msg.isEmpty() ? 0 : 1;
	}
	int getID() const
	{
		return 2;
	}
protected:
	const unsigned short* get_data(int& size) const
	{
		return _rec->get_data(size);
	}
private:
	NPKDataReciever* _rec;
};
class TPOAnswerListener : public MonitorListener
{
	int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		if(mko_msg.get_addr() != 1 || mko_msg.get_subaddr() != 4 || mko_msg.words[0].toInt() == 0x3)
			return 0;

		msg = "Прием незапланированных данных на 4м и 5м подадресах.";
		return 2;
	}
	int getID() const
	{
		return 3;
	}
};
#endif