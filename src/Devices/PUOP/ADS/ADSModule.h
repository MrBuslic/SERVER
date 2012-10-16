#pragma once
#include "hwmodule.h"
#include <QApplication>
#include <QThread>
#include "kiak_table.h"

///Класс описывающий ошибки АДС-128
class ADS_Err : public std::exception
{
public:

	ADS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

///Кадр АДС
typedef boost::shared_array<WORD> ADS_FRAME;
///Суммированный кадр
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

///Класс устройств АДС-128
class ADSModuleDevice : public QObject, public HWDevice
{
	Q_OBJECT
public:
	ADSModuleDevice(ViRsrc _addr);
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
	///Самотестирование
	bool selfTest(QString& err_msg);
	///установка логических уровней для группы каналов
	void conf_analog(int group, double u_0, double u_1);
	///установка логических уровней для нескольких групп, указанных в маске
	void conf_analog_mask(unsigned int mask, double u_0, double u_1);
	///получение признака изменения (получения) информации
	bool get_data_changed();
	void start_measuring();
	///чтение данных в течение 1с
	void get_data();
	///прверка соответствия измененных каналов эталону
	bool check_data(INT_VECT chans);
	///немедленный опрос каналов
	bool check_vect_imm(INT_VECT chans);
	ViSession get_handler()
	{
		return handler;
	}
	///Получение списка ошибок, возникших при анализе сигналов АДС
	QStringList get_err_list()
	{
		return err_list;
	}
public slots:
	void timer_timeout()
	{
		time_ended = true;
	}
private:
	///проверка на установившийся сигнал (при этом оба бита имеют одинаковое значение)
	bool equal(WORD chan, int i);
	///проверка на изменение значения, по сравнению с 0-м кадром
	bool equal(WORD chan1, WORD chan2, int i);
	bool time_ended;
	ViStatus stat;
	///Связь с модулем
	friend class ADSModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	static const int word_count = 16;
	ADS_SHORT_FRAME ads_data;
	ADS_VECT ads_vect;
	ADSReader* ads_reader;
	///список ошибок, возникших при анализе данных
	QStringList err_list;
};

class ADSModule : public Dereferencer<ADSModuleDevice>
{
private:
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
	QMap<int,boost::shared_ptr<ADSModuleDevice> > dev_map;
	static const unsigned int ads1_plus_mask = 0xD3;//1,2,5(7,8) каналы
	static const unsigned int ads1_minus_mask = 0x2C;//3,4,6 каналы
	static const unsigned int ads2_plus_mask = 0x00;
	static const unsigned int ads2_minus_mask = 0xFF;//1,3,4,5,6(2,7,8) каналы
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	void RenewDevices();
	///Установка связи между именем устройства и его номером
	void set_dev_num(int i, boost::shared_ptr<HWDevice> _dev);
	///Переключение на устройство с соответствующим номером
	boost::shared_ptr<ADSModuleDevice> switch_to_device(int num);
	///Установка логических уровней
	bool set_levels(double u0_plus, double u1_plus, double u0_minus, double u1_minus);
	static QString getNamePrefix()
	{
		return "АДС128";
	}
};
SINGLETON_DEF(ADSModule);

