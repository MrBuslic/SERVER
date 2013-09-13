#include "ukp_imit.h"
UKP_Imitator::UKP_Imitator() : QThread(), imit_start(CreateEventA(0, false, false, "imit_ukp_start")),on(false)
{
	connect(&bku_timer, SIGNAL(timeout()), this, SLOT(bku_timer_slot()));
}

void UKP_Imitator::turn_on()
{
	on = true;
	OMNI_Abonent* ab = omni_handler->getAbonent(CHANNEL_1, 27);
	if (ab == NULL)
		omni_handler->addAbonent(CHANNEL_1, 27, true);
	SetEvent(imit_start);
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
}
