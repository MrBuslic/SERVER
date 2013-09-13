#include "CBKNPKListener.h"

CBKNPKVerifyer::CBKNPKVerifyer(NPKDataReciever* rec) : NPKVerifyer(rec)
{
}

void CBKNPKVerifyer::Commit(const OMNI_msg& mko_msg)
{
	this->NPKVerifyer::Commit(mko_msg);

	int size = 0;
	const unsigned short* data = get_data(size);

	throw TpoDataException(QString("Ошибка НПК ЦБК. Изменилась конфигурация ЦБК %1 %2\n").arg(data[0], 4, 16, QChar('0')).arg(data[1]).toLocal8Bit());
}

NPKDataReciever::Wiper::~Wiper()
{
	_dr->data.clear();
}

void NPKDataReciever::Commit(const OMNI_msg& mko_msg  )
{
	if(mko_msg.addr != 1 || mko_msg.saddr != 5)
		return;

	for(auto itr = mko_msg.words.begin(); itr != mko_msg.words.end(); ++itr)
		data.append(itr->toInt());
}

const unsigned short* NPKDataReciever::get_data(int& size) const
{
	size = data.size();
	return data.data();
}