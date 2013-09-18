#include "ukp_imit.h"
UKP_Imitator::UKP_Imitator() : QThread(), on(false)
{
	state_KK = 0;
	inf_KK = 0;
	tmci_KK = 0;
	tm_KK = 0;
	korrBKU_KK = 0;

	time_KK = 0;
	nav_KK = 0;
	orient_KK = 0;
	korrMCA_KK = 0;
	mci_KK = 0;
	upr_KK = 0;
	connect(&bku_timer, SIGNAL(timeout()), this, SLOT(bku_timer_slot()));
}

void UKP_Imitator::turn_on()
{
	on = true;
	ab = omni_handler->getAbonent(CHANNEL_1, 27);
	if (ab == NULL)
		ab = omni_handler->addAbonent(CHANNEL_1, 27, true);
	bku_timer.start(1000);
}

void UKP_Imitator::turn_off()
{
	on = false;
	bku_timer.stop();
	ab = omni_handler->getAbonent(CHANNEL_1, 27);
	if (ab != NULL)
		omni_handler->removeAbonent(CHANNEL_1, 27, true);
}

void UKP_Imitator::bku_timer_slot()
{
	state_KK++;
	inf_KK++;
	tmci_KK = 0;
	tm_KK = 0;
	korrBKU_KK = 0;
}

void UKP_Imitator::add_data(int subadr, int BV, QVariantList _data)
{
	UKP_DATA::iterator ukp_itr = imit_data.find(BV);
	if (ukp_itr == imit_data.end())
		imit_data.insert(BV, form_arrays());
	ARRAY_DATA::iterator array_itr = ukp_itr->find(subadr);
	if (array_itr == ukp_itr->end())
		throw std::exception("Недопустимый подадрес для имитатора УКП");
	for (QVariantList::iterator itr = _data.begin(); itr != _data.end(); ++itr)
	{
		array_itr.value()[itr->toList().at(0).toInt()] =  itr->toList().at(1).toInt();
	}
}

UKP_Imitator::ARRAY_DATA UKP_Imitator::form_arrays()
{
	ARRAY_DATA tmp_arrays;
	tmp_arrays.insert(2, boost::shared_array<unsigned short>(new unsigned short[31]));
	tmp_arrays.insert(3, boost::shared_array<unsigned short>(new unsigned short[252]));
	tmp_arrays.insert(5, boost::shared_array<unsigned short>(new unsigned short[640]));
	tmp_arrays.insert(6, boost::shared_array<unsigned short>(new unsigned short[14]));
	tmp_arrays.insert(7, boost::shared_array<unsigned short>(new unsigned short[27]));
	return tmp_arrays;
}

void UKP_Imitator::BV_Slot(int bv, QVariant UTC)
{
	cur_BV = bv*4;
	cur_UTC = UTC.toDateTime();
	bku_timer.stop();
	bku_timer.start(1000);
}