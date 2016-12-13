#pragma once
#include "hwmodule.h"

#pragma warning (push, 0)
#include <QTcpSocket>
#include <QObject>
#pragma warning (pop)

/**
*	\class PS_Err
*	\brief Класс описывающий ошибки источники питания
*/
class PS_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса PS_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	PS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class PSModuleDevice
*	\brief Класс устройств источников питания
*/
class PSModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса OLSModuleDevice
	*	\param _add_str - добавочная строка при выдаче команд (Agilent требует передачи номера канала)
	*	\param _addr - IP адрес устройства
	*	\param _port - порт команд на устройстве
	*/
	PSModuleDevice(char * _add_str, QString _addr, int _port);
	///Включение
	virtual void PS_ON();
	///Выключение
	virtual void PS_OFF();
	virtual void PS_SLEW(double _slew);
	virtual void PS_SENSE(bool _sense);
	virtual void PS_SET_POMEH(double _volt, double topstar, int freq);
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	/**
	*	\brief Установка напряжения
	*	\param _volt - требуемое напряжение
	*/
	virtual void PS_SET_VOLT(double _volt);
	/**
	*	\brief Установка силы тока
	*	\param _curr - требуемая сила тока
	*/
	virtual void PS_SET_CURR(double _curr);
	/**
	*	\brief Измерение напряжения
	*	\return Измеренное напряжение
	*/
	virtual double PS_GET_VOLT();
	/**
	*	\brief Измерение силы тока
	*	\return Измеренная сила тока
	*/
	virtual double PS_GET_CURR();
	/**
	*	\brief Запрос состояния источника
	*	\retun true, если источник включен
	*/
	virtual bool PS_IS_ON();
	/**
	*	\brief Самотестирование
	*	\return true, если тест прошел успешно 
	*/
	virtual bool selfTest();
	/**
	*	\brief Получение указателя на сокет связи с устройством
	*	\returт Указателя на сокет связи с устройством
	*/

	


	QTcpSocket* getSocket()
	{
		return &ps_socket;
	}
#ifdef TEST_ENV
	static bool ps_is_on_res;
	static double ps_get_volt_res;
	static double ps_get_curr_res;
	static bool selftest_res;
#endif
private:
	///Сокет связи с устройством
	QTcpSocket ps_socket;
	///Добавочная строка при выдаче команд (Agilent требует передачи номера канала)
	QString add_str;
	///IP адрес устройства
	QString addr;
	///Порт команд на устройстве
	int port;

};

/**
*	\class SorensenDevice
*	\brief Класс устройств Sorensen
*/
class SorensenDevice : public PSModuleDevice
{
public:
	/**
	*	\brief Конструктор класса SorensenDevice
	*	\param _addr - добавочная строка при выдаче команд (Agilent требует передачи номера канала)
	*/
	SorensenDevice(char * _addr);
};

/**
*	\class AgilentDevice
*	\brief Класс устройств Agilent
*/
class AgilentDevice : public PSModuleDevice
{
public:
	/**
	*	\brief Конструктор класса AgilentDevice
	*	\param _addr - добавочная строка при выдаче команд (Agilent требует передачи номера канала)
	*/
	AgilentDevice(char * _addr);
};


/**
*	\class PSModule
*	\brief Класс модуля источников
*/
class PSModule : public Dereferencer<PSModuleDevice>
{
private:
	///Конструктор класса PSModule
	PSModule();
	friend struct Loki::CreateUsingNew<PSModule>;
public:
	///Включение
	void PS_ON()
	{
		return (**this)->PS_ON();
	}
	///Выключение
	void PS_OFF()
	{
		return (**this)->PS_OFF();
	}

	void PS_SLEW(double _slew)
	{
		(**this)->PS_SLEW(_slew);
	}
	void PS_SENSE(bool _sense)
	{
		(**this)->PS_SENSE(_sense);
	}

	/**
	*	\brief Установка напряжения
	*	\param _volt - требуемое напряжение
	*/
	void PS_SET_VOLT(double _volt)
	{
		return (**this)->PS_SET_VOLT(_volt);
	}
	/**
	*	\brief Установка силы тока
	*	\param _curr - требуемая сила тока
	*/
	void PS_SET_CURR(double _curr)
	{
		return (**this)->PS_SET_CURR(_curr);
	}
	/**
	*	\brief Измерение напряжения
	*	\return Измеренное напряжение
	*/
	double PS_GET_VOLT()
	{
		return (**this)->PS_GET_VOLT();
	}
	/**
	*	\brief Измерение силы тока
	*	\return Измеренная сила тока
	*/
	double PS_GET_CURR()
	{
		return (**this)->PS_GET_CURR();
	}
	/**
	*	\brief Запрос состояния источника
	*	\retun true, если источник включен
	*/
	bool PS_IS_ON()
	{
		return (**this)->PS_IS_ON();
	}
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
	*/
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/



	static QString getNamePrefix()
	{
		return "ИП";
	}
	///IP адрес Sorensen-а
	static QString ps_addr;
	///Номер Sorensen-а на виртуальной шине
	static int ps_num;
	///Порт Sorensen-а
	static int ps_port;
	///IP адрес Agilent-а
	static QString ag_addr;
	///Порт Agilent-а
	static int ag_port;
	//N7605 adres
	static QString ag05_addr;
	///Порт N7605
	static int ag05_port;
};


SINGLETON_DEF(PSModule);