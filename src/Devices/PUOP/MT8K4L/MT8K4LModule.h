#pragma once
#include "hwmodule.h"

/**
*	\class MT8K4L_Err
*	\brief Класс описывающий ошибки МТ8-4л
*/
class MT8K4L_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MT8K4L_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MT8K4L_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class MT8K4LModuleDevice
*	\brief Класс устройств МТ8-4л
*/
class MT8K4LModuleDevice : public HWMezonine
{
public:
	/**
	*	\brief Конструктор класса MT8K4LModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MT8K4LModuleDevice(ViRsrc _addr) : HWMezonine(_addr)
	{
		init();
	}
	///Деструктор класса MT8K4LModuleDevice
	~MT8K4LModuleDevice()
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
	*	\brief Запуск однократного измерения и получение его результатов
	*	\return Результат измерения
	*/
	ViReal64* GetData();
	void reset_settings();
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

	friend class MT8K4LModule;
};

/**
*	\class MT8K4LModule
*	\brief Класс модуля устройств МТ8-4л
*/
class MT8K4LModule : public Dereferencer<MT8K4LModuleDevice>
{
private:
	///Конструктор класса MT8K4LModule
	MT8K4LModule();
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
	static QString getNamePrefix() {return "МТ8-4Л";}
	static MT8K4LModule& Instance()
	{
		static MT8K4LModule inst;
		return inst;
	}
	MT8K4LModule(MT8K4LModule const&) = delete;
	MT8K4LModule& operator= (MT8K4LModule const&) = delete;
private:
	friend class MBASEModule;

};
