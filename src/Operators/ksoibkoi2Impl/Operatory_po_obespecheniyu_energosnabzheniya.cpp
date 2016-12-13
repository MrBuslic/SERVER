#include "application.h"
int MApplication::VKL_PIT_BKOI(QString NAPR)
{
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	if (ps_handler.PS_IS_ON())
	{
		toProtocol("БКОИ включен ранее");
		return SUCCESS;
	}
	ps_handler.PS_ON();
	ps_handler.PS_SET_VOLT(NAPR.toDouble());
	ps_handler.PS_SET_CURR(5);

	return SUCCESS;
}
int MApplication::VKL_PIT_POMEXA_BKOI()
{
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	(*ps_handler)->PS_SET_POMEH(27, 1.5, 100);

	return SUCCESS;


}
int MApplication::VYKL_PIT_BKOI()
{

	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	if (!ps_handler.PS_IS_ON())
	{
		toProtocol("БКОИ выключен ранее");
		return SUCCESS;
	}
	ps_handler.PS_OFF();
	return SUCCESS;
}
int MApplication::VKL_PIT_SERVIS()
{

	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 СЕРВИС");
	if (ps_handler.PS_IS_ON())
	{
		toProtocol("СЕРВИС включен ранее");
		return SUCCESS;
	}
	ps_handler.PS_ON();
	ps_handler.PS_SET_VOLT(9);
	ps_handler.PS_SET_CURR(2);

	return SUCCESS;
}
int MApplication::VYKL_PIT_SERVIS()
{
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 СЕРВИС");
	if (!ps_handler.PS_IS_ON())
	{
		toProtocol("СЕРВИС выключен ранее");
		return SUCCESS;
	}
	ps_handler.PS_OFF();
	return SUCCESS;
}
int MApplication::TOK_BKOI()
{
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	if (!ps_handler.PS_IS_ON())
	{
		toProtocol("БКОИ выключен");
		return SUCCESS;
	}
	toProtocol(QString("Текущий ток БКОИ %1").arg(ps_handler.PS_GET_CURR()));
	return SUCCESS;
}
int MApplication::TOK_SERVIS()
{
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 СЕРВИС");
	{
		toProtocol("СЕРВИС выключен");
		return SUCCESS;
	}
	toProtocol(QString("Текущий ток СЕРВИСА %1").arg(ps_handler.PS_GET_CURR()));
	return SUCCESS;
}
