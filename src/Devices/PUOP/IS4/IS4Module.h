#pragma once
#include "hwmodule.h"

/**
*	\class IS4_Err
*	\brief Класс описывающий ошибки ИС4
*/
class IS4_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса IS4_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	IS4_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class IS4ModuleDevice
*	\brief Класс устройств ИС4
*/
class IS4ModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса IS4ModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	IS4ModuleDevice(ViRsrc _addr);
	///Деструктор класса IS4ModuleDevice
	~IS4ModuleDevice();
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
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
	*	\brief Подготовка к измерению сопротивления
	*	\param predel - предел измерения
	*/
	void prepare_for_r(int predel = 3/*1кОм*/);
	/**
	*	\brief Подготовка к измерению сопротивления изоляции
	*/
	void prepare_for_r_is();
	/**
	*	\brief Останов выдачи напряжения
	*/
	void stop_process();
	/**
	*	\brief Запуск однократного измерения
	*	\return Измеренное значение
	*/
	double get_value();
	/**
	*	\brief Ожидание завершения операции и готовнсти устройства к следующей
	*	\param _periods 
	*/
	bool wait_ready(int _periods = 10);
private:
	///Связь с модулем
	friend class IS4Module;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

/**
*	\class IS4Module
*	\brief Класс модуля устройств ИС4
*/
class IS4Module : public Dereferencer<IS4ModuleDevice>
{
private:
	///Конструктор класса IS4Module
	IS4Module();
	friend struct Loki::CreateUsingNew<IS4Module>;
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
};
SINGLETON_DEF(IS4Module);

