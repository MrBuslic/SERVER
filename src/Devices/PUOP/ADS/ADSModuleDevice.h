#pragma once
#include "hwmodule.h"
#include <QApplication>
#include <QThread>
#include <QTimer>
#include "kiak_table.h"

/**
*	\class ADS_Err
*	\brief Класс описывающий ошибки АДС-128
*/
class ADS_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса ADS_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	ADS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

///Тип данных для кадра АДС
typedef boost::shared_array<WORD> ADS_FRAME;
///Тип данных для суммированного кадр
typedef boost::shared_array<BYTE> ADS_SHORT_FRAME;
///Вектор кадров для записи
typedef QList<ADS_FRAME> ADS_VECT;

enum MEAS_TYPE
{
	ABOVE = 0,
	BETWEEN = 1,
	BELOW = 3,
	STUB = 4
};

struct Meas
{
	Meas() : begin_ind(-1), end_ind(-1) {}
	Meas(int _begin_ind, int _end_ind) : begin_ind(_begin_ind), end_ind(_end_ind){}
	int begin_ind;
	int end_ind;
};

typedef QList<Meas> PyroImpulses;

struct PyroChannel
{
	PyroChannel() : cur_state(STUB) {}
	MEAS_TYPE cur_state;
	QMap<MEAS_TYPE, PyroImpulses> pyro_impulses;
};

typedef QList<PyroChannel> PyroChannels;

/*!
* /class ADSReader
* /brief Чтение АДС-128
* Класс для чтения информации с АДС-128 в отдельном потоке
*/
class ADSReader : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса ADSReader
	*	\param _vect - вектор данных
	*	\param _handler - сеанс с устройством
	*/
	ADSReader(ADS_VECT* _vect, ViSession _handler) : ads_vect(_vect), user_halted(false), error_flag(false), handler(_handler) {}
	///Запуск чтения
	void run();
	///Останов
	void stop();
	///Получение признака ошибки во время чтения
	bool get_err_flag()
	{
		return error_flag;
	}
	///Получение текста ошибки
	QString get_err_msg()
	{
		return err_msg;
	}
private:
	///Прервано пользователем
	bool user_halted;
	///Флаг регистрации ошибки в процессе 
	bool error_flag;
	///Текст ошибки
	QString err_msg;
	///Сеанс связи с утсройством
	ViSession handler;
	///Вектор для сохранения данных
	ADS_VECT* ads_vect;
};

/**
*	\class ADSModuleDevice
*	\brief Класс устройств АДС-128
*/
class ADSModuleDevice : public QObject, public HWDevice
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса ADSModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	ADSModuleDevice(ViRsrc _addr);
	///Деструктор класса ADSModuleDevice
	~ADSModuleDevice();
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
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
	*/
	bool selfTest(QString& err_msg);
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	///Установка логических уровней для группы каналов
	void conf_analog(int group, double u_0, double u_1);
	///Установка логических уровней для нескольких групп, указанных в маске
	void conf_analog_mask(unsigned int mask, double u_0, double u_1);
	///Получение признака изменения (получения) информации
	bool get_data_changed();
	void start_measuring();
	void stop_measuring();
	///Чтение данных в течение 1с
	void get_data();
	///Проверка соответствия измененных каналов эталону
	bool check_data(INT_VECT chans);
	void print_channels();
	void read_data_pyro();
	bool check_shortcuts();
	bool check_data_pyro(INT_VECT chans);
	
	///Немедленный опрос каналов
	bool check_vect_imm(INT_VECT chans);
	/**
	*	\brief Получение сеанса связи с устройством
	*	\return Сеанс связи
	*/
	ViSession get_handler()
	{
		return handler;
	}
	///Получение списка ошибок, возникших при анализе сигналов АДС
	QStringList get_err_list()
	{
		return err_list;
	}
	void startNPKControl();
	void stopNPKControl();
	bool is_running();
public slots:
	///Обработка срабатывания таймера
	void timer_timeout();
private:
	/**
	*	\brief Проверка на установившийся сигнал
	*	\param chan - данные для проверки
	*	\param i - номер канала для проверки
	*	\return true, если сигнал установлен (оба бита, соответствующие каналу, имеют одинаковое значение), иначе - false
	*/
	bool equal(WORD chan, int i);
	/**
	*	\brief Проверка на изменение значения, по сравнению с 0-м кадром
	*	\param chan1 - данные для проверки
	*	\param chan2 - данные для проверки
	*	\param i - номер канала для проверки
	*	\return true, если данные для выбранного канала совпадают, иначе - false
	*/
	bool equal(WORD chan1, WORD chan2, int i);
	///Флаг срабатывания таймера
	bool time_ended;
	///Таймер таймаута
	QTimer timeout_timer;
	///Статус последней операции с устройством
	ViStatus stat;
	///Связь с модулем
	friend class ADSModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Число слов в посылке
	static const int word_count = 16;
	static const int pyro_ads_start_group = 12;
	static const int pyro_ads_start_chan = pyro_ads_start_group*8;
	///Сумированные данные
	ADS_SHORT_FRAME ads_data;
	///Считанные данные
	ADS_VECT ads_vect;
	///Считывающий поток
	ADSReader* ads_reader;
	///Список ошибок, возникших при анализе данных
	QStringList err_list;
	///НПК включено/выключено
	bool NPKflag;
	PyroChannels pyro_channels;
};
