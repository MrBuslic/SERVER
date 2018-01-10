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
	friend struct Loki::CreateUsingNew<USUWRITEModule>;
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


};
SINGLETON_DEF(USUWRITEModule);