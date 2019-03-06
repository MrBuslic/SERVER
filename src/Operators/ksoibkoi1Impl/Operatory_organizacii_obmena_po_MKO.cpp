#include "application.h"

int MApplication::USTANOVIT_OBMEN_MKO(int NOMER)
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

	if ((*tmp_handler)->getController(CHANNELS(NOMER)) == NULL)
	{
		(*tmp_handler)->ForceController(CHANNELS(NOMER));
	}

	return SUCCESS;
}



int MApplication::USTANOVIT_LINIYA_MKO(QString LINIYA)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->setLineC(LINIYA == "О");

	return SUCCESS;
}

int MApplication::USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH,
	int CHISLO, int POZ, int BIT)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->setErrorOn(true);
	(*tmp_handler)->setErrorType(IMYA.toStdString(), ZNACH, CHISLO, POZ, BIT);

	return SUCCESS;
}

int MApplication::SNYAT_ISKAZHENIYA_MKO()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->setErrorOn(false);

	return SUCCESS;
}

int MApplication::ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("ЗАПАБ", A, P_A, SD1);

	return SUCCESS;
}

int MApplication::CHTENIE_AB_NEP(int A, int P_A, int CHSD)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("ЧТАБ", A, P_A, QVariantList() << CHSD);
	emit dataReady();
	QString tmp_str = "Прочитаны данные:\n";
	for (int i = 0; i < CHSD; i++)
	{
		tmp_str += QString(" 0x%1").arg((*tmp_handler)->val[i].toInt(), 4, 16, QChar('0'));
		if ((i % 4) == 3)
			tmp_str += "  ";
		if ((i % 8) == 7)
			tmp_str += "\n";

	}
	toProtocol(tmp_str);
	return SUCCESS;
}

int MApplication::VYDAT_OU_NEP(QString IMYA, int A)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command(IMYA, A, 31, QVariantList());

	return SUCCESS;
}



int MApplication::ZADAT_NAPRYAZHENIE(int NAPR, int chan)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	(*tmp_handler)->setAmplitude(NAPR, static_cast<CHANNELS>(chan));

	//(*tmp_handler)->WriteToAbonentCycle(CHANNEL_1, 3, 8,
	//	QVariantList() << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3, NAPR);

	//(*tmp_handler)->WriteToAbonentCycle(CHANNEL_2, 4, 9,
	//	QVariantList() << 4 << 5 << 6 << 4 << 5 << 6 << 4 << 5 << 6, chan);

	return SUCCESS;
}



int MApplication::PEREZAGRUZIT_MONITOR()
{
	SSignalClass::Instance().get_Monitor()->reset_monitor();
	return SUCCESS;
}

int MApplication::ZAPIS_AB_NEP_FAJL(int A, int P_A, QString IMYA_FAILA, int ZAD)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	QFile in_file(IMYA_FAILA);
	QDataStream in_stream(&in_file);
	in_file.open(QIODevice::ReadOnly);
	QVariantList words_list;
	unsigned short word;
	while (!in_stream.atEnd())
	{
		in_stream >> word;
		words_list << word;
	}
	in_file.close();
	(*tmp_handler)->WriteToAbonentBigData((*tmp_handler)->getSelectedChannel(), A, P_A, words_list, ZAD);

	return SUCCESS;
}