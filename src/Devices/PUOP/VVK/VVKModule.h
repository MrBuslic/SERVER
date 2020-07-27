#pragma once
#include "hwmodule.h"

enum VVKChan 
{
	first_chan =1
};

/**
*	\class VVK_Err
*	\brief Класс описывающий ошибки ВВК
*/
class VVK_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса VVK_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	VVK_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

enum IN_CHAN
{
	EI,
	SUM
};

/**
*	\class VVKModuleDevice
*	\brief Класс устройств ВВК
*/
class VVKModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса VVKModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	VVKModuleDevice(ViRsrc _addr);
	///Деструктор класса VVKModuleDevice
	~VVKModuleDevice();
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
	///Подключение измерительных линий для измерения сопротивления
	void config_r();
	void config_u();
	///Подключение измерительных линий для измерения сопротивления изоляции
	void config_r_is();
	/**
	*	\brief Подключение маски каналов
	*	\param in_chan - измерительная линия, куда подключаем
	*	\param chan_list - список каналов
	*/
	void switch_chan_on(int in_chan, char* chan_list);
	/**
	*	\brief Подключение одного канала
	*	\param in_chan - измерительная линия, куда подключаем
	*	\param n_chan - номер канала
	*/
	void switch_chan_on(int in_chan, int n_chan);
	/**
	*	\brief Отключение маски каналов
	*	\param in_chan - измерительная линия, откуда отключаем
	*	\param chan_list - список каналов
	*/
	void switch_chan_off(int in_chan, char* chan_list);
	/**
	*	\brief Отключение одного канала
	*	\param in_chan - измерительная линия, откуда отключаем
	*	\param n_chan - номер канала
	*/
	void switch_chan_off(int in_chan, int n_chan);
private:
	///Связь с модулем
	friend class VVKModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

/**
*	\class VVKModule
*	\brief Класс модуля устройств ВВК (как ВВК4, так ВВК5)
*/
class VVKModule : public Dereferencer<VVKModuleDevice>
{
private:
	///Конструктор класса VVKModule
	VVKModule();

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
		return "ВВК";
	}

	static VVKModule& Instance()
	{
		static VVKModule inst;
		return inst;
	}
	VVKModule(VVKModule const&) = delete;
	VVKModule& operator= (VVKModule const&) = delete;

};
