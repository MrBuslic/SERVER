#pragma once
#include "hwmodule.h"

///Класс описывающий ошибки ИС4
class IS4_Err : public std::exception
{
public:

	IS4_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};


///Класс устройств ИС4
class IS4ModuleDevice : public HWDevice
{
public:
	IS4ModuleDevice(ViRsrc _addr);
	~IS4ModuleDevice();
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
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
	void prepare_for_r(int predel = 3/*1кОм*/);
	void prepare_for_r_is();
	void stop_process();
	double get_value();
	bool wait_ready(int _periods = 10);
private:
	ViRsrc addr;
	///Связь с модулем
	friend class IS4Module;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

class IS4Module : public Dereferencer<IS4ModuleDevice>
{
private:
	IS4Module();
	friend struct Loki::CreateUsingNew<IS4Module>;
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
		return "ИС4";
	}
};
SINGLETON_DEF(IS4Module);

