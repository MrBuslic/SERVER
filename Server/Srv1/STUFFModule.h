#pragma once

#include "MFSKModule.h"
#include "MDSModule.h"
#include "MT8K4LModule.h"
#include "OSC5Module.h"

enum stuffChannels
{
	RBSH_CHAN = 1
};

enum NagrChannels
{
	U_MSHMO =1,
	R_MSHMO =2,
	U_MSHMR =3,
	R_MSHMR =4,

	U_PSHMO =5,
	R_PSHMO =6,
	U_PSHMR =7,
	R_PSHMR =8,

	U_KUO =9,
	R_KUO =10,
	U_KUR =11,
	R_KUR =12

};

/**
*	\class STUFFModuleDevice
*	\brief Класс сущностей,  для которых нецелесообразно выделять целый модуль
*/
class STUFFModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса STUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	STUFFModuleDevice(char* addr)
	{
		wanted_list.insert("МФСК24", boost::shared_ptr<HWDevice>());
	}
	///Группа каналов для управления МВКУ ЛКА5
	static const int MVKU_Group = (1<<(17-1)) | (1<<(18-1)) | (1<<(19-1)) | (1<<(20-1));
	///Маска выдачи
	static const int work_mask    = 0xAAA;
	///Маска контроля
	static const int control_mask = 0x555;
	/**
	*	\brief Получение указателя на устройство МФСК24, соответствующее описываемой сущности
	*	\return Указатель на устройство МФСК24
	*/
	boost::shared_ptr<MFSKModuleDevice> mfsk()
	{
		return wanted_device<MFSKModuleDevice>("МФСК24");
	}
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
};

/**
*	\class ADSSTUFFModuleDevice
*	\brief Класс для простановки номеров АДС
*/
class ADSSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	/**
	*	\brief Конструктор класса ADSSTUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	ADSSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("АДС128", boost::shared_ptr<HWDevice>());
	}
};

/**
*	\class MT8K4LSTUFFModuleDevice
*	\brief Класс для простановки зависимостей МТ8-4л (нагреватели и термодатчики ОНА АФС)
*/
class MT8K4LSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	/**
	*	\brief Конструктор класса MT8K4LSTUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	MT8K4LSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("МТ8-4Л", boost::shared_ptr<HWDevice>());
	}
};

/**
*	\class MDSSTUFFModuleDevice
*	\brief Класс для простановки зависимостей МДС32 (ОНА АФС)
*/
class MDSSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	/**
	*	\brief Конструктор класса MDSSTUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	MDSSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("МДС32", boost::shared_ptr<HWDevice>());
	}
};

/**
*	\class OSCSTUFFModuleDevice
*	\brief Класс для простановки зависимостей ОСЦ5 (секунлные метки или БКОИ)
*/
class OSCSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	/**
	*	\brief Конструктор класса OSCSTUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	OSCSTUFFModuleDevice(char* addr);
	OSC5Options getBRTKOSC5OptionsByFile(QString fname);
	void defaultBRTKOSCOptionsToFile(QString fname);
private:
	OSC5Options def_osc5_opt;
};

/**
*	\class GSCHSTUFFModuleDevice
*	\brief Класс для простановки зависимости ОЛС на ГСЧ
*/
class GSCHSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	/**
	*	\brief Конструктор класса GSCHSTUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	GSCHSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
	}
};


/**
*	\class STUFFModule
*	\brief Класс модуля для простановки зависимостей
*/
class STUFFModule : public Dereferencer<STUFFModuleDevice>
{
private:
	///Конструктор класса STUFFModule
	STUFFModule();
public:
	///Обновление списка устройств (заглушка для сохранения интерфейса)
	void RenewDevices(){}
	/**
	*	\brief Создание зависимости
	*	\param dep_name - имя зависимого модуля
	*	\param dev_name - имя устройства в модуле для проставления зависимости
	*	\param _dev - указатель на зависимое устройство
	*
	*	\return Ссылка на текущий модуль
	*/
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev); 
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
	*/
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "прочее";
	}
	/**
	*	\brief Включить режим РБШ
	*	\return Признак успешности операции
	*/
	bool rbsh_on();
	/**
	*	\brief Выключить режим РБШ
	*	\return Признак успешности операции
	*/
	bool rbsh_off();
	/**
	*	\brief Подключение МВКУ
	*	\param mask - маска подключаемых каналов
	*	\return Признак успешности операции
	*/
	bool MVKU_UKP_On(int mask);
	/**
	*	\brief Отключение МВКУ
	*	\return Признак успешности операции
	*/
	bool MVKU_UKP_Off();
	/**
	*	\brief Опрос МВКУ
	*	\return true, если хотя бы один канал подключен
	*/
	bool MVKU_Poll();
	/**
	*	\brief Получение указателя на устройство ОСЦ5, связанное с одним из устройств, входящих в состав данного модуля
	*	\param dev_name - имя зависимого устройства
	*	\return Указатель на OSC5ModuleDevice
	*/
	OSC5ModuleDevice* getOSC(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<OSC5ModuleDevice>("ОСЦ5").get();
	}
	/**
	*	\brief Получение указателя на устройство МТ8-4Л, связанное с одним из устройств, входящих в состав данного модуля
	*	\param dev_name - имя зависимого устройства
	*	\return Указатель на MT8K4LModuleDevice
	*/
	MT8K4LModuleDevice* getMT8K4L(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MT8K4LModuleDevice>("МТ8-4Л").get();
	}
	/**
	*	\brief Получение указателя на устройство МДС32, связанное с одним из устройств, входящих в состав данного модуля
	*	\param dev_name - имя зависимого устройства
	*	\return Указатель на MDSModuleDevice
	*/
	MDSModuleDevice* getMDS(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MDSModuleDevice>("МДС32").get();
	}
	/**
	*	\brief Получение указателя на устройство МФСК24, связанное с одним из устройств, входящих в состав данного модуля
	*	\param dev_name - имя зависимого устройства
	*	\return Указатель на MFSKModuleDevice
	*/
	MFSKModuleDevice* getMFSK(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MFSKModuleDevice>("МФСК24").get();
	}
	static STUFFModule& Instance()
	{
		static STUFFModule inst;
		return inst;
	}
	STUFFModule(STUFFModule const&) = delete;
	STUFFModule& operator= (STUFFModule const&) = delete;
};
