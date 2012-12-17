#pragma warning (push, 0)
#include <exception>
#pragma warning (pop)

#include "OmnibusASN.h"
#include "OMNIBUSModule.h"
#include "IRQListener.hpp"

void OmnibusASN::waitASN(int timeout, bool time_control)
{
	OMNI_Abonent* abonent = omni.getDefaultAbonent((*omni)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto ver = (*omni)->getDefaultListener<Verifyer>(OMNIBUSModule::DYN_STOP);
	auto rec = ver->get_Reciever();

	abonent->setBlockingListener(OMNIBUSModule::DYN_DATA, rec, timeout);

	ver->setSuccessCodes(boost::assign::list_of(TTPO_Codes::ZAPROS0_SUC));
	abonent->setBlockingListener(OMNIBUSModule::DYN_STOP, ver, ver->getTimeout());

	abonent->reset_listeners();

	omni.Listen(abonent, boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(&omni)));
	
	//Данные с 5го подадреса
	QVariantList words = rec->get_data();
		
	int processed = words[0].toInt();
	if (!(words[1].toInt() != 0) || (words[2].toInt() != 0))
		throw std::exception(QString("Ошибка при обработке прерываний: обработано %1, пропущено %2, лишних %3").arg(processed).arg(words[1].toInt()).arg(words[2].toInt()).toLocal8Bit().data());
	if (time_control)
	{
		if (words.count() < 8)
			throw std::exception(QString("Ошибка при обработке прерываний: принято недостаточно слов для анализа (%1 из 8)").arg(words.count()).toLocal8Bit().data());

		if (words[5].toInt() != 0)
			throw std::exception(QString("Ошибка при обработке прерываний: наличие ошибок в коде времени с АСН в количестве %1").arg(words[5].toInt()).toLocal8Bit().data());
		if (words[6].toInt() != 0)
			throw std::exception(QString("Ошибка при обработке прерываний: наличие ошибок обмена по МКО с АСН %1").arg(words[6].toInt()).toLocal8Bit().data());
		if (words[7].toInt() != 0)
			throw std::exception(QString("Ошибка при обработке прерываний: наличие ошибок в расшифровке кода времени с АСН %1").arg(words[7].toInt()).toLocal8Bit().data());

	}
	SSignalClass::Instance().toProtocol(QString("Успешно обработано %1 прерываний").arg(processed));
}