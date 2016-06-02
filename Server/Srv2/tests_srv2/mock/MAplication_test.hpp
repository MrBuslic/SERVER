class MAplication_test : public MApplication
{
public:
	int run_ZADAT_IMIT_INF_CBK_impl(QVariantList IMYA1)
	{
		return ZADAT_IMIT_INF_CBK_impl(IMYA1);
	}
	
	int run_ZADAT_IMIT_SP_impl(QVariantList ETALON1)
	{
		return ZADAT_IMIT_SP_impl(ETALON1);
	}
	
	int run_ZADAT_IMIT_KVIT_impl(QString IMYA)
	{
		return ZADAT_IMIT_KVIT_impl(IMYA);
	}

	int run_ZADAT_IMIT_SCHBI_impl(QVariantList SCHBI1)
	{
		return ZADAT_IMIT_SCHBI_impl(SCHBI1);
	}

	int run_KONTROL_AI_ADS_impl(QVariantList NOMER1) 
	{
		return KONTROL_AI_ADS_impl(NOMER1);
	}

	int run_KONTROL_AI_LINIYA_impl(QString LINIYA, QVariantList NOMER1)
	{
		return KONTROL_AI_LINIYA_impl(LINIYA, NOMER1);
	}
};