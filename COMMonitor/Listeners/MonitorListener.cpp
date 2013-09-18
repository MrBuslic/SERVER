#include "MonitorListener.h"
#include "OKNPKListener.h"

void NPKVerifyer::Commit(const OMNI_msg& mko_msg)
{
	if(mko_msg.addr != 1 || mko_msg.saddr != 4 || mko_msg.words[0].toInt() != 0x0004)
		return;

	int size = 0;
	const unsigned short* data = _rec->get_data(size);
	auto clr = std::auto_ptr<NPKDataReciever::Wiper>(_rec->ClearOnExit());

	if(mko_msg.words.size() != 3)
	{
		throw NPKException("Нераспознанный ответ от ТТПО. Ошибка обработки НПК ОК.", 1);
	}

	int CRC = CalcCrc16((void*)(data + (size - mko_msg.words[1].toInt()/2)), mko_msg.words[1].toInt());

	if(mko_msg.words[2].toInt() != CRC)
	{
		QString errStr = QString("Несравнение контрольных сумм сообщения НПК ОК. Ожидалось %1, принято %2").arg(CRC).arg(mko_msg.words[2].toInt());
		throw NPKException(errStr.toLocal8Bit().data(), 1);
	}
}

void TPOAnswerListener::Commit(const OMNI_msg& mko_msg)
{
	if(mko_msg.addr != 1 || mko_msg.saddr != 4 || mko_msg.words[0].toInt() == 0x3)
		return;

	throw TpoDataException("Прием незапланированных данных на 4м и 5м подадресах.");
}
