#pragma once
#include "hwmodule.h"

///Класс описывающий ошибки коммутатора RF SWITCH
class RFSW_Err : public std::exception
{
public:

	RFSW_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

/**
*	\class MFSKModuleDevice
*	\brief Класс устройств МФСК24
*/
class RFSWModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса RFSWModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	RFSWModuleDevice(ViRsrc _addr);
	///Деструктор класса RFSWModuleDevice
	~RFSWModuleDevice();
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
private:
	///Связь с модулем
	friend class RFSWModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};


/**
*	\class RFSWModule
*	\brief Класс модуля устройств RFSW
*/
class RFSWModule : public Dereferencer<RFSWModuleDevice>
{
private:
	///Конструктор класса RFSWModule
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
		return "RFSW";
	}
	/**
	* \brief Соединение каналов
	* \param chan - Номер входа(канала). Возможные значения: от 1 до 6 - номер входа; 0 - одновременное переключение всех входов.
	* \param output - Номер выхода. Возможные значения: от 1 до 4 - номер выхода.
	*/
	void switchPort(int chan, int output);
	static RFSWModule& Instance()
	{
		static RFSWModule inst;
		return inst;
	}
	RFSWModule(RFSWModule const&) = delete;
	RFSWModule& operator= (RFSWModule const&) = delete;
};
