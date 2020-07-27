#pragma once
#include "hwmodule.h"

/**
*	\class NRPZ_Err
*	\brief Класс описывающий ошибки NRP-Z
*/
class NRPZ_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса NRPZ_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	NRPZ_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class NRPZModuleDevice
*	\brief Класс устройств NRP-Z
*/
class NRPZModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса NRPZModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	NRPZModuleDevice(ViRsrc _addr);
	///Деструктор класса NRPZModuleDevice
	~NRPZModuleDevice();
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
	/**
	*	\brief Функция запуска и получения результата измерения мощности
	*	\return Результат измерения мощности
	*/
	double get_power();
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
private:
	///Связь с модулем
	friend class NRPZModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};


/**
*	\class NRPZModule
*	\brief Класс модуля устройств NRP-Z
*/
class NRPZModule : public Dereferencer<NRPZModuleDevice>
{
private:
	///Конструктор класса NRPZModule
	NRPZModule();

public:
	///Обновление списка устройств
	void RenewDevices();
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
	static QString getNamePrefix()
	{
		return "NRP-Z";
	}
	static NRPZModule& Instance()
	{
		static NRPZModule inst;
		return inst;
	}
	NRPZModule(NRPZModule const&) = delete;
	NRPZModule& operator= (NRPZModule const&) = delete;
};

