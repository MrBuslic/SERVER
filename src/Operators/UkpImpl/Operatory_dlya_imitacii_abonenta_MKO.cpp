#include "UKPapplication.h"

int MApplication::get_bv_seconds(const QString& bv)
{
	if (bv == "сейчас")
		return BV_MAX;
	return QTime::fromString("00:00:00", "hh:mm:ss").secsTo(QTime::fromString(bv, "hh:mm:ss"));
}

int MApplication::IMITACIYA_UKP(int VKL, QString BV)
{
	if (VKL == 1)
		ukp_imitator->turn_on(get_bv_seconds(BV));
	else
		ukp_imitator->turn_off(get_bv_seconds(BV));
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_UKP(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1)
{
	QMap<QString, int>::iterator itr = ukp_map.find(MASSIV);
	if (itr == ukp_map.end())
		LOG_AND_RETURN("Передано имя несуществующего массива", ARGUMENT_ERROR);
	ukp_imitator->add_data(itr.value(), get_bv_seconds(BV), NOM1_ZNACH1);
	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_IMIT_UKP_FAJL(QString FAJL)
{
	ukp_imitator->add_data(FAJL);
	return SUCCESS;
}

int MApplication::OPROS_IMIT_UKP(int& SOST)
{
	if(ukp_imitator != boost::shared_ptr<UKP_Imitator>())
	{
	SOST = ukp_imitator->Sost_imit_ukp();
	return SUCCESS;
	}
	return LOGIC_ERROR;

}

int MApplication::IGNOR_VREMYA_UKP()
{
	if(ukp_imitator != boost::shared_ptr<UKP_Imitator>())
	{
		ukp_imitator->set_time_ignore();
		return SUCCESS;
	}
	return LOGIC_ERROR;


}

