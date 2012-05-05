#pragma once
#include "hwmodule.h"

///Класс описывающий ошибки коммутатора RF SWITCH
class RFSW_Err : public std::exception
{
public:

	RFSW_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

///Класс устройств ФОИ
class RFSWModuleDevice : public HWDevice
{
public:
	RFSWModuleDevice(ViRsrc _addr);
	~RFSWModuleDevice();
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

private:
	ViRsrc addr;
	///Указатель на сеанс устройства
	ViSession handler;
	///Связь с модулем
	friend class RFSWModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

class RFSWModule : public Dereferencer<RFSWModuleDevice>
{
private:
	RFSWModule();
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
	friend struct Loki::CreateUsingNew<RFSWModule>;
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "RFSW";
	}
	/**
	* \brief Соединение каналов
	* \param chan - Номер входа(канала). Возможные значения: от 1 до 6 - номер входа; 0 - одновременное переключение всех входов.
	* \param output - Номер выхода. Возможные значения: от 1 до 4 - номер выхода.
	*/
	void switchPort(int chan, int output);
};
SINGLETON_DEF(RFSWModule);

