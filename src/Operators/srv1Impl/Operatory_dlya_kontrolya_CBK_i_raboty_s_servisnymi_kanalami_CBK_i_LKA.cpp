#include "application.h"
#include "CBK_RomInterfaces.h"

int MApplication::KONTROL_CBK()
{
	auto& CBK = getModuleReference<CBKModule>();
	CBK.switchDevice("ТПО ВК");
	QString err_msg;
	if (!(*CBK)->selfTest(err_msg)) //FIXME: impl int to bool
		return OTHER_ERROR;

	return SUCCESS;
}

int MApplication::CHT_CBK(QString VM, int PROGR, int ADRES, int DLINA, QVariantList& DANNYE)
{
	if (!VM.startsWith("ВМ"))
		LOG_AND_RETURN("Недопустимое имя ВМ!", ARGUMENT_ERROR);

	int vmIdx = VM.right(1).toInt() - 1;
	if ((vmIdx < 0) || (vmIdx > 3))
		LOG_AND_RETURN("Недопустимый номер ВМ!", ARGUMENT_ERROR);

	auto& dev = getModuleReference<CBKModule>();
	auto intf = (*dev)->GetPkoRomInterface(vmIdx, false);

	int bufLen = (DLINA / 4) * 4;
	std::vector<ULONG> buf(bufLen);
	
	ULONG addr = (PROGR != 0) ? intf->PtoF(ADRES) : ADRES;

	if (!intf->BlockRead(&buf[0], addr, bufLen))
		throw std::logic_error("Ошибка чтения!");

	DANNYE.clear();
	foreach(ULONG val, buf)
	{
		DANNYE << static_cast<unsigned char>(val & 0xFF) \
			<< static_cast<unsigned char>((val & 0xFF00) >> 8) \
			<< static_cast<unsigned char>((val & 0xFF0000) >> 16) \
			<< static_cast<unsigned char>((val & 0xFF000000) >> 24);
	};

	return SUCCESS;
}

int MApplication::VVOD_CBK_MKO_VM(QString TIP, QString IMYA, QVariantList VM1)
{
	(*getModuleReference<CBKModule>())->ValidateImateTypeWithString(GetAbsPath(IMYA), "СПО");

	auto pOmni = &getModuleReference<OMNIBUSModule>();
	OMNI_Abonent* abonent = pOmni->getDefaultAbonent((**pOmni)->getSourceChannel());
	if (!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	CBK_SPO_TYPE_t spo_type = GetSPOTypeForName(TIP);

	static const QVariantList AllVMs = QVariantList() << "ВМ1" << "ВМ2" << "ВМ3" << "ВМ4";

	for (auto it = VM1.begin(); it != VM1.end(); ++it)
	{
		if (AllVMs.indexOf(it->toString()) == -1)
			LOG_AND_RETURN(QString("Неверное имя ВМ: %1").arg(it->toString()), ARGUMENT_ERROR);

		int vmIdx = it->toString().right(1).toInt() - 1; // should be in range [0..3]
		int hold_mask = 0xF & (0xF ^ (1 << vmIdx));

		toProtocol(QString("Начало работы с %0, маска блокируемых ВМ: 0x%1")\
			.arg(it->toString()).arg(hold_mask, 0, 16));

		if (ZAZHAT_CBK(0xF) != SUCCESS)
			LOG_AND_RETURN("Не удалось заблокировать все ВМ", LOGIC_ERROR)

			toProtocol("Заблокированы все ВМ, включение текущего ВМ...");

		if (VKLYUCHIT_S_CBK(QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось включить ВМ для записи загрузчика", LOGIC_ERROR)

			toProtocol("ВМ включён, начало записи загрузчика...");

		saveSpoType(vmIdx, CBK_SPO_TYPE_t::FLASH);

		if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO,
			&CBKModuleDevice::WriteTPPNoHold,
			"СПО",
			m_config.GetString("mkoflash_image",
			"mko_flashstrap.rom"),
			QVariantList() << *it
			) != SUCCESS)
			LOG_AND_RETURN("Не удалось записать загрузчик", LOGIC_ERROR)

			toProtocol("Загрузчик записан, перезапуск ВМ...");

		if (OTKLYUCHIT_S_CBK(QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось отключить ВМ после записи загрузчика", LOGIC_ERROR)

			toProtocol("ВМ выключен, включение...");

		if (VKLYUCHIT_S_CBK(QVariantList() << *it) != SUCCESS)
			LOG_AND_RETURN("Не удалось включить ВМ после записи загрузчика", LOGIC_ERROR)

			toProtocol("ВМ включён, разблокирование...");

		if (ZAZHAT_CBK(hold_mask) != SUCCESS)
			LOG_AND_RETURN("Не удалось разблокировать текущий ВМ", LOGIC_ERROR)

			toProtocol("ВМ разблокирован, ожидание ответа загрузчика...");

		if (ZHDAT_SOOBSHHENIE_CBK(
			0x3,
			"",
			0x4,
			m_config.GetInt("mkoflash_timeout_responce", 130000)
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

			saveSpoType(vmIdx, spo_type);
			toProtocol("СПО по МКО записано");
	}

	if (ZAZHAT_CBK(0) != SUCCESS)
		LOG_AND_RETURN("Не удалось разблокировать все ВМ", LOGIC_ERROR)

		toProtocol("ВМ разблокированы, отключение питания ЦБК...");

	if (OTKLYUCHIT_S_CBK(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после ввода СПО", LOGIC_ERROR)

		toProtocol("Отключение ЦБК успешно, включение ЦБК");

	if (VKLYUCHIT_S_CBK(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ЦБК после ввода СПО", LOGIC_ERROR)

		toProtocol("Включение ЦБК успешно");

	return SUCCESS;
}

int MApplication::VVOD_CBK_MKO_VM_MMO(QString IMYA, QVariantList VM1)
{
	if (VM1.empty())
		LOG_AND_RETURN("Список ВМ пуст!", ARGUMENT_ERROR);

	(*getModuleReference<CBKModule>())->ValidateImateTypeWithString(GetAbsPath(IMYA), "СПО");

	auto pOmni = &getModuleReference<OMNIBUSModule>();
	OMNI_Abonent* abonent = pOmni->getDefaultAbonent((**pOmni)->getSourceChannel());
	if (!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	static const QVariantList AllVMs = QVariantList() << "ВМ1" << "ВМ2" << "ВМ3" << "ВМ4";

	int active_vms = 0, hold_mask = 0xF, master_vm = 99;
	QString master_vm_name;

	for (auto it = VM1.begin(); it != VM1.end(); ++it)
	{
		if (AllVMs.indexOf(it->toString()) == -1)
			LOG_AND_RETURN(QString("Неверное имя ВМ: %1").arg(it->toString()), ARGUMENT_ERROR);

		int vmIdx = it->toString().right(1).toInt() - 1; // should be in range [0..3]
		int vmBit = 1 << vmIdx;

		hold_mask ^= vmBit; // выбрасываем указанный ВМ из маски блокируемых
		active_vms |= vmBit; // добавляем ВМ в маску используемых

		if (master_vm > vmIdx) // выбираем новый ведущий ВМ -- с минимальным номером
		{
			master_vm = vmIdx;
			master_vm_name = it->toString();
		}
	}

	if (OTKLYUCHIT_S_CBK(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК перед вводом СПО", LOGIC_ERROR);

	Sleep(4000); // FIXME

	toProtocol(QString("Начало работы с %0, маска блокируемых ВМ: 0x%1")\
		.arg(master_vm_name).arg(hold_mask, 0, 16));
	if (ZAZHAT_CBK(hold_mask) != SUCCESS)
		LOG_AND_RETURN("Не удалось заблокировать ВМ, не входящие в конфигурацию", LOGIC_ERROR);

	toProtocol("ВМ заблокированы, включение ведущего ВМ...");
	if (VKLYUCHIT_S_CBK(QVariantList() << master_vm_name) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ВМ для записи загрузчика", LOGIC_ERROR);

	toProtocol("ВМ включён, начало записи загрузчика...");
	if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO,
		&CBKModuleDevice::WriteTPPNoHold,
		"СПО",
		m_config.GetString("mkoflash_image",
		"mko_flashstrap.rom"),
		QVariantList() << master_vm_name
		) != SUCCESS)
		LOG_AND_RETURN("Не удалось записать загрузчик", LOGIC_ERROR);

	toProtocol("Загрузчик записан, перезапуск ВМ...");
	if (OTKLYUCHIT_S_CBK(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ВМ после записи загрузчика", LOGIC_ERROR)

		Sleep(4000); // FIXME

	toProtocol("ВМ выключен, включение...");
	if (VKLYUCHIT_S_CBK(QVariantList() << master_vm_name) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ВМ после записи загрузчика", LOGIC_ERROR)

		toProtocol("Ожидание ответа загрузчика...");
	if (ZHDAT_SOOBSHHENIE_CBK(
		0x3,
		"",
		0x4,
		m_config.GetInt("mkoflash_timeout_responce", 130000)
		) != SUCCESS)
		LOG_AND_RETURN("Не удалось дождаться ответа загрузчика после включения ЦБК", LOGIC_ERROR);

	toProtocol("Получен ответ от загрузчика по МКО, начало записи...");
	if (OPERATE_SPO_CBK(
		CBKModuleDevice::romInterface_MKO,
		&CBKModuleDevice::WriteTPPNoHold,
		"СПО",
		IMYA,
		QVariantList() << master_vm_name
		) != SUCCESS)
		LOG_AND_RETURN("Не удалось осуществить запись СПО по МКО", LOGIC_ERROR);

	toProtocol("Отключение питания ЦБК...");
	if (OTKLYUCHIT_S_CBK(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после ввода СПО", LOGIC_ERROR)

		toProtocol("Питание отключено, разблокировка всех ВМ ЦБК...");
	if (ZAZHAT_CBK(0) != SUCCESS)
		LOG_AND_RETURN("Не удалось разблокировать все ВМ", LOGIC_ERROR)

		toProtocol("Запись СПО завершена.");

	return SUCCESS;
}

int MApplication::OPERATE_SPO_CBK(CBKModuleDevice::RomInterfaceType channel, tpMethod operation, QString TIP, QString IMYA, QVariantList VM1)
{
	auto& CBK = getModuleReference<CBKModule>();
	CBK.switchDevice("ТПО ВК");
	auto CBKdev = (*CBK);
	int imgtype = CBKdev->CheckImageType(GetAbsPath(IMYA));
	if (imgtype & romNotInit)
	{
		toProtocol("Не найдена зависимость RS-422 - ЦБК");
		return ARGUMENT_ERROR;
	}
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

	return okFlag ? SUCCESS : LOGIC_ERROR;
};

int MApplication::SRAVNIT_CBK(QString TIP, QString IMYA, QVariantList VM1)
{
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, 
		&CBKModuleDevice::CompareTPP, TIP, IMYA, VM1);
};

int MApplication::VVOD_CBK(QString TIP, QString IMYA, QVariantList VM1)
{
#ifdef OLD_CRATE
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, 
		&CBKModuleDevice::WriteTPPNoHold, TIP, IMYA, VM1);
#else
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, 
		&CBKModuleDevice::WriteTPP, TIP, IMYA, VM1);
#endif
}

int MApplication::STERET_CBK(QString VM, int NOMER)
{
	getModuleReference<CBKModule>().switchDevice("ТПО ВК");
	if (!VM.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	int vmnumber = VM.right(1).toInt(); // should be in range [1..4]
	auto cbk = (*getModuleReference<CBKModule>());
	cbk->EraseSector(cbk->GetPkoRomInterface(vmnumber-1, false).get(), NOMER);
	return SUCCESS;
}

int MApplication::VKLYUCHIT_VM_CBK(QString IMYA)
{
	if (!IMYA.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive(QString("VKL_") + IMYA, QVariantList() << 0);

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_VM_CBK(QString IMYA)
{
	if (!IMYA.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive(QString("VYKL_") + IMYA, QVariantList() << 0);

	return SUCCESS;
}
int MApplication::ZAMENA_VM_MKO(QString IMYA)
{
	if (!IMYA.startsWith("МКО"))
		throw std::exception("Неверное имя ВМ");
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.send_directive(QString("MKO_VED_") + IMYA.right(1), QVariantList() << 0);

	return SUCCESS;
}

int MApplication::ZHDAT_SOOBSHHENIE_CBK(int KOD, QString INFO, int PADR, int SKOLKO)
{
	QMutexLocker locker(&mko_mutex);
	bool res;
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	res = tmp_handler.wait_for_messages(PADR, SKOLKO, KOD);

	return res ? SUCCESS : LOGIC_ERROR;
}

int MApplication::POLUCHIT_KONFIG_CBK()
{
	return VYDAT_DIR(QVariantList() << 0x0018, QVariantList());
}

int MApplication::REKONFIG_CBK()
{
	OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
	tmp_handler.SendDir(QVariantList() << CBK_RECONFIG, QVariantList(), 5000);

	return SUCCESS;
}

int MApplication::IZMENIT_ZAGRUZCHIK_CBK(QString IMYA_FAJLA)
{
	if (IMYA_FAJLA.right(4) != ".rom")
		LOG_AND_RETURN("Формат файла-загрузчика СПО ЦБК должен быть ROM", LOGIC_ERROR);

	QString app_dir = QCoreApplication::applicationDirPath();
	QString fullPath = app_dir + "/ROM/" + IMYA_FAJLA;

	QFileInfo check_file(fullPath);

	if (!check_file.exists() || !check_file.isFile())
		LOG_AND_RETURN(QString("Файл %1 не существует").arg(fullPath), LOGIC_ERROR);

	m_config.SetString("mkoflash_image", IMYA_FAJLA);
	return SUCCESS;
}

int MApplication::SCHITAT_ZAGRUZCHIK_CBK(QString& IMYA_FAJLA)
{
	IMYA_FAJLA = m_config.GetString("mkoflash_image", "mko_flashstrap.rom");
	LOG_AND_RETURN(QString("Имя файла-загрузчика СПО ЦБК: %1").arg(IMYA_FAJLA), SUCCESS);
}