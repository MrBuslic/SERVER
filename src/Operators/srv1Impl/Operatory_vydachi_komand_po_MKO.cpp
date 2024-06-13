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

	return SUCCESS;
}

int MApplication::USTANOVIT_VREMYA_OTVETA(int A, int MKO, int T)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	(*tmp_handler)->getAbonent(CHANNELS(MKO), A)->set_resp_time(T);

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
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("ЗАПАБ", A, P_A, SD1);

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

int MApplication::CHTENIE_AB_NEP(int A, int P_A, int CHSD)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("ЧТАБ", A, P_A, QVariantList() << CHSD);
	emit dataReady();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< CHSD; i++)
		tmp_str += QString(" 0x%1").arg((*tmp_handler)->val[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);
	return SUCCESS;
}

int MApplication::VYDAT_OU_NEP(QString IMYA, int A)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command(IMYA, A, 31, QVariantList());

	return SUCCESS;
}

int MApplication::VYDAT_NEP_SP(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.ExecuteFromList(IMYA, SD1_ZNACHENIE1, false);

	return SUCCESS;
}

int MApplication::VYDAT_NEP_KOM(int KS, QVariantList SD1)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("НЕПКОМ", KS, 0, SD1);

	return SUCCESS;
}

int MApplication::ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("АБЗАПАБ", A, P_A, SD1);

	return SUCCESS;
}

int MApplication::CHTENIE_AB_TPO(int A, int P_A, int CHSD)	
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command("АБЧТАБ", A, P_A, QVariantList() << CHSD);
	emit dataReady();
	QString tmp_str = "Прочитаны данные:";
	for (int i = 0; i< CHSD; i++)
		tmp_str += QString(" 0x%1").arg((*tmp_handler)->val[i].toInt(), 4, 16, QChar('0'));
	toProtocol(tmp_str);

	return SUCCESS;
}

int MApplication::VYDAT_OU_TPO(QString IMYA, int A)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.Apply_command(IMYA.insert(0, "АБ"), A, 31, QVariantList());
	emit dataReady();
	return SUCCESS;
}

int MApplication::VYDAT_TPO_SP(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

	tmp_handler.ExecuteFromList(IMYA, SD1_ZNACHENIE1, true);

	return SUCCESS;
}

int MApplication::VYDAT_TPO_KOM(int KS, QVariantList SD1)
{
	QMutexLocker locker(&mko_mutex);
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.SendKsSdTPO(KS, SD1);

	return SUCCESS;
}


int MApplication::ZADAT_DANNYE(int A, int P_A, QVariantList SDN_)
{
	if(A > 31)
		throw std::exception("Недопустимый адрес абонента");

	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	OMNI_Abonent* abonent = (*tmp_handler)->getAbonent((*tmp_handler)->getSelectedChannelAb(A), A);
		
	if (abonent == NULL)
		throw std::exception("Выполнение невозможно. Имитатора абонента с таким адресом не существует");

	int cnt = SDN_.count();
	boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
	for (int i = 0; i < cnt; i++)
		words[i] = static_cast<unsigned short>(SDN_[i].toUInt());

	if(cnt > 32)
		abonent->send_data_packet_async(P_A, cnt, words.get());
	else
		abonent->send_data_async(P_A, cnt, words.get());

	return SUCCESS;
}

int MApplication::ZADAT_DANNYE_OS(int A, int P_A, QVariantList SDN_, int OS)
{
	if (A > 31)
		throw std::exception("Недопустимый адрес абонента");

	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	OMNI_Abonent* abonent = (*tmp_handler)->getAbonent((*tmp_handler)->getSelectedChannelAb(A), A);

	if (abonent == NULL)
		throw std::exception("Выполнение невозможно. Имитатора абонента с таким адресом не существует");

	int cnt = SDN_.count();
	boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
	for (int i = 0; i < cnt; i++)
		words[i] = static_cast<unsigned short>(SDN_[i].toUInt());

	abonent->set_rwd(OS);

	if (cnt > 32)
		abonent->send_data_packet_async(P_A, cnt, words.get());
	else
		abonent->send_data_async(P_A, cnt, words.get());

	return SUCCESS;
}

int MApplication::VYDAT_DIR(QVariantList SK1, QVariantList SD1, int VREMYA)
{
	QMutexLocker locker(&mko_mutex);
	if (SK1.isEmpty())
		throw std::exception("Переданная команда пуста");
	if (VREMYA == 0)
		VREMYA = 3000;//todo Убрать, когда Тема пофиксит значения по-умолчанию
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.SendDir(SK1, SD1, VREMYA);

	return SUCCESS;
}

int MApplication::NOMER_KU(QVariantList IMYA1, QVariantList& NOMER)
{
	NOMER.clear();
	for (int i = 0; i < IMYA1.count(); i++)
	{
		int tmp = get_num_by_name(IMYA1[i].toString());
		if (tmp == 0)
			LOG_AND_RETURN(QString("Команда не найдена: %1").arg(IMYA1[i].toString()), LOGIC_ERROR);
		NOMER << tmp;
	}
	return SUCCESS;
}
int MApplication::IMYA_KU(QVariantList NOMER1, QVariantList& IMYA)
{
	IMYA.clear();
	for (int i = 0; i < NOMER1.count(); i++)
	{
		KIAK_COMMANDS::iterator itr = kiak_commands.find(NOMER1[i].toInt());
		if (itr == kiak_commands.end())
			LOG_AND_RETURN(QString("Команда не найдена: %1").arg(NOMER1[i].toString()), LOGIC_ERROR);
		IMYA << QString(itr->second.get<0>().c_str());
	}
	return SUCCESS;
}

int MApplication::ZADAT_NAPRYAZHENIE(int NAPR, int chan)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();


	//(*tmp_handler)->WriteToAbonentBigData(CHANNEL_2, 8, 3, QVariantList(), NAPR);

	(*tmp_handler)->setAmplitude(NAPR, static_cast<CHANNELS>(chan));

	//(*tmp_handler)->WriteToAbonentCycle(CHANNEL_2, 8, 2, 
	//	QVariantList() << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3 << 1 << 2 << 3, NAPR);
	//
	//(*tmp_handler)->WriteToAbonentCycle(CHANNEL_2, 4, 9, 
	//	QVariantList() << 4 << 5 << 6 << 4 << 5 << 6 << 4 << 5 << 6, chan);

	return SUCCESS;
}

int MApplication::PEREZAGRUZIT_MONITOR()
{
	SSignalClass::Instance().get_Monitor()->reset_monitor();
	return SUCCESS;
}