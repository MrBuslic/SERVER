#include "application.h"

int MApplication::USTANOVIT_OBMEN_MKO_impl(int NOMER)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	if (NOMER == 2)
	{
		(*tmp_handler)->set_auto_bus(true);
	}
	else
	{
		(*tmp_handler)->set_auto_bus(false);
	}

	(*tmp_handler)->setSelectedChannel(CHANNELS(NOMER));

	return SUCCESS;
}



int MApplication::USTANOVIT_LINIYA_MKO_impl(QString LINIYA)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->setLineC(LINIYA == "Œ");

	return SUCCESS;
}

int MApplication::USTANOVIT_ISKAZHENIYA_MKO_impl(QString IMYA, int ZNACH,
	int CHISLO, int POZ, int BIT)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->setErrorOn(true);
	(*tmp_handler)->setErrorType(IMYA.toStdString(), ZNACH, CHISLO, POZ, BIT);

	return SUCCESS;
}

int MApplication::SNYAT_ISKAZHENIYA_MKO_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->setErrorOn(false);

	return SUCCESS;
}

int MApplication::ZAPIS_AB_NEP_impl(int A, int P_A, QVariantList SD1)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("«¿œ¿¡", A, P_A, SD1);

	return SUCCESS;
}

int MApplication::CHTENIE_AB_NEP_impl(int A, int P_A, int CHSD)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("◊“¿¡", A, P_A, QVariantList() << CHSD);
	emit dataReady();
	QString tmp_str = "œÓ˜ËÚ‡Ì˚ ‰‡ÌÌ˚Â:";
	for (int i = 0; i< CHSD; i++)
		tmp_str += QString(" 0x%1").arg((*tmp_handler)->val[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return SUCCESS;
}

int MApplication::VYDAT_OU_NEP_impl(QString IMYA, int A)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command(IMYA, A, 31, QVariantList());

	return SUCCESS;
}



int MApplication::ZADAT_NAPRYAZHENIE_impl(int NAPR, int chan)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	(*tmp_handler)->setAmplitude(NAPR, static_cast<CHANNELS>(chan));

	//(*tmp_handler)->WriteToAbonentCycle(CHANNEL_1, 3, 8,
	//	QVariantList() << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3, NAPR);

	//(*tmp_handler)->WriteToAbonentCycle(CHANNEL_2, 4, 9,
	//	QVariantList() << 4 << 5 << 6 << 4 << 5 << 6 << 4 << 5 << 6, chan);

	return SUCCESS;
}

int MApplication::PEREZAGRUZIT_MONITOR_impl()
{
	SSignalClass::Instance().get_Monitor()->reset_monitor();
	return SUCCESS;
}