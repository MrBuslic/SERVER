#pragma once
#include "hwmodule.h"

#pragma warning (push, 1) 
#include <unvvk4.h>
#pragma warning (pop) 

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
	VVKModuleDevice(ViRsrc _addr) : HWDevice(), addr(_addr)
	{
		int err = unvvk4_init(_addr, 1, 1, &handler);
		if(err)
			throw VVK_Err("модуль ВВК: Ошибка инициализации", err);
	}
	~VVKModuleDevice()
	{
		unvvk4_close(handler);
	}
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code)
	{
		char tmp[max_buf_size];
		unvvk4_error_message (handler, err_code, tmp);
		throw VVK_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
	}
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
	void config_r();
	void switch_chan_on(int in_chan, char* chan_list);
	void switch_chan_on(int in_chan, int n_chan);
	void switch_chan_off(char* chan_list);
	void switch_chan_off(int n_chan);
	void switch_all_chan_off();
private:
	ViRsrc addr;
	///Указатель на сеанс устройства
	ViSession handler;
	///Связь с модулем
	friend class VVKModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

class VVKModule : public Dereferencer<VVKModuleDevice>
{
private:
	VVKModule()
	{
		SearchDevices<VVKModuleDevice>("ВВК4", UNVVK4_MODEL_CODE);
		SearchDevices<VVKModuleDevice>("ВВК5", UNVVK5_MODEL_CODE);
	}
	friend struct Loki::CreateUsingNew<VVKModule>;
public:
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

