#include "application.h"

#include "reader.h"

void MApplication::updateOLSConfig()
{
	pVerificator = std::make_unique<Verificator_t>(*pConfig);
	// TODO: установить параметры ОЛСов - частоту, тактирование и загрузить данные
}

int MApplication::MBK04_TEST_ZAGRUZIT_impl(QString IMYA_FAJLA)
{
	pConfig = std::make_unique<OutputBatch_t>();
	pConfig->loadFromFile(IMYA_FAJLA);
	updateOLSConfig();
	return SUCCESS;
}

int MApplication::MBK04_TEST_PARAMETRY_impl(int CHASTOTA)
{
	if (!pConfig.get())
		LOG_AND_RETURN("Сценарий тестирования не загружен", ARGUMENT_ERROR);

	pConfig->setFrequency(CHASTOTA);
	updateOLSConfig();
	return SUCCESS;
}

int MApplication::MBK04_TEST_SOXR_REZULTAT_impl(QString IMYA_FAJLA)
{
	return NOT_IMPLEMENTED;
}

int MApplication::MBK04_TEST_PUSK_impl()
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
