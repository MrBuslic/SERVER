#ifndef OKNPKLISTENERS_HPP
#define OKNPKLISTENERS_HPP

#include "MonitorListener.hpp"

class OKNPKVerifyer : public NPKVerifyer
{
public:
	OKNPKVerifyer(NPKDataReciever* rec) 
		: NPKVerifyer(rec) { }

	void UpdateOKList(const QVariantList& oksToAdd, const QVariantList& oksToRemove)
	{
		// TODO: use <algorithm>?
		for (auto it=oksToAdd.begin(); it!=oksToAdd.end(); ++it)
		{
			if (!awaited_oks.contains(*it))
				awaited_oks.push_back(*it);
		}

		for (auto it=oksToRemove.begin(); it!=oksToRemove.end(); ++it)
		{
			awaited_oks.removeAll(*it);
		}
	}

	void Commit(const OMNI_msg& mko_msg) override
	{
		QString errMsg;
		try
		{
			this->NPKVerifyer::Commit(mko_msg);
		}
		catch (const NPKException& e)
		{
			errMsg = QString(e.what());
		}

		int size = 0;
		const unsigned short* data = get_data(size);

		for(int i = 0; i < size/2; i += 2)
		{
			if(awaited_oks.contains(QVariant(data[i])))
				errMsg += QString("Ошибка НПК ОК. Изменился ОК %1 значение %2\n").arg(data[i], 4, 16, QChar('0')).arg(data[i+1]);
		}

		if (errMsg.isEmpty())
			throw NPKException(errMsg.toLocal8Bit().data());
	}
private:
	QVariantList awaited_oks;
};


#endif
