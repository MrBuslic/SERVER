#include "application.h"
int MApplication::PODKLYUCHIT_PK_MT()
{
	int res = SUCCESS;
	try
	{
		res = PODKLYUCHIT_PK_MT_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе PODKLYUCHIT_PK_MT. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::OTKLYUCHIT_PK_MT()
{
	int res = SUCCESS;
	try
	{
		res = OTKLYUCHIT_PK_MT_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе OTKLYUCHIT_PK_MT. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::NACHALO_RABOTY_PK_MT()
{
	int res = SUCCESS;
	try
	{
		res = NACHALO_RABOTY_PK_MT_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе NACHALO_RABOTY_PK_MT. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAVERSHENIE_RABOTY_PK_MT()
{
	int res = SUCCESS;
	try
	{
		res = ZAVERSHENIE_RABOTY_PK_MT_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе ZAVERSHENIE_RABOTY_PK_MT. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAGRUZIT_REZHIMY_IMSS_PR(int NOMER_IMSS, double CHASTOTA_PRD, double SKOROST_GS_PRD, double CHASTOTA_PRM, double SKOROST_GS_PRM, QString DEKODER)
{
	int res = SUCCESS;
	try
	{
		res = ZAGRUZIT_REZHIMY_IMSS_PR_impl(NOMER_IMSS, CHASTOTA_PRD, SKOROST_GS_PRD, CHASTOTA_PRM, SKOROST_GS_PRM, DEKODER);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе ZAGRUZIT_REZHIMY_IMSS_PR. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAGRUZIT_REZHIMY_IMSS_OSB(int NOMER_IMSS, int NOMER_LIN, int SKOROST_GS, QString REZHIM_PR, double CHASTOTA_SHPS, int KLYUCH_SHPS, QString STRUKTURA_SHPS)
{
	int res = SUCCESS;
	try
	{
		res = ZAGRUZIT_REZHIMY_IMSS_OSB_impl(NOMER_IMSS, NOMER_LIN, SKOROST_GS, REZHIM_PR, CHASTOTA_SHPS, KLYUCH_SHPS, STRUKTURA_SHPS);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе ZAGRUZIT_REZHIMY_IMSS_OSB. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::OTKLYUCHIT_IMSS(int NOMER_IMSS)
{
	int res = SUCCESS;
	try
	{
		res = OTKLYUCHIT_IMSS_impl(NOMER_IMSS);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе OTKLYUCHIT_IMSS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_SKOROST1_ADRES_X1_ADRES_Y1_ADRES_Z1_TIP_SIGNALA1)
{
	int res = SUCCESS;
	try
	{
		res = ZAGRUZIT_DANNYE_KANALOV_impl(TIP_KANALA1_NOMER_IMSS1_SKOROST1_ADRES_X1_ADRES_Y1_ADRES_Z1_TIP_SIGNALA1);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе ZAGRUZIT_DANNYE_KANALOV. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::NACHAT_SEANS_PK_MT()
{
	int res = SUCCESS;
	try
	{
		res = NACHAT_SEANS_PK_MT_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе NACHAT_SEANS_PK_MT. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAVERSHIT_SEANS_PK_MT(int& IMYA_PEREMENNOJ)
{
	int res = SUCCESS;
	try
	{
		res = ZAVERSHIT_SEANS_PK_MT_impl(IMYA_PEREMENNOJ);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе ZAVERSHIT_SEANS_PK_MT. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::NACHAT_SEANS_SXOS(int NOMER_SXOS)
{
	int res = SUCCESS;
	try
	{
		res = NACHAT_SEANS_SXOS_impl(NOMER_SXOS);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе NACHAT_SEANS_SXOS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::PROVERKA_CHAST_LIN(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z, QVariantList& IMYA_MASSIVA)
{
	int res = SUCCESS;
	try
	{
		res = PROVERKA_CHAST_LIN_impl(NOMER_IMSS, NOMER_LIN, ADRES_X, ADRES_Y, ADRES_Z, IMYA_MASSIVA);
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе PROVERKA_CHAST_LIN. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::NACHAT_PRIEM_IK8()
{
	int res = SUCCESS;
	try
	{
		res = NACHAT_PRIEM_IK8_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе NACHAT_PRIEM_IK8. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAVERSHIT_PRIEM_IK8()
{
	int res = SUCCESS;
	try
	{
		res = ZAVERSHIT_PRIEM_IK8_impl();
	}
	catch(std::logic_error& err)
	{
		toProtocol(err.what());
		res = LOGIC_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		res = DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка в операторе ZAVERSHIT_PRIEM_IK8. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
