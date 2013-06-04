#include "application.h"

int MApplication::KONTROL_CBK_impl()
{
	getModuleReference<CBKModule>().switchDevice("ТПО ВК");
	QString err_msg;
	if (!(*getModuleReference<CBKModule>())->selfTest(err_msg)) //FIXME: impl int to bool
		return OTHER_ERROR;

	return SUCCESS;
}

int MApplication::VVOD_CBK_MKO_impl(QString IMYA)
{

	return NOT_IMPLEMENTED;
}

int MApplication::OPERATE_SPO_CBK(CBKModuleDevice::RomInterfaceType channel, tpMethod operation, QString TIP, QString IMYA, QVariantList VM1)
{
  getModuleReference<CBKModule>().switchDevice("ТПО ВК");
  int imgtype = (*getModuleReference<CBKModule>())->CheckImageType(GetAbsPath(IMYA));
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
	auto cbk = (*getModuleReference<CBKModule>());
  for (QVariantList::iterator it=VM1.begin(); it!=VM1.end(); ++it)
  {
      int vmnumber = (*it).toString().right(1).toInt(); // should be in range [1..4] 
			if (channel == CBKModuleDevice::romInterface_PKO)
				ret |= (cbk->*operation)((cbk->GetPkoRomInterface(vmnumber-1)).get(), IMYA);
			else
			{
				MkoRomInterface mkoRomIf = MkoRomInterface(&(getModuleReference<OMNIBUSModule>()));
				ret |= (cbk->*operation)(&mkoRomIf, IMYA);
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
