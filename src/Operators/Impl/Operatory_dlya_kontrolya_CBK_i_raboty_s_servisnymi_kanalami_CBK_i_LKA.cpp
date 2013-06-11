#include "application.h"

int MApplication::KONTROL_CBK_impl()
{
	auto& CBK = getModuleReference<CBKModule>();
	CBK.switchDevice("ТПО ВК");
	QString err_msg;
	if (!(*CBK)->selfTest(err_msg)) //FIXME: impl int to bool
		return OTHER_ERROR;

	return SUCCESS;
}

int MApplication::VVOD_CBK_MKO_impl(QString IMYA)
{
	static const QVariantList AllVMs = QVariantList() << "ВМ1" << "ВМ2" << "ВМ3" << "ВМ4";

	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК", LOGIC_ERROR);

	for (auto vmIt = AllVMs.begin(), vmend = AllVMs.end(); vmIt != vmend; ++vmIt)
	{
		QString vmname = vmIt->toString();

		if (VKLYUCHIT_S_CBK_impl(QVariantList() << vmname) != SUCCESS)
			LOG_AND_RETURN(QString("Не удалось включить %1").arg(vmname) , LOGIC_ERROR);

		if (STERET_CBK_impl(vmname, 7) != SUCCESS)
			LOG_AND_RETURN(QString("Не удалось стереть сектор 7 в %1").arg(vmname), LOGIC_ERROR);
	}

	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК", LOGIC_ERROR);

	if (VKLYUCHIT_S_CBK_impl(QVariantList() << "ВМ1") != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ВМ1 для записи загрузчика", LOGIC_ERROR);

	if (VVOD_CBK_impl("СПО", "mko_flashstrap.rom", QVariantList() << "ВМ1"))
		LOG_AND_RETURN("Не удалось записать загрузчик в ВМ1", LOGIC_ERROR);

	if (OTKLYUCHIT_S_CBK_impl(QVariantList() << "ВМ1") != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ВМ1 после записи загрузчика", LOGIC_ERROR);

	if (VKLYUCHIT_S_CBK_impl(QVariantList() << "ВМ1") != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ВМ1 после записи загрузчика", LOGIC_ERROR);

	if (ZHDAT_SOOBSHHENIE_CBK_impl(0x3, "", 0x4, 100000) != SUCCESS)
		LOG_AND_RETURN("Не удалось дождаться ответа загрузчика после включения ВМ1", LOGIC_ERROR);

	// TODO: load SPO
	if (OPERATE_SPO_CBK(CBKModuleDevice::romInterface_MKO, &CBKModuleDevice::WriteTPP, "СПО", IMYA, QVariantList() << "ВМ1") != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после ввода СПО", LOGIC_ERROR);


	if (OTKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось отключить ЦБК после ввода СПО", LOGIC_ERROR);

	if (VKLYUCHIT_S_CBK_impl(AllVMs) != SUCCESS)
		LOG_AND_RETURN("Не удалось включить ЦБК после ввода СПО", LOGIC_ERROR);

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

	int ret = 0;
	for (QVariantList::iterator it=VM1.begin(); it!=VM1.end(); ++it)
	{
		int vmnumber = (*it).toString().right(1).toInt(); // should be in range [1..4] 
		if (channel == CBKModuleDevice::romInterface_PKO)
			ret |= (CBKdev->*operation)((CBKdev->GetPkoRomInterface(vmnumber-1)).get(), IMYA);
		else
		{
			MkoRomInterface mkoRomIf = MkoRomInterface(&(getModuleReference<OMNIBUSModule>()));
			ret |= (CBKdev->*operation)(&mkoRomIf, IMYA);
		}
	}

	if (ret)
		return LOGIC_ERROR;
	return SUCCESS;
};

int MApplication::SRAVNIT_CBK_impl(QString TIP, QString IMYA, QVariantList VM1)
{
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, &CBKModuleDevice::CompareTPP, TIP, IMYA, VM1);
};

int MApplication::VVOD_CBK_impl(QString TIP, QString IMYA, QVariantList VM1)
{
	return OPERATE_SPO_CBK(CBKModuleDevice::romInterface_PKO, &CBKModuleDevice::WriteTPP, TIP, IMYA, VM1);
}

int MApplication::STERET_CBK_impl(QString VM, int NOMER)
{
	getModuleReference<CBKModule>().switchDevice("ТПО ВК");
	if (!VM.startsWith("ВМ"))
		throw std::exception("Неверное имя ВМ");
	int vmnumber = VM.right(1).toInt(); // should be in range [1..4]
	auto cbk = (*getModuleReference<CBKModule>());
	cbk->EraseSector(cbk->GetPkoRomInterface(vmnumber-1).get(), NOMER);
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
