#include "application.h"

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

int MApplication::IMP_KOM_MFSK24E(QVariantList MASKA, double T)
{
	if (MASKA.length() != MFSKModuleDevice::CHANNELS)
		LOG_AND_RETURN("Ожидается 24 значения в аргументе МАСКА", ARGUMENT_ERROR);

	if (T <= 0)
		LOG_AND_RETURN("Неверное значение времени", ARGUMENT_ERROR);

	int channelMask = QVariantListToMask(MASKA);

	auto& stuff = getModuleReference<STUFFModule>();
	stuff.switchDevice("РК");
	auto mfsk = (*stuff)->wanted_device<MFSKModuleDevice>("МФСК24");
	mfsk->PulseChannelsAsync(channelMask, static_cast<int>(T * 1000));

	return SUCCESS;
}

int MApplication::UST_VYX_MFSK24E(QVariantList MASKA, QVariantList NOV_ZNACH)
{
	if (MASKA.length() != MFSKModuleDevice::CHANNELS)
		LOG_AND_RETURN("Ожидается 24 значения в аргументе МАСКА", ARGUMENT_ERROR);

	if (NOV_ZNACH.length() != MFSKModuleDevice::CHANNELS)
		LOG_AND_RETURN("Ожидается 24 значения в аргументе НОВ_ЗНАЧ", ARGUMENT_ERROR);

	int maskZero = 0, maskOnes = 0;

	for (int nChan = 0; nChan < MFSKModuleDevice::CHANNELS; ++nChan)
	{
		bool ok;
		int maskBit = MASKA[nChan].toInt(&ok);
		if (!ok || (maskBit < 0) || (maskBit > 1))
			throw std::exception("Недопустимое значение элемента массива МАСКА");

		if (maskBit == 0)
			continue;

		int valBit = NOV_ZNACH[nChan].toInt(&ok);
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

	auto& stuff = getModuleReference<STUFFModule>();
	stuff.switchDevice("РК");
	auto mfsk = (*stuff)->wanted_device<MFSKModuleDevice>("МФСК24");
	mfsk->SetChannels(maskOnes);
	mfsk->UnsetChannels(maskZero);

	return SUCCESS;
}
