#include "application.h"

int MApplication::PODKLYUCHIT_IMIT_AB_impl(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (ab_imitator->is_on())
	{
		toProtocol("Имитатор уже включен");
		return SUCCESS;
	}
	ab_imitator->turn_on();
	if (!ab_imitator->isRunning())
		ab_imitator->start();
	return SUCCESS;
}

int MApplication::OTKLYUCHIT_IMIT_AB_impl(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
	{
		toProtocol("Имитатор уже выключен");
		return SUCCESS;
	}
	ab_imitator->turn_off();
	return SUCCESS;
}

int MApplication::ZAPUSTIT_IMIT_AB_impl(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->start_program();
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_AB_impl(int MKO, int ADR, int PODADR, QVariantList SD1)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->add_data(Imit(1, PODADR, SD1));
	return SUCCESS;
}

int MApplication::ZADAT_PAUZA_IMIT_AB_impl(int MKO, int ADR, int PAUZA)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->add_data(Imit(0, 0, QVariantList() << PAUZA));
	return SUCCESS;
}

int MApplication::OCHISTIT_IMIT_AB_impl(int MKO, int ADR)
{
	AB_Imitator* ab_imitator = get_ab_imitator(MKO, ADR);
	if (!ab_imitator->is_on())
		throw std::exception("Сначала включите имитатор");
	ab_imitator->clear_data();
	return SUCCESS;
}

int MApplication::IMITACIYA_UKP_impl(int VKL, QString BV)
{
	if (VKL == 1)
		ukp_imitator->turn_on(get_bv_seconds(BV));
	else
		ukp_imitator->turn_off(get_bv_seconds(BV));
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_UKP_impl(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1)
{
	QMap<QString, int>::iterator itr = ukp_map.find(MASSIV);
	if (itr == ukp_map.end())
		LOG_AND_RETURN("Передано имя несуществующего массива", ARGUMENT_ERROR);
	ukp_imitator->add_data(itr.value(), get_bv_seconds(BV), NOM1_ZNACH1);
	return SUCCESS;
}