#include "application.h"

#include "reader.h"

void MApplication::updateOLSConfig()
{
	pVerificator = std::make_unique<Verificator_t>(*pConfig);
	(*SMBK04Module::Instance())->set_output_freq(1.0 / pConfig->getFrequency());
	// TODO: установить параметры ОЛСов - частоту, тактирование и загрузить данные
}

int MApplication::MBK04_TEST_ZAGRUZIT_impl(QString IMYA_FAJLA)
{
	pConfig = std::make_unique<OutputBatch_t>();
	pConfig->loadFromFile(IMYA_FAJLA);
	updateOLSConfig();

	toProtocol(QString("Частота выдачи: %1").arg(pConfig->getFrequency()));
	toProtocol(QString("Стимулов для выдачи: %1").arg(pConfig->getStimuls().count()));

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
	result.SaveTo(IMYA_FAJLA);
	return SUCCESS;
}

int MApplication::MBK04_TEST_PUSK_impl()
{
	if (!pConfig.get())
		LOG_AND_RETURN("Сценарий тестирования не загружен", ARGUMENT_ERROR);

	(*SMBK04Module::Instance())->set_output_freq(1.0 / pConfig->getFrequency());

	auto& configs = pVerificator->getConfig();
	for (int n_ols = 0; n_ols < pConfig->getDevices(); n_ols++)
	{
		(*SMBK04Module::Instance())->set_ols_data(n_ols, pConfig->getStimuls().count(), configs.at(n_ols).outputMask, configs.at(n_ols).outputValues);
	}
	(*SMBK04Module::Instance())->start_gen();
	(*SMBK04Module::Instance())->wait_received(pConfig->getStimuls().count());


	int stimuls_count = pConfig->getStimuls().count();

	QList<QByteArray> ols_data = (*SMBK04Module::Instance())->read_data(pConfig->getStimuls().count(), pConfig->getDevices());
	//for (int i = 0; i < pConfig->getDevices(); i++)
	//{
	//	toProtocol("====================================");
	//	for (int j = 0; j < stimuls_count; j++)
	//	{
	//		QString tmp_str = "";
	//		for (int k = 0; k < 8; k++)
	//		{
	//			tmp_str += QString("%1").arg((unsigned char)(ols_data[i].data()[j*8+k]), 2, 16, QChar('0'));
	//		}
	//		toProtocol(tmp_str);
	//	}
	//}
	result = pVerificator->check(ols_data);
	result.setTimestamp(QDateTime::currentDateTime());
	toProtocol(result.getResult() ? "Ошибок не обнаружено." : "Есть несовпадения.");
	return SUCCESS;
}

int MApplication::MBK04_KONF_MFSK24E_impl(QVariantList MASKA1, QVariantList NOV_ZNACH1)
{
	return NOT_IMPLEMENTED;
}

int MApplication::MBK04_IMP_KOM_MFSK24E_impl(QVariantList MASKA1, double T)
{
	return NOT_IMPLEMENTED;
}
