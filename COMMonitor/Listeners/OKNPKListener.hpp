#ifndef OKNPKLISTENERS_HPP
#define OKNPKLISTENERS_HPP

#include "MonitorListener.hpp"

class OKNPKVerifyer : public NPKVerifyer
{
public:
	OKNPKVerifyer(const QVariantList& oks, NPKDataReciever* rec) : NPKVerifyer(rec)
	{
		awaited_oks = oks;
	}
	int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		auto res = this->NPKVerifyer::Commit(mko_msg, msg);

		int size = 0;
		const unsigned short* data = get_data(size);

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
	QVariantList awaited_oks;
};


#endif
