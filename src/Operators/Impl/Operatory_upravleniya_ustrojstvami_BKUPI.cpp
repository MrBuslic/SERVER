#include "application.h"

int MApplication::VKLYUCHIT_MBK02(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_MBK02", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_MBK02()
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP("Х-02", QVariantList());
}

int MApplication::VKLYUCHIT_14R732(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_14P732", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_FM_14R732()
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP("ХВЧМ-02", QVariantList()<< (QVariantList()<< 0 << 0x800F));
}

int MApplication::VKLYUCHIT_ASN(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_ASN", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_ASN()
{
	int res = 0;
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP("Х-03", QVariantList());
}

int MApplication::VKLYUCHIT_MBK04(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_MBK04", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
};

int MApplication::VYKLYUCHIT_MBK04()
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP("Х-04", QVariantList());	
}

int MApplication::VKLYUCHIT_LKA05(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_LKA05", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_FM_LKA05()
{
	int res = 0;
	USTANOVIT_OBMEN_MKO(1);
	res |= VYDAT_TPO_SP("ХМВКУ0-04", QVariantList());
	res |= VYDAT_TPO_SP("ХМВКУ1-04", QVariantList());
	res |= VYDAT_TPO_SP("ХМВКУ2-04", QVariantList());
	res |= VYDAT_TPO_SP("ХМВМК0-04", QVariantList());
	res |= VYDAT_TPO_SP("ХМВМК1-04", QVariantList());
	res |= VYDAT_TPO_SP("ХМВМК2-04", QVariantList());
	return res;
}

int MApplication::VKLYUCHIT_14R733(int KONF1, int KONF2)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_14P733", KONF1);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_14R733()
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP("Х-06", QVariantList());	
}

int MApplication::VKLYUCHIT_MBK07(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_MBK07", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_MBK07()
{
	USTANOVIT_OBMEN_MKO(1);
	int res;
	res |= VYDAT_TPO_SP("Х1-07", QVariantList());	
	res |= VYDAT_TPO_SP("Х2-07", QVariantList());	
	return res;
}

int MApplication::VKLYUCHIT_BECH(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_BECH", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VKLYUCHIT_BUP_AFS(int KONF)
{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		tmp_handler.send_directive("VKL_AFS", KONF);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_BUP_AFS()
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP("Х-09", QVariantList());
};

int MApplication::USTANOVIT_MBK02_LITERA(int NOMER_LITERY)
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP(QString("ВЛт")+QString::number(NOMER_LITERY)+QString("-02"), QVariantList());
}

int MApplication::USTANOVIT_MBK04_PI15()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ИК15-04", QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ПИ15 в МБК04", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 227 << 1);
	ok_list << QVariant(QVariantList() << 228 << 0);
	ok_list << QVariant(QVariantList() << 229 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка режима ПИ15 в МБК04 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK04_PI8()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ИК8-04", QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ПИ8 в МБК04", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 227 << 0);
	ok_list << QVariant(QVariantList() << 228 << 1);
	ok_list << QVariant(QVariantList() << 229 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка режима ПИ8 в МБК04 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK04_VTF()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВТФ-04", QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ВТФ в МБК04", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 227 << 0);
	ok_list << QVariant(QVariantList() << 228 << 1);
	ok_list << QVariant(QVariantList() << 229 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка режима ВТФ в МБК04 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_14R733_PI15(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI){return NOT_IMPLEMENTED;}
int MApplication::USTANOVIT_14R733_PI8(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI) {return NOT_IMPLEMENTED;}
int MApplication::USTANOVIT_14R733_VTF(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI) {return NOT_IMPLEMENTED;}

int MApplication::USTANOVIT_MBK07_LIT(int NOMER)
{
	if ((NOMER < 1) || (NOMER > 8))
		return LogAndReturn("Неверный номер литеры", ARGUMENT_ERROR);

	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP(QString("ВЛт%1-07").arg(NOMER), QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ПИ15 в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	for (int i = 1; i < 9; ++i)
		ok_list << QVariant(QVariantList() << (760 + i) << ((i == NOMER) ? 1 : 0));

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("ОК литеры в МБК07 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_PI15()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВПИ15-07", QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ПИ15 в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 1);
	ok_list << QVariant(QVariantList() << 738 << 0);
	ok_list << QVariant(QVariantList() << 739 << 0);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 0);
	ok_list << QVariant(QVariantList() << 742 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка режима ПИ15 в МБК07 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_PI8(int FM, int PSP)
{
	if ((FM < 1) || (FM > 2) ||
		(PSP < 0) || (PSP > 4))
		return LogAndReturn("Неверные аргументы", ARGUMENT_ERROR);

	QString dirName = (FM == 1) ? "ВПИ8F1,5-07" : "ВПИ8F15-07";
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP(dirName, QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ПИ8 в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 0);
	ok_list << QVariant(QVariantList() << 738 << 1);
	ok_list << QVariant(QVariantList() << 739 << 0);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 0);
	ok_list << QVariant(QVariantList() << 742 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("ОК режима ПИ8 в МБК07 НЕ НОРМА", LOGIC_ERROR);

	ok_list.clear();
	ok_list << QVariant(QVariantList() << 743 << (FM-1));
	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка ФМ в МБК07 НЕ НОРМА", LOGIC_ERROR);

	dirName = QString("ВПИ8ФМ%1-07").arg(PSP);
	if (SUCCESS != VYDAT_TPO_SP(dirName, QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ПСП в МБК07", LOGIC_ERROR);

	ok_list.clear();
	ok_list << QVariant(QVariantList() << 753 << ((PSP-1) % 2));
	ok_list << QVariant(QVariantList() << 754 << ((PSP-1) / 2));
	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка ПСП в МБК07 НЕ НОРМА", LOGIC_ERROR);

	toProtocol(QString("Установлен в МБК07 режим ПИ8 с ФМ %1 и ПСП %2.").arg(FM).arg(PSP));
	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_VTF()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВВТФ8-07", QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ВТФ в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 0);
	ok_list << QVariant(QVariantList() << 738 << 0);
	ok_list << QVariant(QVariantList() << 739 << 1);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 0);
	ok_list << QVariant(QVariantList() << 742 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка режима ВТФ в МБК07 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_IM()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВПИ15ИМ-07", QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку ИМ в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 1);
	ok_list << QVariant(QVariantList() << 738 << 0);
	ok_list << QVariant(QVariantList() << 739 << 0);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 1);
	ok_list << QVariant(QVariantList() << 742 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("Установка режима ИМ в МБК07 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_VYXOD(QString ANTENNA)
{
	int C1 = 0, C2 = 0, C3 = 0;
	QString dirName;
	if (!ANTENNA.compare("ОНА"))
	{
		dirName = "В(ОНА)-07";
		C3 = 1;
	}
	else if (!ANTENNA.compare("МНА_плюс_У"))
	{
		dirName = "В(МНА+У)-07";
		C2 = 1;
	}
	else if (!ANTENNA.compare("МНА_минус_У"))
	{
		dirName = "В(МНА-У)-07";
		C1 = 1;
	}
	else
		return LogAndReturn("Неверное название антенны", ARGUMENT_ERROR);

	if (int ret = USTANOVIT_OBMEN_MKO(1))
        return LogAndReturn("Ошибка переключения режима МКО", LOGIC_ERROR);

	if (SUCCESS != VYDAT_TPO_SP(dirName, QVariantList()))
		return LogAndReturn("Ошибка выдачи команды на установку выхода в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 755 << C1);
	ok_list << QVariant(QVariantList() << 756 << C2);
	ok_list << QVariant(QVariantList() << 757 << C3);

	if (SUCCESS != KONTROL_OK(ok_list))
		return LogAndReturn("ОК литеры в МБК07 НЕ НОРМА", LOGIC_ERROR);

	toProtocol(QString("Установлен выход %s в МБК07").arg(ANTENNA));
	return SUCCESS;
}
