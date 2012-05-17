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

typedef boost::shared_array<WORD> ADS_FRAME;
typedef boost::shared_array<BYTE> ADS_SHORT_FRAME;
typedef QList<ADS_FRAME> ADS_VECT;

class ADSReader : public QThread
{
	Q_OBJECT
public:
	ADSReader(ADS_VECT* _vect, ViSession _handler) : ads_vect(_vect), user_halted(false), error_flag(false), handler(_handler) {}
	void run();
	void stop();
	bool get_err_flag()
	{
		return error_flag;
	}
	QString get_err_msg()
	{
		return err_msg;
	}
private:
	bool user_halted;
	bool error_flag;
	QString err_msg;
	ViSession handler;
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
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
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
	bool equal(BYTE chan, int i);
	bool equal(BYTE chan1, BYTE chan2, int i);
	ViRsrc addr;
	bool time_ended;
	ViStatus stat;
	///Указатель на сеанс устройства
	ViSession handler;
	///Связь с модулем
	friend class ADSModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	static const int word_count = 16;
	ADS_SHORT_FRAME ads_data;
	ADS_VECT ads_vect;
	ADSReader* ads_reader;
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
	QMap<int,QString> dev_map;
	QMap<int,ViSession> handler_map;
	static const unsigned int ads1_plus_mask = 0x13;//1,2,5 каналы
	static const unsigned int ads1_minus_mask = 0x2C;//3,4,6 каналы
	static const unsigned int ads2_plus_mask = 0x00;
	static const unsigned int ads2_minus_mask = 0x3D;//1,3,4,5,6 каналы
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Установка связи между именем устройства и его номером
	void set_dev_num(int i, QString dev_name);
	///Переключение на устройство с соответствующим номером
	void switch_to_device(int num);
	///Переключение на устройство с соответствующим handler-ом
	void switch_to_device_handler(ViSession hndl);
	///Установка логических уровней
	bool set_levels(double u0_plus, double u1_plus, double u0_minus, double u1_minus);
	static QString getNamePrefix()
	{
		return "АДС128";
	}
};
SINGLETON_DEF(ADSModule);

