#pragma once
#include "USUWRITEModuleDevice.h"



/**
*	\class KPRDModule
*	\brief Класс модуля КПРД
*/
class USUWRITEModule : public Dereferencer<USUWRITEModuleDevice>
{
private:
	USUWRITEModule();
	static USUWRITEModule& Instance()
	{
		static USUWRITEModule inst;
		return inst;
	}
	USUWRITEModule(USUWRITEModule const&) = delete;
	USUWRITEModule& operator= (USUWRITEModule const&) = delete;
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
	static USUWRITEModule& Instance()
	{
		static USUWRITEModule inst;
		return inst;
	}
	USUWRITEModule(USUWRITEModule const&) = delete;
	USUWRITEModule& operator= (USUWRITEModule const&) = delete;

};
typedef USUWRITEModule SUSUWRITEModule;