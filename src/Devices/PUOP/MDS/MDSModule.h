#pragma once
#include "hwmodule.h"

/*!
* \brief
* Класс исключений, генерируемых МДС
* 
*/
class MDS_Err : public std::exception
{
public:
	/*!
	 * \brief
	 * Конструктор исключения
	 * 
	 * \param msg
	 * Описание возникшей ошибки
	 * 
	 * \param err_code
	 * Код ошибки, возвращённый драйвером
	 * 
	 */
	MDS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

/**
*	\class MDSModuleDevice
*	\brief Класс устройств МДС32
*/
class MDSModuleDevice : public HWMezonine
{
public:
	/**
	*	\brief Конструктор класса MDSModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MDSModuleDevice(ViRsrc _addr) : HWMezonine(_addr)
	{
		init();
	}
	///Деструктор класса MDSModuleDevice
	~MDSModuleDevice()
	{
		//deinit();
	}
	/**
	*	\brief Инициализация устройства
	*	\detail Инициализация и деинициализация производятся при тестах ЦБК через ТПО ВК, 
	*	т.к. носители мезонинов не поддерживают одновременные сеансы
	*/
	void init();
	/**
	*	\brief Деинициализация устройства
	*	\detail Инициализация и деинициализация производятся при тестах ЦБК через ТПО ВК, 
	*	т.к. носители мезонинов не поддерживают одновременные сеансы
	*/
	void deinit();
	/**
	*	\brief Установка связи с носителем
	*	\param handle - сеанс связи с носителем
	*	\param _base_name - имя носителя
	*/
	void set_host(ViSession handle, QString _base_name);
	/**
	*	\brief Получение телеметрии
	*	\param mask - маска каналов МДС для получения значения
	*	\return Полученная телеметрия
	*/
	unsigned int GetTelemetry(const unsigned int mask = 0xFFFFFFFF);
private:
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
	///Размер строки для самотестирования
	static const int max_buf_size = 256;

	friend class MDSModule;
#ifdef TEST_ENV
public:
	static int telemetry_test;
#endif
};

/**
*	\class MDSModule
*	\brief Класс модуля устройств МДС32
*/
class MDSModule : public Dereferencer<MDSModuleDevice>
{
private:
	///Конструктор класса MDSModule
	MDSModule();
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
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
	*/
	bool selfTest(const QString& device);
	/**
	*	\brief Получение телеметрии ЦБК
	*	\return Телеметрия ЦБК
	*/
	bool checkCBKtelemetry();
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Код модели из драйвера
	*	\return Код модели
	*/
	static int getModelCode();
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix() {return "МДС32";}
	static MDSModule& Instance()
	{
		static MDSModule inst;
		return inst;
	}
	MDSModule(MDSModule const&) = delete;
	MDSModule& operator= (MDSModule const&) = delete;
private:
	friend class MBASEModule;

};
