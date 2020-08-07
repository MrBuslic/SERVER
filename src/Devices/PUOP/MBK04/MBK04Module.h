#pragma once
#include "MBK04ModuleDevice.h"
#include "HWModule.h"

/**
*	\class MBK04Module
*	\brief Класс модуля МБК04
*/
class MBK04Module : public Dereferencer<MBK04ModuleDevice>
{
private:
	///Конструктор класса MBK04Module
	MBK04Module();
	
public:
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
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix();
	///Заглушка обновления списка устройств
	void RenewDevices();

	static MBK04Module& Instance()
	{
		static MBK04Module inst;
		return inst;
	}
	MBK04Module(MBK04Module const&) = delete;
	MBK04Module& operator= (MBK04Module const&) = delete;
};
typedef MBK04Module SMBK04Module;