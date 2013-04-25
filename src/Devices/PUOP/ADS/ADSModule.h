#pragma once
#include "hwmodule.h"
#include <QApplication>
#include <QThread>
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
	///Чтение данных в течение 1с
	void get_data();
	///Проверка соответствия измененных каналов эталону
	bool check_data(INT_VECT chans);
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

public slots:
	///Обработка срабатывания таймера
	void timer_timeout()
	{
		time_ended = true;
	}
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
	///Статус последней операции с устройством
	ViStatus stat;
	///Связь с модулем
	friend class ADSModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Число слов в посылке
	static const int word_count = 16;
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
};

/**
*	\class ADSModule
*	\brief Класс модуля устройств АДС
*/
class ADSModule : public QObject,  public Dereferencer<ADSModuleDevice>
{
	Q_OBJECT
private:
	///Конструктор класса ADSModule
	ADSModule();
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
	friend struct Loki::CreateUsingNew<ADSModule>;
	///Список зависимых устройств
	QMap<int,boost::shared_ptr<ADSModuleDevice> > dev_map;
	///Маска плюсовых каналов АДС1
	static const unsigned int ads1_plus_mask = 0xD3;//1,2,5(7,8) каналы
	///Маска минусовых каналов АДС1
	static const unsigned int ads1_minus_mask = 0x2C;//3,4,6 каналы
	///Маска плюсовых каналов АДС2
	static const unsigned int ads2_plus_mask = 0x00;
	///Маска минусовых каналов АДС2
	static const unsigned int ads2_minus_mask = 0xFF;//1,3,4,5,6(2,7,8) каналы
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices();
	///Установка связи между именем устройства и его номером
	void set_dev_num(int i, boost::shared_ptr<HWDevice> _dev);
	///Переключение на устройство с соответствующим номером
	boost::shared_ptr<ADSModuleDevice> switch_to_device(int num);
	///Установка логических уровней
	bool set_levels(double u0_plus, double u1_plus, double u0_minus, double u1_minus);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "АДС128";
	}
	void emitAIchanged()
	{
		emit AIchanged();
	}
signals:
	void AIchanged();
};
SINGLETON_DEF(ADSModule);

