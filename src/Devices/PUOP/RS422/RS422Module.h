#pragma once
#include "hwmodule.h"

/**
*	\class RS422ModuleDevice
*	\brief Класс устройств RS422
*/
class RS422ModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса RS422ModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	RS422ModuleDevice(ViRsrc _addr);
	///Деструктор класса RS422ModuleDevice
	~RS422ModuleDevice();

	void init();
	void deinit();

	friend class RS422Module;
	static const int max_buf_size = 256;
};

/**
*	\class RS422Module
*	\brief Класс модуля устройств RS422
*/
class RS422Module : public Dereferencer<RS422ModuleDevice>
{
private:
	///Конструктор класса RS422Module
	RS422Module();
public:
	///Обновление списка устройств
	void RenewDevices();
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
		return "RS-422";
	}
	static RS422Module& Instance()
	{
		static RS422Module inst;
		return inst;
	}
	RS422Module(RS422Module const&) = delete;
	RS422Module& operator= (RS422Module const&) = delete;
};
