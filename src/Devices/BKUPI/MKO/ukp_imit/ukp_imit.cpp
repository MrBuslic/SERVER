#include "ukp_imit.h"
UKP_Imitator::UKP_Imitator() : QThread(), imit_start(CreateEventA(0, false, false, "imit_ukp_start")),on(false)
{
}

void UKP_Imitator::turn_on()
{
	on = true;
	//OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	//if (ab == NULL)
	//	omni_handler->addAbonent(chan, addr, true);
	//SetEvent(imit_start);
}

void UKP_Imitator::turn_off()
{
	on = false;
	//OMNI_Abonent* ab = omni_handler->getAbonent(chan, addr);
	//if (ab != NULL)
	//	omni_handler->removeAbonent(chan, addr, true);
}

void UKP_Imitator::run()
{
}

void UKP_Imitator::add_data(int subadr, int BV, QVariantList _data)
{
}
