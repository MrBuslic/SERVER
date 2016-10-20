#include "application.h"

#include "reader.h"

int MApplication::MBK04_TEST_ZAGRUZIT_impl(QString IMYA_FAJLA)
{
	return NOT_IMPLEMENTED;
}

int MApplication::MBK04_TEST_PARAMETRY_impl(int CHASTOTA)
{
	return (*SMBK04Module::Instance())->set_output_freq(1.0/CHASTOTA);
}

int MApplication::MBK04_TEST_SOXR_REZULTAT_impl(QString IMYA_FAJLA)
{
	return NOT_IMPLEMENTED;
}

int MApplication::MBK04_KONF_MFSK24E_impl(QVariantList MASKA1, QVariantList NOV_ZNACH1)
{
	return NOT_IMPLEMENTED;
}

int MApplication::MBK04_IMP_KOM_MFSK24E_impl(QVariantList MASKA1, double T)
{
	return NOT_IMPLEMENTED;
}
