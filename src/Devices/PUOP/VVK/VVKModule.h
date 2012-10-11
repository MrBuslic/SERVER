#pragma once
#include "hwmodule.h"

enum VVKChan 
{
	first_chan =1
};

///Класс описывающий ошибки ВВК
class VVK_Err : public std::exception
{
public:

	VVK_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

enum IN_CHAN
{
	EI,
	SUM
};

///Класс устройств ВВК
class VVKModuleDevice : public HWDevice
{
public:
	VVKModuleDevice(ViRsrc _addr);
	~VVKModuleDevice();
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

class VVKModule : public Dereferencer<VVKModuleDevice>
{
private:
	VVKModule();
	friend struct Loki::CreateUsingNew<VVKModule>;
public:
	void RenewDevices();
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "ВВК";
	}
};
SINGLETON_DEF(VVKModule);

