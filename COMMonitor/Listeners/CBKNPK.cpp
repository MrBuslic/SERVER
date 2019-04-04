#include "CBKNPK.h"

CBKNPKVerifyer::CBKNPKVerifyer(NPKDataReciever* rec) : NPKVerifyer(rec)
{
}

void CBKNPKVerifyer::Commit(const OMNI_msg::SPtr& mko_msg)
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

void NPKDataReciever::Commit(const OMNI_msg::SPtr& mko_msg  )
{
	if (!active)
		return;

	if(mko_msg->addr != 1 || mko_msg->saddr != 5)
		return;

	for(auto itr = mko_msg->words.begin(); itr != mko_msg->words.end(); ++itr)
		data.append(itr->toInt());
}

const unsigned short* NPKDataReciever::get_data(int& size) const
{
	size = data.size();
	return data.data();
}

void NPKVerifyer::Commit(const OMNI_msg::SPtr& mko_msg)
{
	if(mko_msg->addr != 1 || mko_msg->saddr != 4 || mko_msg->words[0].toInt() != 0x0004)
		return;

	int size = 0;
	const unsigned short* data = _rec->get_data(size);
	auto clr = std::auto_ptr<NPKDataReciever::Wiper>(_rec->ClearOnExit());

	if(mko_msg->words.size() != 3)
	{
		throw NPKException("Нераспознанный ответ от ТТПО. Ошибка обработки НПК ОК.", NPKException::TPO);
	}

	int CRC = CalcCrc16((void*)(data + (size - mko_msg->words[1].toInt()/2)), mko_msg->words[1].toInt());

	if(mko_msg->words[2].toInt() != CRC)
	{
		QString errStr = QString("Несравнение контрольных сумм сообщения НПК ОК. Ожидалось %1, принято %2").arg(CRC).arg(mko_msg->words[2].toInt());
		throw NPKException(errStr.toLocal8Bit().data(), NPKException::TPO);
	}
}

void TPOAnswerListener::Commit(const OMNI_msg::SPtr& mko_msg)
{
	if (!active)
		return;

	if(mko_msg->addr != 1 || mko_msg->saddr != 4 || mko_msg->words[0].toInt() == 0x0003)
		return;

	throw TpoDataException("Прием незапланированных данных на 4м и 5м подадресах.");
}
