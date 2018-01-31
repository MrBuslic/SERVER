#include "application.h"

#include "reader.h"

void MApplication::updateOLSConfig()
{
	pVerificator = std::make_unique<Verificator_t>(pConfig.get(), loadedTestFn);
	(*SMBK04Module::Instance())->set_output_freq(static_cast<float>(1.0 / pConfig->getFrequency()));
	// TODO: установить параметры ОЛСов - частоту, тактирование и загрузить данные
}

int MApplication::MBK04_TEST_ZAGRUZIT(QString IMYA_FAJLA)
{
	pConfig.reset();
	pVerificator.reset();
	pConfig = std::make_unique<OutputBatch_t>();
	//pConfig->loadFromFile(IMYA_FAJLA);
	pConfig->loadFromFileAndCache(IMYA_FAJLA);
	loadedTestFn = IMYA_FAJLA;
	updateOLSConfig();

	toProtocol(QString("Частота выдачи: %1").arg(pConfig->getFrequency()));
	toProtocol(QString("Стимулов для выдачи: %1").arg(pConfig->getStimuls().count()));


	return SUCCESS;
}

int MApplication::MBK04_TEST_PARAMETRY(int CHASTOTA)
{
	if (!pConfig.get())
		LOG_AND_RETURN("Сценарий тестирования не загружен", ARGUMENT_ERROR);

	pConfig->setFrequency(CHASTOTA);
	updateOLSConfig();
	return SUCCESS;
}

int MApplication::MBK04_TEST_SOXR_REZULTAT(QString IMYA_FAJLA)
{
	result.SaveTo(IMYA_FAJLA);
	return SUCCESS;
}

int MApplication::MBK04_TEST_PUSK()
{
	if (!pConfig.get())
		LOG_AND_RETURN("Сценарий тестирования не загружен", ARGUMENT_ERROR);

	auto mbk04 = (*SMBK04Module::Instance());

	mbk04->set_output_freq(static_cast<float>(1.0 / pConfig->getFrequency()));

	auto& configs = pVerificator->getConfig();
	for (int n_ols = 0; n_ols < pConfig->getDevices(); n_ols++)
	{
		mbk04->set_ols_data(n_ols, pConfig->getStimuls().count(), configs.at(n_ols).outputMask, configs.at(n_ols).outputValues);
	}
	bool tt = OLSModuleDevice::received;
	toProtocol(OLSModuleDevice::received ? "флаг не сброшен" : "флаг сброшен");
	mbk04->start_gen();
	Sleep(100);
	mbk04->wait_received(pConfig->getStimuls().count(), pConfig->getDevices());


	int stimuls_count = pConfig->getStimuls().count();

	QList<QByteArray> ols_data = mbk04->read_data(pConfig->getStimuls().count(), pConfig->getDevices());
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

static int QVariantListToMask(const QVariantList& src)
{
	int channelMask = 0;

	for (int nChan = 0; nChan < MFSKModuleDevice::CHANNELS; ++nChan)
	{
		bool ok;
		int val = src[nChan].toInt(&ok);
		if (!ok || (val < 0) || (val > 1))
			throw std::exception("Недопустимое значение элемента массива");

		if (val)
			channelMask |= 1 << (nChan + 1);
	}

	return channelMask;

}

int MApplication::MBK04_KONF_MFSK24E(QVariantList MASKA1, QVariantList NOV_ZNACH1)
{
	if (MASKA1.length() != MFSKModuleDevice::CHANNELS)
		LOG_AND_RETURN("Ожидается 24 значения в аргументе МАСКА", ARGUMENT_ERROR);

	if (NOV_ZNACH1.length() != MFSKModuleDevice::CHANNELS)
		LOG_AND_RETURN("Ожидается 24 значения в аргументе НОВ_ЗНАЧ", ARGUMENT_ERROR);

	int maskZero = 0, maskOnes = 0;
	
	for (int nChan = 0; nChan < MFSKModuleDevice::CHANNELS; ++nChan)
	{
		bool ok;
		int maskBit = MASKA1[nChan].toInt(&ok);
		if (!ok || (maskBit < 0) || (maskBit > 1))
			throw std::exception("Недопустимое значение элемента массива МАСКА");

		if (maskBit == 0)
			continue;

		int valBit = NOV_ZNACH1[nChan].toInt(&ok);
		if (!ok || (valBit < 0) || (valBit > 1))
			throw std::exception("Недопустимое значение элемента массива НОВ_ЗНАЧ");

		if (valBit)
		{
			maskOnes |= 1 << (nChan + 1);
		}
		else
		{
			maskZero |= 1 << (nChan + 1);
		}
	}

	(*SMFSKModule::Instance())->SetChannels(maskOnes);
	(*SMFSKModule::Instance())->UnsetChannels(maskZero);

	return SUCCESS;
}

int MApplication::MBK04_IMP_KOM_MFSK24E(QVariantList MASKA1, double T)
{
	if (MASKA1.length() != MFSKModuleDevice::CHANNELS)
		LOG_AND_RETURN("Ожидается 24 значения в аргументе МАСКА", ARGUMENT_ERROR);

	if (T <= 0)
		LOG_AND_RETURN("Неверное значение времени", ARGUMENT_ERROR);

	int channelMask = QVariantListToMask(MASKA1);

	(*SMFSKModule::Instance())->PulseChannelsAsync(channelMask, static_cast<int>(T * 1000));

	return SUCCESS;
}
