#pragma once
#include "hwmodule.h"
#include "IS4ModuleDevice.h"


/**
*	\class IS4Module
*	\brief Класс модуля устройств ИС4
*/
class IS4Module : public Dereferencer<IS4ModuleDevice>
{
private:
	///Конструктор класса IS4Module
	IS4Module();

public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "ИС4";
	}
	static IS4Module& Instance()
	{
		static IS4Module inst;
		return inst;
	}
	IS4Module(IS4Module const&) = delete;
	IS4Module& operator= (IS4Module const&) = delete;
};
