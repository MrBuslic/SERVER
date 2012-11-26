#ifndef OKNPKLISTENERS_HPP
#define OKNPKLISTENERS_HPP

#include <QString>
#include "OMNI_monitor.h"
#include "CrcUnit.h"

class MonitorListener
{
public:
	virtual int Commit(const OMNI_msg& mko_msg, QString& msg) = 0;
	virtual int getID() const = 0;
};

class OKNPKReciever : public MonitorListener
{
public:
	int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		if(mko_msg.get_addr() != 1 || mko_msg.get_subaddr() != 5)
			return 0;

		for(auto itr = mko_msg.words.begin(); itr != mko_msg.words.end(); ++itr)
			data.append(itr->toInt());
	}
	void Clear()
	{
		data.clear();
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

class OKNPKVerifyer : public MonitorListener
{
public:
	OKNPKVerifyer(const QVariantList& oks, OKNPKReciever* rec) : MonitorListener(), _rec(rec)
	{
		awaited_oks = oks;
	}
	int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		int adr = mko_msg.get_addr();
		int sadr = mko_msg.get_subaddr();
		int wsize = mko_msg.words.size();
		QVariant kkk = 0;
		if(wsize > 0)
			kkk = mko_msg.words[0];

		int ggg = kkk.toInt();

		if(adr != 1 || sadr != 4 || wsize == 0 || ggg != 0x0004)
			return 0;

		int size = 0;
		
		unsigned short data[32];
		const unsigned short* dt = _rec->get_data(size);
		std::copy(dt, dt + size, data);

		_rec->Clear();

		if(mko_msg.words.size() != 3)
		{
			msg = QString("Нераспознанный ответ от ТТПО. Ошибка обработки НПК ОК.");
			return 1;
		}

		int CRC = CalcCrc16((void*)(data + (size - mko_msg.words[1].toInt())), 2*size);

		if(mko_msg.words[2].toInt() != CRC)
		{
			msg = QString("Несравнение контрольных сумм сообщения НПК ОК. Ожидалось %1, принято %2").arg(CRC).arg(mko_msg.words[2].toInt());
			return 1;
		}

		for(int i = 0; i < size/2; i += 2)
		{
			if(awaited_oks.contains(QVariant(data[i])))
				msg += QString("Ошибка НПК ОК. Изменился ОК %1 значение %2\n").arg(data[i], 4, 16, QChar('0')).arg(data[i+1]);
		}

		return msg.isEmpty() ? 0 : 1;
	}
	int getID() const
	{
		return 2;
	}
private:
	OKNPKReciever* _rec;
	QVariantList awaited_oks;
};


#endif
