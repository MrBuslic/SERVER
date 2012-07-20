#include "application.h"

int MApplication::USTANOVIT_OBMEN_MKO_impl(int NOMER)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setSelectedChannel(CHANNELS(NOMER));
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::USTANOVIT_LINIYA_MKO_impl(QString LINIYA)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setLineC(LINIYA == "О");
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::USTANOVIT_ISKAZHENIYA_MKO_impl()
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setDeviationC(true);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;	
}

int MApplication::SNYAT_ISKAZHENIYA_MKO_impl()
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->setDeviationC(false);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::ZAPIS_AB_NEP_impl(int A, int P_A, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.Apply_command("ЗАПАБ", A, P_A, SD1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::CHTENIE_AB_NEP_impl(int A, int P_A, int CHSD)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.Apply_command("ЧТАБ", A, P_A, QVariantList() << CHSD);
		emit dataReady();
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYDAT_OU_NEP_impl(QString IMYA, int A)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.Apply_command(IMYA, A, 31, QVariantList());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYDAT_NEP_SP_impl(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.ExecuteFromList(IMYA, SD1_ZNACHENIE1, false);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYDAT_NEP_KOM_impl(int KS, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		(*tmp_handler)->SendKsSd((*tmp_handler)->getSelectedChannel(), KS, SD1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::ZAPIS_AB_TPO_impl(int A, int P_A, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.Apply_command("АБЗАПАБ", A, P_A, SD1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::CHTENIE_AB_TPO_impl(int A, int P_A, int CHSD)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.Apply_command("АБЧТАБ", A, P_A, QVariantList() << CHSD);
		emit dataReady();
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYDAT_OU_TPO_impl(QString IMYA, int A)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.Apply_command(IMYA.insert(0, "АБ"), A, 31, QVariantList());
		emit dataReady();
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}
	return SUCCESS;
}

int MApplication::VYDAT_TPO_SP_impl(QString IMYA, QVariantList SD1_ZNACHENIE1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();

		tmp_handler.ExecuteFromList(IMYA, SD1_ZNACHENIE1, true);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return LOGIC_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYDAT_TPO_KOM_impl(int KS, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.SendKsSdTPO(KS, SD1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}


int MApplication::ZADAT_DANNYE_impl(int A, int P_A, QVariantList SDN_)
{
	try
	{
		if(A > 31)
			throw std::exception("Недопустимый адрес абонента");

		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		OMNI_Abonent* abonent = (*tmp_handler)->getAbonent((*tmp_handler)->getSelectedChannel(), A);
		
		if (abonent == NULL)
			throw std::exception("Выполнение невозможно. Имитатора абонента с таким адресом не существует");

		int cnt = SDN_.count();
		if(cnt > 32)
			throw std::exception("Превышение числа СД");

		
		boost::scoped_array<unsigned short> words(new unsigned short[cnt]);
		for (int i = 0; i < cnt; i++)
			words[i] = static_cast<unsigned short>(SDN_[i].toUInt());

		abonent->send_data_async(P_A, cnt, words.get());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}


int MApplication::VYDAT_DIR_impl(QVariantList SK1, QVariantList SD1)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.SendDir(SK1, SD1, 3000);

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::NOMER_KU_impl(QVariantList IMYA, QVariantList& NOMER){return NOT_IMPLEMENTED;}
int MApplication::IMYA_KU_impl(QVariantList NOMER, QVariantList& IMYA){return NOT_IMPLEMENTED;}

int MApplication::ZADAT_NAPRYAZHENIE_impl(int NAPR)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		(*tmp_handler)->setVoltage(NAPR);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}