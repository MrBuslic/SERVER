#include "application.h"
#include "CBK_RomInterfaces.h"

int MApplication::KONTROL_CBK_impl()
{
	auto& CBK = getModuleReference<CBKModule>();
	CBK.switchDevice("ТПО ВК");
	QString err_msg;
	if (!(*CBK)->selfTest(err_msg)) //FIXME: impl int to bool
		return OTHER_ERROR;

	return SUCCESS;
}

int MApplication::VVOD_CBK_MKO_impl(QString IMYA, QString IMYA_VM)
{
	auto pOmni = &getModuleReference<OMNIBUSModule>();
	OMNI_Abonent* abonent = pOmni->getDefaultAbonent((**pOmni)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	SettingsManager config("Cometa", "СПО МКПА для БКУПИ");

	static const QVariantList AllVMs = QVariantList() << "ВМ1" << "ВМ2" << "ВМ3" << "ВМ4";
	// TODO: проверить имя вм

	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК", LOGIC_ERROR)

	toProtocol("ЦБК выключен, включение ВМ для записи загрузчика");

	if (VKLYUCHIT_S_CBK_impl(QVariantList() << IMYA_VM) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ВМ для записи загрузчика", LOGIC_ERROR)
	
	toProtocol("Включена ВМ для записи загрузчика, начало записи");

	if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, 
		&CBKModuleDevice::WriteTPP,
		"СПО", 
		config.GetString("mkoflash_image",
		"mko_flashstrap.rom"), 
		QVariantList() << IMYA_VM) != SUCCESS)
			LOG_AND_RETURN("Не удалось записать загрузчик", LOGIC_ERROR)

	toProtocol("Загрузчик записан, выключение ВМ");

	if (OTKLYUCHIT_S_CBK_impl(QVariantList() << IMYA_VM) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после записи загрузчика", LOGIC_ERROR)
	
	toProtocol("ВМ выключен, включение");

	if (VKLYUCHIT_S_CBK_impl(QVariantList() << IMYA_VM) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ЦБК после записи загрузчика", LOGIC_ERROR)
	
	toProtocol("ВМ включен, ожидание ответа загрузчика");

	if (ZHDAT_SOOBSHHENIE_CBK_impl(0x3, "", 0x4, 110000) != SUCCESS)
		LOG_AND_RETURN("Не удалось дождаться ответа загрузчика после включения ЦБК", LOGIC_ERROR)
	
	toProtocol("Получен ответ от загрузчика по МКО, начало записи");

	if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_MKO_Restricted, &CBKModuleDevice::WriteTPPNoHold, "СПО", IMYA, QVariantList() << IMYA_VM) != SUCCESS)
		LOG_AND_RETURN("Не удалось осуществить запись СПО по МКО", LOGIC_ERROR)
	
	toProtocol("СПО по МКО записано, отключение ЦБК");

	//if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_MKO, &CBKModuleDevice::CompareTPPFull, "СПО", IMYA, QVariantList() << IMYA_VM) != SUCCESS)
	//	LOG_AND_RETURN("Несравнение образа ROM и записанных в ЦБК данных", LOGIC_ERROR)
	//else
	//	toProtocol("Записанное СПО совпадает с образом");

	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК перед записью 7 сектора", LOGIC_ERROR)
	
	toProtocol("Отключение ЦБК успешно, включение всех ВМ для записи 7 сектора");

	if (VKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ЦБК для записи 7 сектора", LOGIC_ERROR)
	
	toProtocol("Включение ЦБК успешно, начало дозаписи по ПКО");

	if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO_Restricted, &CBKModuleDevice::WriteTPP, "СПО", IMYA, AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось осуществить запись 7 сектора СПО по ПКО", LOGIC_ERROR)
	
	toProtocol("СПО по МКО записано, отключение ЦБК");

	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после ввода СПО", LOGIC_ERROR)
	
	toProtocol("Отключение ЦБК успешно, включение");

	if (VKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ЦБК после ввода СПО", LOGIC_ERROR)
	
	toProtocol("Включение ЦБК успешно");

	return SUCCESS;
}

int MApplication::VVOD_CBK_MKO_VM_impl(QString IMYA, QVariantList VM1)
{
	auto pOmni = &getModuleReference<OMNIBUSModule>();
	OMNI_Abonent* abonent = pOmni->getDefaultAbonent((**pOmni)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	SettingsManager config("Cometa", "СПО МКПА для БКУПИ");

	static const QVariantList AllVMs = QVariantList() << "ВМ1" << "ВМ2" << "ВМ3" << "ВМ4";
	// TODO: проверить имя вм

	for (auto it=VM1.begin(); it != VM1.end(); ++it)
	{
		int vmIdx = it->toString().right(1).toInt() - 1; // should be in range [0..3]
		int hold_mask = 0xF & (0xF ^ (1 << vmIdx));

		toProtocol(QString("Начало работы с %0, маска блокируемых ВМ: 0x%1").arg(it->toString()).arg(hold_mask, 0, 16));

		if (ZAZHAT_CBK_impl(0xF) != SUCCESS)
			LOG_AND_RETURN("Не удалось заблокировать все ВМ", LOGIC_ERROR)

		toProtocol("Заблокированы все ВМ, включение текущего ВМ...");

		if (VKLYUCHIT_S_CBK_impl(QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось включить ВМ для записи загрузчика", LOGIC_ERROR)

		toProtocol("ВМ включён, начало записи загрузчика...");

		if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, 
			&CBKModuleDevice::WriteTPPNoHold,
			"СПО", 
			config.GetString("mkoflash_image",
			"mko_flashstrap.rom"), 
			QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось записать загрузчик", LOGIC_ERROR)

		toProtocol("Загрузчик записан, перезапуск ВМ...");

		if (OTKLYUCHIT_S_CBK_impl(QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось отключить ВМ после записи загрузчика", LOGIC_ERROR)

		toProtocol("ВМ выключен, включение...");

		if (VKLYUCHIT_S_CBK_impl(QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось включить ВМ после записи загрузчика", LOGIC_ERROR)

		toProtocol("ВМ включён, разблокирование...");

		if (ZAZHAT_CBK_impl(hold_mask) != SUCCESS)
			LOG_AND_RETURN("Не удалось разблокировать текущий ВМ", LOGIC_ERROR)

		toProtocol("ВМ разблокирован, ожидание ответа загрузчика...");

		if (ZHDAT_SOOBSHHENIE_CBK_impl(
			0x3, 
			"", 
			0x4, 
			config.GetInt("mkoflash_timeout_responce", 130000)
		) != SUCCESS)
			LOG_AND_RETURN("Не удалось дождаться ответа загрузчика после включения ЦБК", LOGIC_ERROR)

		toProtocol("Получен ответ от загрузчика по МКО, начало записи...");

		if (OPERATE_SPO_CBK(
			CBKModuleDevice::romInterface_MKO_Restricted, 
			&CBKModuleDevice::WriteTPPNoHold, 
			"СПО",
			IMYA, 
			QVariantList() << *it
		) != SUCCESS)
			LOG_AND_RETURN("Не удалось осуществить запись СПО по МКО", LOGIC_ERROR)

		toProtocol("СПО по МКО записано, дозапись 7 сектора по ПКО...");

		if (OPERATE_SPO_CBK(
			CBKModuleDevice::romInterface_PKO_Restricted, 
			&CBKModuleDevice::WriteTPPNoHold, 
			"СПО", 
			IMYA, 
			QVariantList() << *it
		) != SUCCESS)
			LOG_AND_RETURN("Не удалось осуществить запись 7 сектора СПО по ПКО", LOGIC_ERROR)

		toProtocol("СПО по МКО записано");
	}

	if (ZAZHAT_CBK_impl(0) != SUCCESS)
		LOG_AND_RETURN("Не удалось разблокировать все ВМ", LOGIC_ERROR)

	toProtocol("ВМ разблокированы, отключение питания ЦБК...");

	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после ввода СПО", LOGIC_ERROR)

	toProtocol("Отключение ЦБК успешно, включение ЦБК");

	if (VKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ЦБК после ввода СПО", LOGIC_ERROR)

	toProtocol("Включение ЦБК успешно");

	return SUCCESS;
}

int MApplication::OPERATE_SPO_CBK(CBKModuleDevice::RomInterfaceType channel, tpMethod operation, QString TIP, QString IMYA, QVariantList VM1)
{
	auto& CBK = getModuleReference<CBKModule>();
	CBK.switchDevice("ТПО ВК");
	auto CBKdev = (*CBK);
	int imgtype = CBKdev->CheckImageType(GetAbsPath(IMYA));
	if (imgtype & romInvalid)
	{
		toProtocol("Неверный образ ROM");
		return ARGUMENT_ERROR;
	}

	if ((!TIP.compare("ОПО") && !(imgtype & romBOS)) ||
		(!TIP.compare("СПО") && !(imgtype & romSPO)))
	{
		toProtocol("Образ ROM не соответствует указанному типу ("+TIP+")!");
		return ARGUMENT_ERROR;
	}

	bool okFlag = true;
	for (QVariantList::iterator it=VM1.begin(); (it!=VM1.end()) && okFlag; ++it)
	{
		int vmnumber = (*it).toString().right(1).toInt(); // should be in range [1..4]
		switch (channel)
		{
		case CBKModuleDevice::romInterface_PKO:
			okFlag &= (CBKdev->*operation)
				((CBKdev->GetPkoRomInterface(vmnumber-1, false)).get(), IMYA);
			break;
		case CBKModuleDevice::romInterface_MKO:
			okFlag &= (CBKdev->*operation)
				(&MkoRomInterface(&(getModuleReference<OMNIBUSModule>())), IMYA);
			break;
		case CBKModuleDevice::romInterface_PKO_Restricted:
			okFlag &= (CBKdev->*operation)
				((CBKdev->GetPkoRomInterface(vmnumber-1, true)).get(), IMYA);
			break;
		case CBKModuleDevice::romInterface_MKO_Restricted:
			okFlag &= (CBKdev->*operation)
				(&RestrictedMkoRomInterface(&(getModuleReference<OMNIBUSModule>())), IMYA);
			break;
		default:
			throw std::invalid_argument("Invalid channel type in OPERATE_SPO_CBK()!");
		}
	}

	if (!okFlag)
		return LOGIC_ERROR;
	return SUCCESS;
};

int MApplication::SRAVNIT_CBK_impl(QString TIP, QString IMYA, QVariantList VM1)
{
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, &CBKModuleDevice::CompareTPP, TIP, IMYA, VM1);
};

int MApplication::VVOD_CBK_impl(QString TIP, QString IMYA, QVariantList VM1)
{
#ifdef OLD_CRATE
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, &CBKModuleDevice::WriteTPPNoHold, TIP, IMYA, VM1);
#else
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, &CBKModuleDevice::WriteTPP, TIP, IMYA, VM1);
#endif
}

int MApplication::STERET_CBK_impl(QString VM, int NOMER)
{
	getModuleReference<CBKModule>().switchDevice("ТПО ВК");
	if (!VM.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	int vmnumber = VM.right(1).toInt(); // should be in range [1..4]
	auto cbk = (*getModuleReference<CBKModule>());
	cbk->EraseSector(cbk->GetPkoRomInterface(vmnumber-1, false).get(), NOMER);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_VM_CBK_impl(QString IMYA)
{
	if (!IMYA.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive(QString("VKL_") + IMYA, QVariantList() << 0);

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_VM_CBK_impl(QString IMYA)
{
	if (!IMYA.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive(QString("VYKL_") + IMYA, QVariantList() << 0);

	return SUCCESS;
}
int MApplication::ZAMENA_VM_MKO_impl(QString IMYA)
{
	if (!IMYA.startsWith("МКО"))
		throw std::exception("Неверное имя ВМ");
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive(QString("MKO_VED_") + IMYA.right(1), QVariantList() << 0);

	return SUCCESS;
}

int MApplication::ZHDAT_SOOBSHHENIE_CBK_impl(int KOD, QString INFO, int PADR, int SKOLKO)
{
	bool res;
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	res = tmp_handler.wait_for_messages(PADR, SKOLKO, KOD);

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::POLUCHIT_KONFIG_CBK_impl()
{
	return VYDAT_DIR(QVariantList() << 0x0018, QVariantList());
}

int MApplication::REKONFIG_CBK_impl()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.SendDir(QVariantList() << CBK_RECONFIG, QVariantList(), 5000);

	return SUCCESS;
}