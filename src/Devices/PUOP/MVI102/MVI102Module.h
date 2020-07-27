#pragma once
#include "hwmodule.h"
#include "MBASEModule.h"

/**
*	\class Atten_Err
*	\brief Класс описывающий ошибки Аттенюатора
*/
class MVI102_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MVI102_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MVI102_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class MVI102ModuleDevice
*	\brief Класс устройств МВИ102
*/
class MVI102ModuleDevice : public HWMezonine
{
public:
	/**
	*	\brief Конструктор класса AttenModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MVI102ModuleDevice(ViRsrc _addr) : HWMezonine(_addr), bkupi_att(0.0), rius_att(0.0)
	{
		init();
	}
	///Деструктор класса AttenModuleDevice
	~MVI102ModuleDevice()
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
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code);
	void switch_bkupi(int vh1, int at);
	void switch_rius(int vh1, int at);
	void set_att_bkupi(double _att);
	void set_att_rius(double _att);
	void set_range_bkupi(double _low, double _high);
	void set_range_rius(double _low, double _high);
	void get_power_bkupi(double& _pow);
	void get_power_rius(double& _pow);
private:
	///Статус последней операции с драйвером
	ViStatus stat;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	double bkupi_att;
	double rius_att;

	friend class MVI102Module;
};

/**
*	\class MVI102Module
*	\brief Класс модуля устройств МВИ102
*/
class MVI102Module : public Dereferencer<MVI102ModuleDevice>
{
private:
	///Конструктор класса MVI102Module
	MVI102Module();

	friend class MBASEModule;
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
	static QString getNamePrefix() {return "МВИ102";}
	static MVI102Module& Instance()
	{
		static MVI102Module inst;
		return inst;
	}
	MVI102Module(MVI102Module const&) = delete;
	MVI102Module& operator= (MVI102Module const&) = delete;
};
