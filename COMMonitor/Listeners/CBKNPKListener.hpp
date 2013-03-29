#ifndef CBKNPKLISTENER_HPP
#define CBKNPKLISTENER_HPP

#include "CrcUnit.h"

class CBKNPKVerifyer : public NPKVerifyer
{
public:
	CBKNPKVerifyer(NPKDataReciever* rec) : NPKVerifyer(rec)
	{
	}
	int Commit(const OMNI_msg& mko_msg, QString& msg)
	{
		auto res = this->NPKVerifyer::Commit(mko_msg, msg);

		int size = 0;
		const unsigned short* data = get_data(size);

		msg += QString("Ошибка НПК ЦБК. Изменилась конфигурация ЦБК %1 %2\n").arg(data[0], 4, 16, QChar('0')).arg(data[1]);

		return msg.isEmpty() ? 0 : 1;
	}
	int getID() const
	{
		return 3;
	}
private:
	QVariantList awaited_oks;
};


#endif