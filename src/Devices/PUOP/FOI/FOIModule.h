#pragma once
#include "FOIModuleDevice.h"

class FOI_Interface
{
public:
	virtual int CBK_interupt() =0;
};

class FOIModule : public Dereferencer<FOIModuleDevice>, public FOI_Interface
{
private:
	FOIModule();
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<FOIModule>;
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	void RenewDevices();
	static QString getNamePrefix()
	{
		return "ФОИ";
	}
	///Выдача Запроса 1 для ЦБК
	int CBK_interupt();
	bool kont_zapros(int n);
private:
	///канал по-умолчанию
	static const int default_chan = 1;
	///линия по-умолчанию
	static const int default_line = 3;
	///напряжение по-умолчанию
	static const int default_voltage = 4;
	///длиельность по-умолчанию
	const float default_duration;
	std::vector<float> uImpulse;
	std::vector<float> tImpulse;
};
SINGLETON_DEF(FOIModule);