#include "application.h"

// Широков: эти 2 оператора не трогать до уточнения ///////////////////////////////////////////////
int MApplication::USTANOVIT_IMIT_SP(QVariantList ETALON1)
{ 
    return NOT_IMPLEMENTED; 
}; 
int MApplication::PARAMETRY_IMIT_SP(int VX, QVariantList VYX1)
{ 
    return NOT_IMPLEMENTED; 
}; 
int MApplication::VKLYUCHIT_IMIT_SP() 
{ 
 //   try
 //   {
 //       auto IsSet = [&VYX1](int input)
 //       {
 //           return (std::find(VYX1.begin(), VYX1.end(), QVariant(input)) != VYX1.end());
 //       };

	//	MBKOIModule& mbkoi_module = getModuleReference<MBKOIModule>();
 //       
 //       (*mbkoi_module)->setInfoOutputMode(IsSet(1), IsSet(2), IsSet(3));
 //       (*mbkoi_module)->loadData(ETALON, 0);


 //   }
	//catch(std::exception& err)
	//{
	//	toProtocol(QString(typeid(err).name()) + ". " + err.what());
	//}
    return NOT_IMPLEMENTED; 
}; 

int MApplication::OTKLYUCHIT_IMIT_SP() 
{ 
    return NOT_IMPLEMENTED; 
}; 

////////////////////////////////////////////////////////////////////////////////////////////////////

int MApplication::USTANOVIT_SCHBK(int SCHBK) // +
{ 
	imit_inf_schbk = QVariantList() << (SCHBK & 0xFFFF) << ((SCHBK & 0xFFFF0000) >> 16);
	getModuleReference<KPRDModule>().setSCHBK(SCHBK);
	return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 8, imit_inf_schbk);
}; 

int MApplication::VKLYUCHIT_IMIT_SCHBK() // +
{ 
	return VYDAT_DIR(QVariantList() << 0x0013, QVariantList()); 
}; 

int MApplication::OTKLYUCHIT_IMIT_SCHBK() 
{
	return VYDAT_DIR(QVariantList() << 0x0016, QVariantList()); 
}; 
 
int MApplication::USTANOVIT_IMIT_KVIT(QVariantList IMYA1) 
{ 
	auto ResolveCommand = [](const char* name) -> char
	{
		static const std::map<const char*, int> nameMap = boost::assign::map_list_of\
			("ДА СЧЗК",  0x3)
			("НЕТ СЧЗК", 0x2)
			("ДА КПИ",   0x1)
			("НЕТ КПИ",  0x0);

		auto res = nameMap.find(name);
		if (res == nameMap.end())
			throw std::invalid_argument("Не найдено имя квитанции");

		return res->second;
	};

	static const int LIST_SZ = 8;

	try
	{
		if (IMYA1.size() != LIST_SZ)
			return LogAndReturn("Неверная длина массива", ARGUMENT_ERROR);

		int dataWord = 0;
		for (int i=0; i<LIST_SZ; ++i)
		{
			dataWord |= ResolveCommand(IMYA1.at(i).toString().toLocal8Bit());
			dataWord = dataWord << 2;
		};
		
		imit_kvit_word = dataWord;

    	return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 9, QVariantList() << dataWord);
	}
	catch(const std::exception& err)
	{
		return LogAndReturn(QString(typeid(err).name()) + ". " + err.what(), DRIVER_ERROR);
	};
	return SUCCESS; 
}; 

int MApplication::VKLYUCHIT_IMIT_KVIT() 
{ 
	return VYDAT_DIR(QVariantList() << 0x0014, QVariantList()); 
}; 

int MApplication::OTKLYUCHIT_IMIT_KVIT()
{ 
   	return VYDAT_DIR(QVariantList() << 0x0015, QVariantList()); 
}; 

// TODO: fix in TZ
int MApplication::USTANOVIT_IMIT_INF_CBK(QVariantList IMYA) 
{
	return ZADAT_DANNYE(OMNIBUSModuleDevice::MKPA_ADDRESS, 10, IMYA);
}; 

int MApplication::VKLYUCHIT_IMIT_INF_CBK()
{ 
   	return VYDAT_DIR(QVariantList() << 0x00E, QVariantList()); 
}; 

int MApplication::OTKLYUCHIT_IMIT_INF_CBK()
{ 
   	return VYDAT_DIR(QVariantList() << 0x0011, QVariantList()); 
}; 

/// TEST-1003
int MApplication::VKLYUCHIT_IMIT_ZAMYK(QString SH, QString PR) { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_ZAMYK() { return NOT_IMPLEMENTED; }; 
int MApplication::VKLYUCHIT_IMIT_POMEX(int CHAST, double AMP, QString FORMA) { return NOT_IMPLEMENTED; }; 
int MApplication::OTKLYUCHIT_IMIT_POMEX() { return NOT_IMPLEMENTED; }; 
/// END Test-1003


int MApplication::PODAT_BS_UKP_LKA05(int KOD) 
{ 
	try
	{
		// 1)	Проверить состояние подачи питания на БКУПИ. TODO
		if ((*getModuleReference<KP50Module>())->check_allchan_state(true) != 3/*число каналов*/)
		{
			SNYAT_BS_UKP_LKA05();
			return NOT_IMPLEMENTED;
		}
		getModuleReference<STUFFModule>().MVKU_UKP_On(KOD);
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}; 

int MApplication::SNYAT_BS_UKP_LKA05()
{ 
	try
	{
		getModuleReference<STUFFModule>().MVKU_UKP_Off();
		toProtocol("БС от УКП с ЛКА05 снято");
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}
	return SUCCESS;
}; 