#include "OmnibusASN.h"
#include "OMNIBUSModule.h"
#include <exception>
#include "IRQListener.hpp"

void OmnibusASN::waitASN(int timeout)
{
	OMNI_Abonent* abonent = omni.getDefaultAbonent((*omni)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	auto rec = (*omni)->getDefaultListener<BaseReciever>(OMNIBUSModule::DYN_DATA);
	abonent->setBlockingListener(OMNIBUSModule::DYN_DATA, rec, timeout);
	
	auto ver = (*omni)->getDefaultListener<Verifyer>(OMNIBUSModule::DYN_STOP);
	ver->setAwaitableMsgs(boost::assign::map_list_of(TTPO_Codes::ZAPROS0_SUC, "Контроль запрос 0 успешно завершен"));

	abonent->setBlockingListener(OMNIBUSModule::DYN_STOP, ver, ver->getTimeout());
	abonent->reset_listeners();

	omni.Listen(abonent, boost::shared_ptr<BaseSaver>(new MKPA_MKOReader(&omni)));
	
	//Данные с 5го подадреса
	QVariantList words = rec->get_data();
		
	int processed = words[0].toInt();
	if (!(words[1].toInt() != 0) || (words[2].toInt() != 0))
		throw std::exception(QString("Ошибка при обработке прерываний: обработано %1, пропущено %2, лишних %3").arg(processed).arg(words[1].toInt()).arg(words[2].toInt()).toLocal8Bit().data());

	SSignalClass::Instance().toProtocol(QString("Успешно обработано %1 прерываний").arg(processed));
}