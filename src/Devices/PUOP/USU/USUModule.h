#pragma once
#include "USUModuleDevice.h"



/**
*	\class KPRDModule
*	\brief Класс модуля КПРД
*/
class USUModule : public Dereferencer<USUModuleDevice>
{
private:
	USUModule();
	static USUModule& Instance()
	{
		static USUModule inst;
		return inst;
	}
	USUModule(USUModule const&) = delete;
	USUModule& operator= (USUModule const&) = delete;
public:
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
	static USUModule& Instance()
	{
		static USUModule inst;
		return inst;
	}
	USUModule(USUModule const&) = delete;
	USUModule& operator= (USUModule const&) = delete;

};
typedef USUModule SUSUModule;