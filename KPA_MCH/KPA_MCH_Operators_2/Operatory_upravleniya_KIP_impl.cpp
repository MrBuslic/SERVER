#include "application.h"
int MApplication::IZMERIT_MOSHHNOST(QString TRAKT, double ZATUXANIE, int CHASTOTA, int POLOSA, int ATTENYUACIYA, double& IMYA_PEREM)
{
	int res = SUCCESS;
	try
	{
		res = IZMERIT_MOSHHNOST_impl(TRAKT, ZATUXANIE, CHASTOTA, POLOSA, ATTENYUACIYA, IMYA_PEREM);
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
		toProtocol(QString("Неизвестная ошибка в операторе IZMERIT_MOSHHNOST. %1:%2").arg(__FILE__).arg(__LINE__));
		res = DRIVER_ERROR;
	}

	return res;
}
