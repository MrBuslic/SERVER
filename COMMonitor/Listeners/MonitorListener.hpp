#ifndef MONLISTENER_HPP
#define MONLISTENER_HPP

#include <QString>
#include "OMNI_monitor.h"
#include "CrcUnit.h"
#include <exception>

class NPKException : public std::exception
{
public:
	NPKException(const char* _what) : std::exception(_what) {};
};

class TpoDataException : public std::exception
{
public:
	TpoDataException(const char* _what) : std::exception(_what) {};
};

class MonitorListenerInterface
{
public:
	virtual ~MonitorListenerInterface() {} ;
	virtual void Commit(const OMNI_msg& mko_msg) = 0;
	//virtual int getID() const = 0;
};

class NPKDataReciever : public MonitorListenerInterface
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
	void Commit(const OMNI_msg& mko_msg  ) override
	{
		if(mko_msg.addr != 1 || mko_msg.saddr != 5)
			return;

		for(auto itr = mko_msg.words.begin(); itr != mko_msg.words.end(); ++itr)
			data.append(itr->toInt());

		return;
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
private:
	QVector<unsigned short> data;
};

class NPKVerifyer : public MonitorListenerInterface
{
public:
	NPKVerifyer(NPKDataReciever* rec) : MonitorListenerInterface(), _rec(rec)
	{
		assert(rec);
	}

	void Commit(const OMNI_msg& mko_msg) override
	{
		if(mko_msg.addr != 1 || mko_msg.saddr != 4 || mko_msg.words[0].toInt() != 0x0004)
			return;

		int size = 0;
		const unsigned short* data = _rec->get_data(size);
		auto clr = std::auto_ptr<NPKDataReciever::Wiper>(_rec->ClearOnExit());

		if(mko_msg.words.size() != 3)
		{
			throw NPKException("Нераспознанный ответ от ТТПО. Ошибка обработки НПК ОК.");
		}

		int CRC = CalcCrc16((void*)(data + (size - mko_msg.words[1].toInt()/2)), mko_msg.words[1].toInt());

		if(mko_msg.words[2].toInt() != CRC)
		{
			QString errStr = QString("Несравнение контрольных сумм сообщения НПК ОК. Ожидалось %1, принято %2").arg(CRC).arg(mko_msg.words[2].toInt());
			throw NPKException(errStr.toLocal8Bit().data());
		}
	}

protected:
	const unsigned short* get_data(int& size) const
	{
		return _rec->get_data(size);
	}
private:
	NPKDataReciever* _rec;
};

class TPOAnswerListener : public MonitorListenerInterface
{
	void Commit(const OMNI_msg& mko_msg  ) override
	{
		if(mko_msg.addr != 1 || mko_msg.saddr != 4 || mko_msg.words[0].toInt() == 0x3)
			return;

		throw TpoDataException("Прием незапланированных данных на 4м и 5м подадресах.");
	}

};
#endif