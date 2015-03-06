#include "application.h"
#include <qfile.h>
#include <qtextstream.h>

int MApplication::SOSTOYANIE_IBEP_impl(QVariant& IMYA)
{
	if(isCVK_IBEP)
		return SOSTOYANIE_IBEP_impl_CVK(IMYA);
	else
	{
		BYTE states = ibep_cl.getBSStates();
		toProtocol(QString("Состояние ИБЭП: \n\tпризнак установки сетевого соединения с ИБЭП %1, \
									\n\tпризнак подключение коммутируемой БС %2,\
									\n\tпризнак подключение некоммутируемой БС %3,\
									\n\tпризнак подключение контроля тока утечки %4")
									.arg(ibep_cl.isConnected()).arg((states & 0x01)).arg((states & 0x02)).arg(ibep_cl.getCtrlIUtech()));
		QVariantMap vmap;
		vmap.insert("ConnIBEP", ibep_cl.isConnected());
		vmap.insert("CommBC", (states & 0x01));
		vmap.insert("NoCommBC", (states & 0x02));
		vmap.insert("CntrIUt", ibep_cl.getCtrlIUtech());

		IMYA  = vmap;
		
		return SUCCESS;
	}
}

int MApplication::INFORMACIYA_IBEP_impl(QVariant& IMYA)
{
	if(isCVK_IBEP)
		return INFORMACIYA_IBEP_impl_CVK(IMYA);
	else
	{
		QVariantMap vmap;

		float U = 0.0, I = 0.0, P = 0.0;
		ibep_cl.getCurrentData(U, I, P);

		toProtocol(QString("Информация ИБЭП: \n\tсила тока %1, \
							\n\tнапряжение питания %2,\
							\n\tмощность %3,\
							\n\tсопротивление изоляции по минусовой шине %4,\
							\n\tсопротивление изоляции по плюсовой шине %5")
							.arg(I).arg(U).arg(P).arg(0).arg(0));

		vmap.insert("U", U);
		vmap.insert("I", I);
		vmap.insert("P", P);
		vmap.insert("Rmin", 0);
		vmap.insert("Rplus", 0);
		
		IMYA  = vmap;

		return SUCCESS;
	}
}

int MApplication::PODKL_K_IBEP_impl()
{
	if(isCVK_IBEP)
		return PODKL_K_IBEP_impl_CVK();
	else
	{
		int res = LOGIC_ERROR;
		if(ibep_cl.connectToIbep())
		{
			ibep_thread.stopSend();
			ibep_timer.start(300);
			res = SUCCESS;
		}
		return res;
	}
}

int MApplication::OTKL_IBEP_impl()
{
	int res = SUCCESS;
	if(isCVK_IBEP)
		res = OTKL_IBEP_impl_CVK();
	else 
	{
		if(ibep_cl.disconnectFromIbep())
		{
			ibep_timer.stop();
			ibep_thread.stopSend();
			ibep_thread.wait(3000);
		}
		else
			res = LOGIC_ERROR;
	}
	emit changeIbepStatus("<font color=\"red\">Нет соединения c ИБЭП</font>");
	return res;
}

int MApplication::USTANOVKA_NAPR_IBEP_impl(double NAPR)
{
	if(isCVK_IBEP)
		return USTANOVKA_NAPR_IBEP_impl_CVK(NAPR);
	else 
	{
		int res = LOGIC_ERROR;
		if(ibep_cl.setU(NAPR))
			res = SUCCESS;

		return res;
	}
}

int MApplication::PODKL_KOMMUT_BS_impl()
{
	if(isCVK_IBEP)
		return PODKL_KOMMUT_BS_impl_CVK();
	else
	{
		int res = LOGIC_ERROR;
		if(ibep_cl.setCommBS(true))
			res = SUCCESS;

		return res;
	}
}

int MApplication::OTKL_KOMMUT_BS_impl()
{
	if(isCVK_IBEP)
		return OTKL_KOMMUT_BS_impl_CVK();
	else
	{
		int res = LOGIC_ERROR;
		if(ibep_cl.setCommBS(false))
			res = SUCCESS;

		return res;
	}
}

int MApplication::PODKL_NEKOMMUT_BS_impl()
{
	if(isCVK_IBEP)
		return PODKL_NEKOMMUT_BS_impl_CVK();
	else 
	{
		int res = LOGIC_ERROR;
		if(ibep_cl.setNoCommBS(true))
			res = SUCCESS;

		return res;
	}
}

int MApplication::OTKL_NEKOMMUT_BS_impl()
{
	if(isCVK_IBEP)
		return OTKL_NEKOMMUT_BS_impl_CVK();
	else 
	{
		int res = LOGIC_ERROR;
		if(ibep_cl.setNoCommBS(false))
			res = SUCCESS;

		return res;
	}
}

int MApplication::PERIOD_TOKA_UTECHKI_impl(int VREMYA)
{
	if(isCVK_IBEP)
		return PERIOD_TOKA_UTECHKI_impl_CVK(VREMYA);
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::VKL_KONTROL_TOKA_UTECHKI_impl()
{
	if(isCVK_IBEP)
		return VKL_KONTROL_TOKA_UTECHKI_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::OTKL_KONTROL_TOKA_UTECHKI_impl()
{
	if(isCVK_IBEP)
		return OTKL_KONTROL_TOKA_UTECHKI_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::PODKL_K_CVK_impl()
{
	if(isCVK_IBEP)
		return PODKL_K_CVK_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::OTKL_CVK_impl()
{
	if(isCVK_IBEP)
		return OTKL_CVK_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::USTANOVIT_NPK_MOSHH_impl(int N, QString PR)
{
	if(isCVK_IBEP)
		return USTANOVIT_NPK_MOSHH_impl_CVK(N, PR);
	else
	{
		ibep_cl.SetMaxPower(N);
		ibep_cl.SetNPKMoschArmed(true);
		return SUCCESS;
	}
}

int MApplication::SNYAT_NPK_MOSHH_impl()
{
	if(isCVK_IBEP)
		return SNYAT_NPK_MOSHH_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}

int MApplication::USTANOVIT_NPK_IZOLYACII_impl(int R, QString PR)
{
	if(isCVK_IBEP)
		return USTANOVIT_NPK_IZOLYACII_impl_CVK(R, PR);
	else
		return NOT_IMPLEMENTED;
}

int MApplication::SNYAT_NPK_IZOLYACII_impl()
{
	if(isCVK_IBEP)
		return SNYAT_NPK_IZOLYACII_impl_CVK();
	else
	{
		toProtocol("Только в при управлении с ЦВК.\nДля смены устройства управления выполните оператор ВЫБОР_УСТ_УПР_МПШ_МПР");
		return NOT_IMPLEMENTED;
	}
}