#pragma once
#include "FOIModuleDevice.h"

/**
*	\class FOI_Interface
*	\brief Интерфейс для прерываний ЦБК
*/
class FOI_Interface
{
public:
	///Выслать прерывание
	virtual int CBK_interupt() =0;
};

/**
*	\class FOIModule
*	\brief Модуль устройств ФОИ
*/
class FOIModule : public Dereferencer<FOIModuleDevice>, public FOI_Interface
{
private:
	///Конструктор класса FOIModule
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


public:
	static FOIModule& Instance()
	{
		static FOIModule inst;
		return inst;
	}
	FOIModule(FOIModule const&) = delete;
	FOIModule& operator= (FOIModule const&) = delete;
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
		return "ФОИ";
	}
	///Выдача Запроса 1 для ЦБК
	int CBK_interupt();
	/**
	*	\brief Контроль реакции ЦБК на имитацию прерываний
	*	\param n - номер имитируемого прерывания
	*	\return Возвращает признак успешности контроля
	*/
	bool kont_zapros(int n);

	void run_interrupt(short n);
private:
	///Номер канала по-умолчанию
	static const int default_chan = 1;
	///Линия по-умолчанию
	static const int default_line = 3;
	///Напряжение по-умолчанию
	static const int default_voltage = 5;
	///Длиельность по-умолчанию
	const float default_duration;
	///Массив напряжений
	std::vector<float> uImpulse;
	///Массив длительностей
	std::vector<float> tImpulse;
};