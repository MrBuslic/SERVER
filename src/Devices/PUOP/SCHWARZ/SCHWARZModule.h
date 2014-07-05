#pragma once
#include "hwmodule.h"

/**
*	\class NRPZ_Err
*	\brief Класс описывающий ошибки NRP-Z
*/
class SCHWARZ_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса SCHWARZ_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	SCHWARZ_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class NRPZModuleDevice
*	\brief Класс устройств NRP-Z
*/
class SCHWARZModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса SCHWARZModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	SCHWARZModuleDevice(ViRsrc _addr);
	///Деструктор класса SCHWARZModuleDevice
	~SCHWARZModuleDevice();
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
	void set_power(double _power);
	void set_chan_on();
	void set_freq(double _freq);
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
private:
	///Связь с модулем
	friend class SCHWARZModule;
	int power;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};


/**
*	\class SCHWARZModule
*	\brief Класс модуля устройств Rohde Schwarz
*/
class SCHWARZModule : public Dereferencer<SCHWARZModuleDevice>
{
private:
	///Конструктор класса NRPZModule
	SCHWARZModule();
	friend struct Loki::CreateUsingNew<SCHWARZModule>;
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
		return "Rohde Schwarz";
	}
};
SINGLETON_DEF(SCHWARZModule);

