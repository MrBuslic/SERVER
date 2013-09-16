#include "ukp_imit.h"
UKP_Imitator::UKP_Imitator() : QThread(), on(false)
{
	connect(&bku_timer, SIGNAL(timeout()), this, SLOT(bku_timer_slot()));
}

void UKP_Imitator::turn_on()
{
	on = true;
	OMNI_Abonent* ab = omni_handler->getAbonent(CHANNEL_1, 27);
	if (ab == NULL)
		omni_handler->addAbonent(CHANNEL_1, 27, true);
	bku_timer.start(1000);
}

void UKP_Imitator::turn_off()
{
	on = false;
	bku_timer.stop();
	OMNI_Abonent* ab = omni_handler->getAbonent(CHANNEL_1, 27);
	if (ab != NULL)
		omni_handler->removeAbonent(CHANNEL_1, 27, true);
}

void UKP_Imitator::bku_timer_slot()
{
	//omni_handler->g
}

void UKP_Imitator::add_data(int subadr, int BV, QVariantList _data)
{
	UKP_DATA::iterator ukp_itr = imit_data.find(BV);
	if (ukp_itr == imit_data.end())
		int a=0;//todo: инициализация пустого map для этого BV
	ARRAY_DATA::iterator array_itr = ukp_itr->find(subadr);
	if (array_itr == ukp_itr->end())
		throw std::exception("Недопустимый подадрес для имитатора УКП");
	for (QVariantList::iterator itr = _data.begin(); itr != _data.end(); ++itr)
	{
		array_itr.value().at(itr->toList().at(0).toInt()) =  itr->toList().at(1).toInt();
	}
}

void UKP_Imitator::BV_Slot(int bv, QDateTime UTC)
{
	cur_BV = bv;
	cur_UTC = UTC;
	bku_timer.stop();
	bku_timer.start(1000);
}