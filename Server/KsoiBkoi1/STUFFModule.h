#pragma once

#include "OLSModule.h"
#include "MFSKModule.h"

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
*	\class MT8K4LSTUFFModuleDevice
*	\brief Класс для простановки зависимостей МТ8-4л (нагреватели и термодатчики ОНА АФС)
*/
class OLSSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	/**
	*	\brief Конструктор класса MT8K4LSTUFFModuleDevice
	*	\param _addr - заглушка для соблюдения интерфейса
	*/
	OLSSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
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
	static STUFFModule& Instance()
	{
		static STUFFModule inst;
		return inst;
	}
	STUFFModule(STUFFModule const&) = delete;
	STUFFModule& operator= (STUFFModule const&) = delete;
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
	*	\brief Получение указателя на устройство МФСК24, связанное с одним из устройств, входящих в состав данного модуля
	*	\param dev_name - имя зависимого устройства
	*	\return Указатель на MFSKModuleDevice
	*/
	MFSKModuleDevice* getMFSK(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MFSKModuleDevice>("МФСК24").get();
	}
	/**
	*	\brief Получение указателя на устройство МФСК24, связанное с одним из устройств, входящих в состав данного модуля
	*	\param dev_name - имя зависимого устройства
	*	\return Указатель на MFSKModuleDevice
	*/
	OLSModuleDevice* getOLS(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<OLSModuleDevice>("ОЛС").get();
	}
};

typedef STUFFModule SSTUFFModule;