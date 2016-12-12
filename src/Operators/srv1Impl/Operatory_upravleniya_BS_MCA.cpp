#include "application.h"
#include <qfile.h>
#include <qtextstream.h>

int MApplication::PERIOD_TOKA_UTECHKI(int VREMYA)
{
	if(isCVK_IBEP)
		return PERIOD_TOKA_UTECHKI_impl_CVK(VREMYA);
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::VKL_KONTROL_TOKA_UTECHKI()
{
	if(isCVK_IBEP)
		return VKL_KONTROL_TOKA_UTECHKI_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::OTKL_KONTROL_TOKA_UTECHKI()
{
	if(isCVK_IBEP)
		return OTKL_KONTROL_TOKA_UTECHKI_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::PODKL_K_CVK()
{
	if(isCVK_IBEP)
		return PODKL_K_CVK_impl_CVK();
	else
	{
		//toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return SUCCESS;
	}
}

int MApplication::OTKL_CVK()
{
	if(isCVK_IBEP)
		return OTKL_CVK_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::SNYAT_NPK_MOSHH()
{
	if(isCVK_IBEP)
		return SNYAT_NPK_MOSHH_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::USTANOVIT_NPK_IZOLYACII(int R, QString PR)
{
	if(isCVK_IBEP)
		return USTANOVIT_NPK_IZOLYACII_impl_CVK(R, PR);
	else
		return NOT_IMPLEMENTED;
}

int MApplication::SNYAT_NPK_IZOLYACII()
{
	if(isCVK_IBEP)
		return SNYAT_NPK_IZOLYACII_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}