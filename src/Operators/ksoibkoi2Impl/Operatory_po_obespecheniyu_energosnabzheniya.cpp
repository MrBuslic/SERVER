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
	double napr = 0.0;
	if (NAPR == "НОМ")
		napr = 27.0;
	if (NAPR == "МИН")
		napr = 25.5;
	if (NAPR == "МАКС")
		napr = 29.0;

	ps_handler.PS_SET_VOLT(napr);
	ps_handler.PS_SET_CURR(3);//временный фикс. вообще 5
	ps_handler.PS_ON();

	return SUCCESS;
}
int MApplication::VKL_PIT_POMEXA_BKOI()
{
	//emit changeSPStatus(QString("БКОИ: <font color=\"green\">%1В</font>; <font color=\"green\">%2А</font>\nСЕРВИС: <font color=\"green\">%3В</font>; <font color=\"green\">%4А</font>").arg(27.02).arg(4.6).arg(9).arg(0.8));
	//return 0;


	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	(*ps_handler)->PS_SET_POMEH(27, 1.5, 100);

	return SUCCESS;


}
int MApplication::VYKL_PIT_POMEXA_BKOI()
{
	PSModule& ps_handler = getModuleReference<PSModule>();
	ps_handler.switchDevice("ИП Agilent N6705 БКОИ");
	(*ps_handler)->PS_OFF_POMEH();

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
	ps_handler.PS_SET_VOLT(6.3);//временный фикс. вообще 9
	ps_handler.PS_SET_CURR(1.5);
	ps_handler.PS_ON();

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
	if (!ps_handler.PS_IS_ON())
	{
		toProtocol("СЕРВИС выключен");
		return SUCCESS;
	}
	toProtocol(QString("Текущий ток СЕРВИСА %1").arg(ps_handler.PS_GET_CURR()));
	return SUCCESS;
}
