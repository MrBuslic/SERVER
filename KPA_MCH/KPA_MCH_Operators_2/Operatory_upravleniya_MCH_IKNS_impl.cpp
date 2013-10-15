#include "application.h"
int MApplication::PODKLYUCHIT_IKNS()
{
	int res = SUCCESS;
	try
	{
		res = PODKLYUCHIT_IKNS_impl();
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
		toProtocol(QString("Неизвестная ошибка в операторе PODKLYUCHIT_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::OTKLYUCHIT_IKNS()
{
	int res = SUCCESS;
	try
	{
		res = OTKLYUCHIT_IKNS_impl();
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
		toProtocol(QString("Неизвестная ошибка в операторе OTKLYUCHIT_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::NACHALO_RABOTY_IKNS()
{
	int res = SUCCESS;
	try
	{
		res = NACHALO_RABOTY_IKNS_impl();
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
		toProtocol(QString("Неизвестная ошибка в операторе NACHALO_RABOTY_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAVERSHENIE_RABOTY_IKNS()
{
	int res = SUCCESS;
	try
	{
		res = ZAVERSHENIE_RABOTY_IKNS_impl();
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
		toProtocol(QString("Неизвестная ошибка в операторе ZAVERSHENIE_RABOTY_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAGRUZIT_SCENARIJ_IKNS(int NOMER_SCENARIYA)
{
	int res = SUCCESS;
	try
	{
		res = ZAGRUZIT_SCENARIJ_IKNS_impl(NOMER_SCENARIYA);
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
		toProtocol(QString("Неизвестная ошибка в операторе ZAGRUZIT_SCENARIJ_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::NACHAT_SEANS_IKNS()
{
	int res = SUCCESS;
	try
	{
		res = NACHAT_SEANS_IKNS_impl();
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
		toProtocol(QString("Неизвестная ошибка в операторе NACHAT_SEANS_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAVERSHIT_SEANS_IKNS()
{
	int res = SUCCESS;
	try
	{
		res = ZAVERSHIT_SEANS_IKNS_impl();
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
		toProtocol(QString("Неизвестная ошибка в операторе ZAVERSHIT_SEANS_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::ZAPUSTIT_SCENARIJ_IKNS(int NOMER_SCENARIYA)
{
	int res = SUCCESS;
	try
	{
		res = ZAPUSTIT_SCENARIJ_IKNS_impl(NOMER_SCENARIYA);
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
		toProtocol(QString("Неизвестная ошибка в операторе ZAPUSTIT_SCENARIJ_IKNS. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::KONTROL_PROXOZHDENIYA_SU(QString TIP)
{
	int res = SUCCESS;
	try
	{
		res = KONTROL_PROXOZHDENIYA_SU_impl(TIP);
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
		toProtocol(QString("Неизвестная ошибка в операторе KONTROL_PROXOZHDENIYA_SU. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::PEREDAT_MASSIV_MDI(QVariantList SD1)
{
	int res = SUCCESS;
	try
	{
		res = PEREDAT_MASSIV_MDI_impl(SD1);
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
		toProtocol(QString("Неизвестная ошибка в операторе PEREDAT_MASSIV_MDI. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::PEREDAT_MASSIV_MKI(QVariantList SD1)
{
	int res = SUCCESS;
	try
	{
		res = PEREDAT_MASSIV_MKI_impl(SD1);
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
		toProtocol(QString("Неизвестная ошибка в операторе PEREDAT_MASSIV_MKI. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::PEREDAT_IOK_BALOI(QVariantList SD1)
{
	int res = SUCCESS;
	try
	{
		res = PEREDAT_IOK_BALOI_impl(SD1);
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
		toProtocol(QString("Неизвестная ошибка в операторе PEREDAT_IOK_BALOI. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::KONTROL_BALOI_ZAVERSHEN(QString REZULTAT)
{
	int res = SUCCESS;
	try
	{
		res = KONTROL_BALOI_ZAVERSHEN_impl(REZULTAT);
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
		toProtocol(QString("Неизвестная ошибка в операторе KONTROL_BALOI_ZAVERSHEN. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
int MApplication::PEREDAT_MASSIV_KPI(QVariantList SD1)
{
	int res = SUCCESS;
	try
	{
		res = PEREDAT_MASSIV_KPI_impl(SD1);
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
		toProtocol(QString("Неизвестная ошибка в операторе PEREDAT_MASSIV_KPI. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
