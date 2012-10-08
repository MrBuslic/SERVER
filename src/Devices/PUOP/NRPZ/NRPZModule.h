#pragma once
#include "hwmodule.h"

///Класс описывающий ошибки NRP-Z
class NRPZ_Err : public std::exception
{
public:

	NRPZ_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};


///Класс устройств NRP-Z
class NRPZModuleDevice : public HWDevice
{
public:
	NRPZModuleDevice(ViRsrc _addr);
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
	///Функция запуска и получения результата измерения мощности
	double get_power();
private:
	///Связь с модулем
	friend class NRPZModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

class NRPZModule : public Dereferencer<NRPZModuleDevice>
{
private:
	NRPZModule();
	friend struct Loki::CreateUsingNew<NRPZModule>;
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
		return "NRP-Z";
	}
};
SINGLETON_DEF(NRPZModule);

