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
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_FM_14R732()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_ASN(int KONF)
{
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_ASN()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_MBK04(int KONF)
{
	return NOT_IMPLEMENTED;
};

int MApplication::VYKLYUCHIT_MBK04()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_LKA05(int KONF)
{
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_FM_LKA05()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_14R733(int KONF1, int KONF2)
{
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_14R733()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_MBK07(int KONF)
{
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_MBK07()
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_BECH(int KONF)
{
	return NOT_IMPLEMENTED;
}

int MApplication::VKLYUCHIT_BUP_AFS(int KONF)
{
	return NOT_IMPLEMENTED;
}

int MApplication::VYKLYUCHIT_BUP_AFS()
{
	return NOT_IMPLEMENTED;
};

int MApplication::USTANOVIT_MBK02_LITERA(int NOMER_LITERY)
{
	USTANOVIT_OBMEN_MKO(1);
	return VYDAT_TPO_SP(QString("ВЛт")+QString::number(NOMER_LITERY)+QString("-02"), QVariantList());
}

int MApplication::USTANOVIT_MBK04_PI15()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK04_PI8()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK04_VTF()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_14R733_PI15(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI)
{
	return NOT_IMPLEMENTED;
};

int MApplication::USTANOVIT_14R733_PI8(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI)
{
	return NOT_IMPLEMENTED;
};

int MApplication::USTANOVIT_14R733_VTF(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI)
{
	return NOT_IMPLEMENTED;
};


int MApplication::USTANOVIT_MBK07_LIT(int NOMER)
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK07_PI15()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK07_PI8(int FM, int PSP)
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK07_VTF()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK07_IM()
{
	return NOT_IMPLEMENTED;
}

int MApplication::USTANOVIT_MBK07_VYXOD(QString ANTENNA)
{
	return NOT_IMPLEMENTED;
}
