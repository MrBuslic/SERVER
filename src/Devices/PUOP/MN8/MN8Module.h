#pragma once
#include "hwmodule.h"
#include <QTimer>
#ifndef MBK02_SERVER
#include "TMDBController.hpp"
#endif
/**
*	\class MN8_Err
*	\brief Класс описывающий ошибки МН8И
*/
class MN8_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MN8_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MN8_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class AI_Err
*	\brief Класс описывающий ошибки при проверке АИ
*/
class AI_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса AI_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	AI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class MN8ModuleDevice
*	\brief Класс устройств МН8И
*/
class MN8ModuleDevice : public QObject, public HWMezonine
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса MN8ModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MN8ModuleDevice(ViRsrc _addr) : HWMezonine(_addr), voltage_level(22)
	{
		init();
		connect(&timeout_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
	}
	///Деструктор класса MN8ModuleDevice
	~MN8ModuleDevice()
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
	*	\brief Сброс устройства
	*	\param one_period - признак настройки на один период
	*/
	void reset(int seconds);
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
	*	\brief Запуск измерений
	*	\param one_period - признак настройки на один период
	*/	
	void start_measuring(int seconds = 3);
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
	/**
	*	\brief Проверка АИ
	*	\param plus_chan - массив плюсовых шин
	*	\param minus_chan - массив минусовых шин
	*	\return Признак успешности проверки
	*/
	bool check_data(QList<int>& plus_chan, QList<int>& minus_chan);
	/**
	*	\brief Однократное измерение
	*	\return Значение напряжения
	*/
	double get_chan_val(int ch_num);

	boost::shared_array<ViReal64> get_chan_val();
	/**
	*	\brief Получение списка ошибок
	*	\return Список ошибок
	*/
	QStringList get_err_list()
	{
		return err_list;
	}
	/**
	*	\brief Установка нижнего уровня лог. 1
	*/
	void set_voltage_level(int _level)
	{
		voltage_level = _level;
	}
	double get_u_minus()
	{
		return average_u_minus;
	}
	double get_u_plus()
	{
		return average_u_plus;
	}

	double get_t()
	{
		return last_t;
	}
	QMutex mn8_mutex;
	boost::shared_array<ViReal64> get_new_data();
	///Число периодов для исследования
	int sample_count;

	bool running;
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

	///Нижний уровень лог. 1
	int voltage_level;
	///Минимальный интервал импульса
	static const int interval_min = 30;// 150мс , т.к. 1 дискрет - 5мс
	///Максимальный интервал импульса
	static const int interval_max = 50;// 250мс , т.к. 1 дискрет - 5мс
	///Максимальный интервал между импульсами на разноименных шинах
	static const int chan_interval = 2;// 10мс , т.к. 1 дискрет - 5мс
	///Признак успешного приема данных
	bool received_flag;
	///Признак таймаута
	bool time_ended;
	friend class MN8Module;
	///Таймер таймаута
	QTimer timeout_timer;
	///Список ошибок
	QStringList err_list;
	double average_u_minus;
	double average_u_plus;
	double last_t;

};

#ifndef MBK02_SERVER
class MN8Thread : public QThread
{
	Q_OBJECT
public:
	MN8Thread(MN8ModuleDevice* _dev);
	void run();
	void stop() { work = false; }
	void set_leak_voltage(double _leak_voltage) { leak_voltage = _leak_voltage; }
public slots:
	void set_logging(bool _logging);

private:
	MN8ModuleDevice* mn8_dev;
	bool work;
	double leak_voltage;
	bool logging;
	int ignor_next_pack;
	QMutex logging_mtx;
signals:
	void u_utechki_fail(double v);
	void u_utechki_current(double v, double u_et);
	void u_utechki_current_db(std::vector<MsgFromTMDB>& msg_list);
};
#endif

/**
*	\class MN8Module
*	\brief Класс модуля устройств МН8И
*/
class MN8Module : public Dereferencer<MN8ModuleDevice>
{
protected:
	///Конструктор класса MN8Module
	MN8Module();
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
	static QString getNamePrefix() {return "МН8И";}

	static MN8Module& Instance()
	{
		static MN8Module inst;
		return inst;
	}
	MN8Module(MN8Module const&) = delete;
	MN8Module& operator= (MN8Module const&) = delete;

private:
	friend class MBASEModule;
};
