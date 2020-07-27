#pragma once
#include "hwmodule.h"
#include <QTimer>

/**
*	\class MN3_Err
*	\brief Класс описывающий ошибки МН3И
*/
class MN3_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MN3_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MN3_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class MN3ModuleDevice
*	\brief Класс устройств МН3И
*/
class MN3ModuleDevice : public QObject, public HWMezonine
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MN3ModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MN3ModuleDevice(ViRsrc _addr) : HWMezonine(_addr)
	{
		init();
	}
	///Деструктор класса MN3ModuleDevice
	~MN3ModuleDevice()
	{
		//deinit();
	}
	/**
	*	\brief Инициализация устройства
	*	\detail Инициализация и деинициализация производятся при тестах ЦБК через ТПО ВК, 
	*	т.к. носители мезонинов не поддерживают одновременные сеансы
	*/
	void init();
	///Сброс
	void reset();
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
	///Запуск измерений
	void start_measuring();
	///Останов измерений
	void stop_measuring();
	/**
	*	\brief Установка признака успешного приема данных
	*	\param _flag - флаг
	*/
	void set_received_flag(bool _flag)
	{
		received_flag = _flag;
	}
	/**
	*	\brief Получение признака успешного приема данных
	*	\return Признак успешного приема данных
	*/
	bool get_received_flag()
	{
		return received_flag;
	}
	/**
	*	\brief Получение признака истекшего времени
	*	\return Признак таймаута
	*/
	bool get_time_ended()
	{
		return time_ended;
	}
	///Получение массива измеренных токов
	void get_currents(QVariantList& currents);
public slots:
	///Обработчик срабатывания таймера таймаута
	void timer_timeout();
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
	///Размер кадра
	ViUInt16 frame_width;
	///Массив данных для приема
	boost::shared_array<ViReal64> received_data;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Число периодов для интегрирования
	static const int sample_count = 500000;
	///Признак успешного приема данных
	bool received_flag;
	///Признак таймаута
	bool time_ended;
	friend class MN3Module;
	///Таймер таймаута
	QTimer timeout_timer;
};

/**
*	\class MN3Module
*	\brief Класс модуля устройств МН3И
*/
class MN3Module : public Dereferencer<MN3ModuleDevice>
{
private:
	///Конструктор класса MN3Module
	MN3Module();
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
	*	\brief Код модели из драйвера
	*	\return Код модели
	*/
	static int getModelCode();
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix() {return "МН3И";}
	///Обновление списка устройств
	void RenewDevices();
	static MN3Module& Instance()
	{
		static MN3Module inst;
		return inst;
	}
	MN3Module(MN3Module const&) = delete;
	MN3Module& operator= (MN3Module const&) = delete;
private:
	friend class MBASEModule;
};
