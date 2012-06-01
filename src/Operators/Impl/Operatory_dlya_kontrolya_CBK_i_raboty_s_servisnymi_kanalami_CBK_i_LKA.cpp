#include "application.h"

int MApplication::KONTROL_CBK()
{
	try
	{
		getModuleReference<CBKModule>().switchDevice("ТПО ВК");
		QString err_msg;
		if (!(*getModuleReference<CBKModule>())->selfTest(err_msg)) //FIXME: impl int to bool
			return OTHER_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::OPERATE_SPO_CBK(tpMethod operation, QString TIP, QString IMYA, QVariantList VM1)
{
    try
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

        for (QVariantList::iterator it=VM1.begin(); it!=VM1.end(); ++it)
        {
            int vmnumber = (*it).toString().right(1).toInt(); // should be in range [1..4] 
            ((*getModuleReference<CBKModule>())->*operation)(vmnumber-1, IMYA);
        }
    }
    catch(std::exception& err)
    {
        toProtocol(QString(typeid(err).name()) + ". " + err.what());
        return DRIVER_ERROR;
    }
    return SUCCESS;
};

int MApplication::SRAVNIT_CBK(QString TIP, QString IMYA, QVariantList VM1)
{
    return OPERATE_SPO_CBK(&CBKModuleDevice::CompareTPP, TIP, IMYA, VM1);
};

int MApplication::VVOD_CBK(QString TIP, QString IMYA, QVariantList VM1)
{
    return OPERATE_SPO_CBK(&CBKModuleDevice::WriteTPP, TIP, IMYA, VM1);
}

int MApplication::STERET_CBK(QString VM, int NOMER)
{
	try
	{
		getModuleReference<CBKModule>().switchDevice("ТПО ВК");
		if (!VM.startsWith("ВМ"))
			throw std::exception("Неверное имя ВМ");
		int vmnumber = VM.right(1).toInt(); // should be in range [1..4]
		if ((*getModuleReference<CBKModule>())->EraseSector(vmnumber-1, NOMER) != 0)
			return OTHER_ERROR;

	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}

int MApplication::VKLYUCHIT_VM_CBK(QString IMYA)
{
	try
	{
		if (!IMYA.startsWith("ВМ"))
			throw std::exception("Неверное имя ВМ");
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		if(!tmp_handler.send_directive(QString("VKL_") + IMYA, 0))
			return OTHER_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::VYKLYUCHIT_VM_CBK(QString IMYA)
{
	try
	{
		if (!IMYA.startsWith("ВМ"))
			throw std::exception("Неверное имя ВМ");
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		if(!tmp_handler.send_directive(QString("VYKL_") + IMYA, 0))
			return OTHER_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}
int MApplication::ZAMENA_VM_MKO(QString IMYA)
{
	try
	{
		if (!IMYA.startsWith("МКО"))
			throw std::exception("Неверное имя ВМ");
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		if(! tmp_handler.send_directive(QString("MKO_VED_") + IMYA.right(1), 0))
			return OTHER_ERROR;
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::ZHDAT_SOOBSHHENIE_CBK(int KOD, QString INFO, int PADR, int SKOLKO)
{
	bool res;
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		res = (*tmp_handler)->wait_for_messages(PADR, SKOLKO, false, KOD);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return res?SUCCESS:LOGIC_ERROR;
}

int MApplication::POLUCHIT_KONFIG_CBK()
{
	try
	{
		VYDAT_DIR(QVariantList() << 0x0018, QVariantList());
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}

int MApplication::REKONFIG_CBK()
{
	try
	{
	try
	{
		OMNIBUSModule& tmp_handler = getModuleReference<OMNIBUSModule>();
		bool tmp_flag = (*tmp_handler)->get_waiting_messages();
		(*tmp_handler)->set_waiting_messages(false);
		(*tmp_handler)->SendDir((*tmp_handler)->getSourceChannel(), QVariantList() << 0x00FE, QVariantList(), 5000);
		(*tmp_handler)->set_waiting_messages(tmp_flag);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;	
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}
