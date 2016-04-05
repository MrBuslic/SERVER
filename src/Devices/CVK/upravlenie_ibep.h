
private:
	int SOSTOYANIE_IBEP_impl_CVK(QVariant& IMYA);
	int INFORMACIYA_IBEP_impl_CVK(QVariant& IMYA);
	int PODKL_K_IBEP_impl_CVK();
	int OTKL_IBEP_impl_CVK();
	int USTANOVKA_NAPR_IBEP_impl_CVK(double NAPR);
	int PODKL_KOMMUT_BS_impl_CVK();
	int OTKL_KOMMUT_BS_impl_CVK();
	int PODKL_NEKOMMUT_BS_impl_CVK();
	int OTKL_NEKOMMUT_BS_impl_CVK();
	int PERIOD_TOKA_UTECHKI_impl_CVK(int VREMYA);
	int VKL_KONTROL_TOKA_UTECHKI_impl_CVK();
	int OTKL_KONTROL_TOKA_UTECHKI_impl_CVK();
	int PODKL_K_CVK_impl_CVK();
	int OTKL_CVK_impl_CVK();
	int USTANOVIT_NPK_MOSHH_impl_CVK(int N, QString PR);
	int SNYAT_NPK_MOSHH_impl_CVK();
	int USTANOVIT_NPK_IZOLYACII_impl_CVK(int R, QString PR);
	int SNYAT_NPK_IZOLYACII_impl_CVK();
	void createCVKSettings();
	void connectFunctions();