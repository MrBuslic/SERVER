#include "application.h"

int MApplication::KONTROL_Rvx_KPRM()
{
	return NOT_IMPLEMENTED;
}
int MApplication::KONTROL_Rvyx_KPRD()
{
	return NOT_IMPLEMENTED;
}
int MApplication::VKLYUCHIT_STANDART()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_STANDART()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_KPRM_VXOD(QString ANTENNA)
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_KPRM_PI15()
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_KPRM_VTF()
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_KPRM_PI8(int FM, int PSP)
{
	return NOT_IMPLEMENTED;
}
int MApplication::USTANOVIT_KPRM_IM()
{
	return NOT_IMPLEMENTED;
}
/*
 * \brief Оператор установки литеры КПРМ

 *
\param НОМЕР - номер литеры КПРМ 

 */
int MApplication::USTANOVIT_KPRM_LIT(int NOMER, int REZHIM)
{
	return NOT_IMPLEMENTED;
}

/**

/*
 * \brief Установить выходную мощность КПРД

 *
\param МОЩ - устанавливаемая мощность в дБВт.  

 */
int MApplication::USTANOVIT_MOSHHNOST_KPRD(int MOSHH)
{
	bool res = false;
	try
	{
		res = getModuleReference<KPRDModule>().set_kprd_power(MOSHH);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

/**
 * \brief Оператор подключения КПРД к антенне МБК02

 *
\param АНТ - мнемоника подключаемой антенны 

 */
int MApplication::PODKLYUCHIT_KPRD_VXOD(QString ANT)
{
	bool res = false;
	try
	{
		res = getModuleReference<KPRDModule>().toggle_ant(ANT);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return ((res) ? SUCCESS : OTHER_ERROR);	 // TODO: check
}

/**
 * \brief Установить литеру и расстройку КПРД

 *
\param НОМЕР_ЛИТЕРЫ - номер устанавливаемой частоты( от 1 до 20) 
\param РАССТРОЙКА - расстройка кпрд 

 */
int MApplication::USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA)
{
	/////////////////////////////////
	int ZERO_LIT = 0x138CE20; ///////
	int STEP_LIT = 0x27100;   ///////
	/////////////////////////////////
	int code_p = ZERO_LIT + (NOMER_LITERY-1) * STEP_LIT;
	if (RASSTROJKA == "больше")
		code_p += 6;
	if (RASSTROJKA == "меньше")
		code_p -= 6;

	int code_0 = code_p + 0xBB8;
	int code_1 = code_p + 0xFA0;
	

	try
	{
		if (getModuleReference<KPRDModule>().set_kprd_freq(code_0, code_1, code_p))
			return SUCCESS;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return OTHER_ERROR;
}

int MApplication::MKPA_KSH(int NOM)//+
{
	try
	{
		OMNIBUSModule& tmp_handler	= getModuleReference<OMNIBUSModule>();

		if((*tmp_handler)->getController(CHANNELS(NOM)) != NULL)
		{
			toProtocol(tr("Перевод не требуется"));
			return SUCCESS;
		}

		if (!ask_user("ЦБК выключен?"))
			return LOGIC_ERROR;

		(*tmp_handler)->ForceController(CHANNELS(NOM));

		QString stat = QString("МКО/МКО-%1").arg(NOM);
	
		toProtocol(stat + " КШ");
		changeStatusFunc(stat, "КШ");
		tmp_handler.status[stat] = "КШ";
	}
	catch(std::exception& err)
	{
		toProtocol(QString("Ошибка установки режима КШ. %1").arg(QString(typeid(err).name()) + ". " + err.what()));
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}
	catch(...)
	{
		toProtocol(QString("Неизвестная ошибка установки режима КШ. %1:%2").arg(__FILE__).arg(__LINE__));
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

int MApplication::MKPA_OU(int NOM)//+
{

	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	
		if((*tmp_handler)->hasTPOConnected(CHANNELS(NOM)))
		{
			toProtocol(tr("Перевод не требуется"));
			return SUCCESS;
		}

		if (!ask_user("ЦБК включен?"))
			return LOGIC_ERROR;

		(*tmp_handler)->ForceAbonent(CHANNELS(NOM));

		QString stat = QString("МКО/МКО-%1").arg(NOM);
		toProtocol(stat + " ОУ");
		changeStatusFunc(stat, "ОУ");
		tmp_handler.status[stat] = "ОУ";
	}
	catch(std::exception& err)
	{
		toProtocol(QString("Ошибка установки режима ОУ %1").arg(err.what()).toLocal8Bit());
		changeStatusFunc("МКО-"+QString::number(NOM), "ОШИБКА");
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::MKPA_AB(int ADR, int NOM)//+
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	
		(*tmp_handler)->addAbonent(CHANNELS(NOM), ADR);

		toProtocol(QString("МКПА - абонент на МКО%1 с адресом %2").arg(NOM).arg(ADR));
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

int MApplication::PODKLYUCHIT_NAGRUZKI_KU(QString TIP)
{
	return NOT_IMPLEMENTED;
}

int MApplication::OTKLYUCHIT_NAG_KU()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_POROG_AI(double L0P, double L1P, double L0M, double L1M)
{
	return NOT_IMPLEMENTED;
}

