#include "application.h"
#include "OmnibusPUPS733.h"

int MApplication::VKLYUCHIT_MBK02_impl(int KONF)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_MBK02", QList<QVariant>() << KONF);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_MBK02_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_MBK02", QList<QVariant>() << 0);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_14R732_impl(int KONF, int Tmu, int Tvchm)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_14P732", QList<QVariant>() << KONF << Tmu << Tvchm);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_FM_14R732_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_14P732", QList<QVariant>() << 0x3C3C);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_ASN_impl(int KONF)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_ASN", QList<QVariant>() << KONF);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_ASN_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_ASN", QList<QVariant>() << 0);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_MBK04_impl(int KONF)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_MBK04", QList<QVariant>() << KONF);
	return SUCCESS;
};

int MApplication::VYKLYUCHIT_MBK04_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_MBK04", QList<QVariant>() << 0);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_LKA05_impl(int KONF, int Tmu)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_LKA05", QList<QVariant>() << KONF << Tmu);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_FM_LKA05_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_LKA05", QList<QVariant>() << 0x3FFC);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_14R733_impl(int KONF1, int KONF2, int Tmu, int Tvchm)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_14P733", QList<QVariant>() << KONF1 << KONF2 << Tmu << Tvchm);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_14R733_impl(int VREMYA_OZH_MU)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_14P733", QList<QVariant>() << 0x003C << VREMYA_OZH_MU << 0 << 0);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_MBK07_impl(int KONF)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_MBK07", QList<QVariant>() << KONF);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_MBK07_impl()
{
	if(int _code = VYDAT_TPO_SP("Х2-07", QVariantList()) != SUCCESS)
		return _code;
	return VYDAT_TPO_SP("Х1-07", QVariantList());
}

int MApplication::VKLYUCHIT_BECH_impl(int KONF)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_BECH", QList<QVariant>() << KONF);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_BUP_AFS_impl(int KONF)
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive("VKL_AFS", QList<QVariant>() << KONF);
	return SUCCESS;
}

int MApplication::VYKLYUCHIT_BUP_AFS_impl()
{
	return VYDAT_TPO_SP("Х-09", QVariantList());
};

int MApplication::USTANOVIT_MBK02_LITERA_impl(int NOMER_LITERY)
{
	// FIXME: проверять номер литеры!
	USTANOVIT_OBMEN_MKO(1);
	VYDAT_TPO_SP_impl(QString("ВЛт")+\
		QString::number(NOMER_LITERY)+QString("-02"), QVariantList());
	std::string sd_string = kpi_commands[(QString("ВЛт")+\
		QString::number(NOMER_LITERY)+QString("-02")).toLocal8Bit().data()].get<4>()[0];
	int sd_int = QString(sd_string.c_str()).toInt(NULL, 16);
	VYDAT_TPO_SP_impl("ОК2Р732-02", QVariantList());
	if (sd_int != (*getModuleReference<OMNIBUSModule>())->val.at(0).toInt())
		LOG_AND_RETURN("Несравнение записанного и считанного кода литеры.", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK04_PI15_impl()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ИК15-04", QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ15 в МБК04", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 179 << 1);
	ok_list << QVariant(QVariantList() << 180 << 0);
	ok_list << QVariant(QVariantList() << 181 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		LOG_AND_RETURN("Установка режима ПИ15 в МБК04 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK04_PI8_impl()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ИК8-04", QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ8 в МБК04", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 179 << 0);
	ok_list << QVariant(QVariantList() << 180 << 1);
	ok_list << QVariant(QVariantList() << 181 << 0);

	if (SUCCESS != KONTROL_OK(ok_list))
		LOG_AND_RETURN("Установка режима ПИ8 в МБК04 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK04_VTF_impl()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВТФ-04", QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ВТФ в МБК04", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 179 << 0);
	ok_list << QVariant(QVariantList() << 180 << 0);
	ok_list << QVariant(QVariantList() << 181 << 1);

	if (SUCCESS != KONTROL_OK(ok_list))
		LOG_AND_RETURN("Установка режима ВТФ в МБК04 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

template<int modeCode>
int MApplication::USTANOVIT_14R733_MODE(int V1, int V2, int V3, 
	int V4, int PKV, int NSCHBI, int NK, int PI)
{
    if (SUCCESS != VYDAT_TPO_SP("СБР733-06", QVariantList()))
        LOG_AND_RETURN("Ошибка ВЫДАТЬ_ТПО_СП(\"СБР733-06\")", LOGIC_ERROR);

    if (SUCCESS != VYDAT_TPO_SP("ОК2Р733-06", QVariantList()))
        LOG_AND_RETURN("Ошибка ВЫДАТЬ_ТПО_СП(\"ОК2Р733-06\")", LOGIC_ERROR);

    QVariantList data = QueryMKOBuf();
    if (data.length() < 4)
        LOG_AND_RETURN("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

    if ((std::find_if(data.begin(), data.end(), 
               [](const QVariant& var) -> bool {return ((var.toInt() & 0xF0FF) != 0);}))
            != data.end())
    {
        LOG_AND_RETURN(QString("Ошибка сброса режима 14Р733 ( 0x%1 0x%2 0x%3 0x%4) ")\
            .arg(data[0].toInt(), 0, 16)\
            .arg(data[1].toInt(), 0, 16)\
            .arg(data[2].toInt(), 0, 16)\
            .arg(data[3].toInt(), 0, 16), LOGIC_ERROR);
    };

    int SD1 = modeCode + (NK << 4) + (NSCHBI << 8) + (PKV << 12);
    int SD2 = (V1 << 8) + V2;
    int SD3 = (V3 << 8) + V4;

	if (SUCCESS != VYDAT_DIR(QVariantList() << 0x32 << 2, QVariantList()))//установка режима 2 обработки прерывпния 6 со стороны ЦБК (обработка ПУПСов)
		LOG_AND_RETURN("Ошибка смены режима обработки прерывания 6", LOGIC_ERROR);

	int tmp_pups = -1;
	for (int i = 0; i<3; i++)
	{
		QVariantList dts;
		dts << QVariant(QVariantList() << 0 << SD1);
		dts << QVariant(QVariantList() << 1 << SD2);
		dts << QVariant(QVariantList() << 2 << SD3);
		dts << QVariant(QVariantList() << 3 << SD1);
		dts << QVariant(QVariantList() << 4 << SD2);
		dts << QVariant(QVariantList() << 5 << (SD3 + PI));

		if (SUCCESS != VYDAT_TPO_SP("ВКлN-06", dts))
			LOG_AND_RETURN("Ошибка выдачи сообщения в ВЧМ 14Р733", LOGIC_ERROR);

		OmnibusPUPS733 pupsListener(&getModuleReference<OMNIBUSModule>());
		pupsListener.clearMsgs();
		try
		{
			pupsListener.waitPUPS(3000);
		}
		catch(const std::exception&)
		{
		}

		pupsListener.restore();
		tmp_pups = pupsListener.getPUPS();
		if (PI)
			if (tmp_pups == 4)
				LOG_AND_RETURN("Ответ 14Р733 при введенном искажении НОРМА", SUCCESS)
			else
				LOG_AND_RETURN("Ответ 14Р733 при введенном искажении НЕ НОРМА", LOGIC_ERROR)
		else
			if (tmp_pups == 2)
					break;
		Sleep(200);
	}
	if(tmp_pups < 0)
		LOG_AND_RETURN("Трехкратная ошибка приема сообщения в ВЧМ 14Р733 (ПУПС 1 не получен)", LOGIC_ERROR);
    Sleep(500);
	switch (modeCode)
	{
		case 1:
		  if (SUCCESS != VYDAT_TPO_SP("ПИ15-06", QVariantList()))
			LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ15 в УПИ 14Р733", LOGIC_ERROR);
		  break;
		case 2: 
		  if (SUCCESS != VYDAT_TPO_SP("ПИ8-06", QVariantList()))
			LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ8 в УПИ 14Р733", LOGIC_ERROR);
		  break;
		case 4: 
		  if (SUCCESS != VYDAT_TPO_SP("ВТФ8-06", QVariantList()))
			LOG_AND_RETURN("Ошибка выдачи команды на установку ВТФ в УПИ 14Р733", LOGIC_ERROR);
		  break;
	}
    Sleep(5000);

    if (SUCCESS != VYDAT_TPO_SP("ОК2Р733-06", QVariantList()))
        LOG_AND_RETURN("Ошибка чтения ОК2 14Р733", LOGIC_ERROR);

    data = QueryMKOBuf();
    if (data.length() < 4)
        LOG_AND_RETURN("Ошибка получения данных по МКО: короткое чтение", LOGIC_ERROR);

    bool allEquial = true;
    std::for_each(data.begin(), data.end(), 
        [&allEquial](const QVariant& val)
        {
            allEquial &= ((val.toInt() & 0x0007) == modeCode);
        }
        );

    if (!allEquial)
    {
        LOG_AND_RETURN(QString("Ошибка установки режима в УПИ 14Р733 ( 0x%1 0x%2 0x%3 0x%4) ")\
            .arg(data[0].toInt(), 0, 16)\
            .arg(data[1].toInt(), 0, 16)\
            .arg(data[2].toInt(), 0, 16)\
            .arg(data[3].toInt(), 0, 16), LOGIC_ERROR);
    };
    return SUCCESS;
}

int MApplication::USTANOVIT_14R733_PI15_impl(int V1, int V2, int V3, int V4, 
	int PKV, int NSCHBI, int NK, int PI)
{
    return USTANOVIT_14R733_MODE<1>(V1, V2, V3, V4, PKV, NSCHBI, NK, PI); 
};

int MApplication::USTANOVIT_14R733_PI8_impl(int V1, int V2, int V3, int V4, 
	int PKV, int NSCHBI, int NK, int PI)
{
    return USTANOVIT_14R733_MODE<2>(V1, V2, V3, V4, PKV, NSCHBI, NK, PI); 
};

int MApplication::USTANOVIT_14R733_VTF_impl(int V1, int V2, int V3, int V4, 
	int PKV, int NSCHBI, int NK, int PI)
{
    return USTANOVIT_14R733_MODE<4>(V1, V2, V3, V4, PKV, NSCHBI, NK, PI); 
};


int MApplication::USTANOVIT_MBK07_LIT_impl(int NOMER)
{
	if ((NOMER < 1) || (NOMER > 8))
		LOG_AND_RETURN("Неверный номер литеры", ARGUMENT_ERROR);

	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP(QString("ВЛт%1-07").arg(NOMER), QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ15 в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	for (int i = 1; i < 9; ++i)
		ok_list << QVariant(QVariantList() << (728 + i) << ((i == NOMER) ? 1 : 0));

	if (SUCCESS != KONTROL_OK(ok_list))
		LOG_AND_RETURN("ОК литеры в МБК07 НЕ НОРМА", LOGIC_ERROR);

	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_PI15_impl()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВПИ15-07", QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ15 в МБК07", LOGIC_ERROR);

	/*
	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 1);
	ok_list << QVariant(QVariantList() << 738 << 0);
	ok_list << QVariant(QVariantList() << 739 << 0);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 0);
	ok_list << QVariant(QVariantList() << 742 << 0);
	*/

	int test_code = 1;

	if (SUCCESS != CHTENIE_AB_TPO(7, 1, 2))
		LOG_AND_RETURN("Ошибка чтения ОК МБК07", LOGIC_ERROR);

	return ( (QueryMKOBuf()[0].toInt() & 0x3F) == test_code) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_MBK07_PI8_impl(int FM, int PSP)
{
	if ((FM < 1) || (FM > 2) ||
		(PSP < 0) || (PSP > 4))
		LOG_AND_RETURN("Неверные аргументы", ARGUMENT_ERROR);

	QString dirName = (FM == 1) ? "ВПИ8F1,5-07" : "ВПИ8F15-07";
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP(dirName, QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ПИ8 в МБК07", LOGIC_ERROR);

	/*
	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 0);
	ok_list << QVariant(QVariantList() << 738 << 1);
	ok_list << QVariant(QVariantList() << 739 << 0);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 0);
	ok_list << QVariant(QVariantList() << 742 << 0);
	*/

	int test_code = 2;

	if (SUCCESS != CHTENIE_AB_TPO(7, 1, 2))
		LOG_AND_RETURN("Ошибка чтения ОК МБК07", LOGIC_ERROR);

	if ( (QueryMKOBuf()[0].toInt() & 0x3F) != test_code)
		LOG_AND_RETURN("ОК режима ПИ8 в МБК07 НЕ НОРМА", LOGIC_ERROR);

	if ( (QueryMKOBuf()[0].toInt() & 0x40) != ((FM-1) << 6))
		LOG_AND_RETURN("Установка ФМ в МБК07 НЕ НОРМА", LOGIC_ERROR);

	dirName = QString("ВПИ8ФМ%1-07").arg(PSP);
	if (SUCCESS != VYDAT_TPO_SP(dirName, QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ПСП в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 721 << (PSP-1));
	if (SUCCESS != KONTROL_OK(ok_list))
		LOG_AND_RETURN("Установка ПСП в МБК07 НЕ НОРМА", LOGIC_ERROR);

	toProtocol(QString("Установлен в МБК07 режим ПИ8 с ФМ %1 и ПСП %2.").arg(FM).arg(PSP));
	return SUCCESS;
}

int MApplication::USTANOVIT_MBK07_VTF_impl()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВВТФ8-07", QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ВТФ в МБК07", LOGIC_ERROR);
	/*
	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 0);
	ok_list << QVariant(QVariantList() << 738 << 0);
	ok_list << QVariant(QVariantList() << 739 << 1);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 0);
	ok_list << QVariant(QVariantList() << 742 << 0);
	*/
	int test_code = 4;

	if (SUCCESS != CHTENIE_AB_TPO(7, 1, 2))
		LOG_AND_RETURN("Ошибка чтения ОК МБК07", LOGIC_ERROR);

	return ( (QueryMKOBuf()[0].toInt() & 0x3F) == test_code) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_MBK07_IM_impl()
{
	USTANOVIT_OBMEN_MKO(1);
	if (SUCCESS != VYDAT_TPO_SP("ВПИ15ИМ-07", QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку ИМ в МБК07", LOGIC_ERROR);

	/*
	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 737 << 1);
	ok_list << QVariant(QVariantList() << 738 << 0);
	ok_list << QVariant(QVariantList() << 739 << 0);
	ok_list << QVariant(QVariantList() << 740 << 0);
	ok_list << QVariant(QVariantList() << 741 << 1);
	ok_list << QVariant(QVariantList() << 742 << 0);
	*/

	int test_code = 1+16;

	if (SUCCESS != CHTENIE_AB_TPO(7, 1, 2))
		LOG_AND_RETURN("Ошибка чтения ОК МБК07", LOGIC_ERROR);

	return ( (QueryMKOBuf()[0].toInt() & 0x3F) == test_code) ? SUCCESS : LOGIC_ERROR;
}

int MApplication::USTANOVIT_MBK07_VYXOD_impl(QString ANTENNA)
{
	int C1 = 1, C2 = 1, C3 = 1;
	QString dirName;
	if (!ANTENNA.compare("ОНА"))
	{
		dirName = "В(ОНА)-07";
		C3 = 0;
	}
	else if (!ANTENNA.compare("МНА_плюс_У"))
	{
		dirName = "В(МНА+У)-07";
		C2 = 0;
	}
	else if (!ANTENNA.compare("МНА_минус_У"))
	{
		dirName = "В(МНА-У)-07";
		C1 = 0;
	}
	else
		LOG_AND_RETURN("Неверное название антенны", ARGUMENT_ERROR);

	if (SUCCESS != USTANOVIT_OBMEN_MKO(1))
        LOG_AND_RETURN("Ошибка переключения режима МКО", LOGIC_ERROR);

	if (SUCCESS != VYDAT_TPO_SP(dirName, QVariantList()))
		LOG_AND_RETURN("Ошибка выдачи команды на установку выхода в МБК07", LOGIC_ERROR);

	QVariantList ok_list;
	ok_list << QVariant(QVariantList() << 723 << C1);
	ok_list << QVariant(QVariantList() << 724 << C2);
	ok_list << QVariant(QVariantList() << 725 << C3);

	if (SUCCESS != KONTROL_OK(ok_list))
		LOG_AND_RETURN("ОК литеры в МБК07 НЕ НОРМА", LOGIC_ERROR);

	toProtocol(QString("Установлен выход %1 в МБК07").arg(ANTENNA));
	return SUCCESS;
}
