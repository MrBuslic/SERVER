#pragma once

#include <QString>
#include <QSerialPort>
#include "HWModule.h"

/**
*	\class PSH_Err
*	\brief Класс, описывающий ошибки источники питания
*/
class PSH_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса PSH_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	PSH_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class PSH3620ModuleDevice
*	\brief Класс устройств источников питания
*/
class  PSH3620ModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса PSH3620ModuleDevice
	*	\param addr - имя COM-порта
	*/
	PSH3620ModuleDevice(char* addr);
	///Иницилизация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	/**
	*	\brief Установка силы тока
	*	\param current - требуемая сила тока
	*/
	virtual void SetCurrent(double current);
	/**
	*	\brief Получение текущей установленной силы тока
	*	\return Текущая установленная сила тока
	*/
	virtual double GetCurrent();
	/**
	*	\brief Установка напряжения
	*	\param volt - требуемое напряжение
	*/
	virtual void SetVoltage(double volt);
	/**
	*	\brief Получение текущего установленного напряжения
	*	\return Текущее установленное напряжение
	*/
	virtual double GetVoltage();
	/**
	*	\brief Включение/выключение подачи напряжения
	*	\param state - true - включить, false - выключить
	*/
	virtual void SetOutput(bool state);
	/**
	*	\brief Запрос текушего сотояния источника 
	*	\return 1, если включен
	*/
	virtual double IsOutput();
	/**
	*	\brief Измерение силы тока
	*	\return Измеренная сила тока
	*/
	virtual double MeasureCurrent();
	/**
	*	\brief Измерение напряжения
	*	\return Измереннное напряжение
	*/
	virtual double MeasureVoltage();
	/**
	*	\brief Самотестирование
	*	\return true, если тест прошел успешно
	*/
	virtual bool SelfTest();

private:
	QMutex sp_mut;
	///COM-порт
	QSerialPort* sPort;
	///Ошибки, возникающие в ходе работы
	int err;
	///Проверка соединения
	void EnsureConnection();
	/**
	*	\brief Чтение данных с устройства
	*	\return Данные, считанные из буфера устройства
	*/
	double ReadData();
	///Имя COM-порта
	QString port_name;
	///Поиск COM-порта, к которму подключен источник питания
	void search_com_port();
};

class PSH3620Module : public Dereferencer<PSH3620ModuleDevice>
{
private:
	PSH3620Module();
	friend struct Loki::CreateUsingNew<PSH3620Module>;
public:
	/**
	*	\brief Установка силы тока
	*	\param current - требуемая сила тока
	*/
	void SetCurrent(double current)
	{
		return (**this)->SetCurrent(current);
	}
	/**
	*	\brief Получение текущей установленной силы тока
	*	\return Текущая установленная сила тока
	*/
	double GetCurrent()
	{
		return (**this)->GetCurrent();
	}
	/**
	*	\brief Установка напряжения
	*	\param volt - требуемое напряжение
	*/
	void SetVoltage(double volt)
	{
		return (**this)->SetVoltage(volt);
	}
	/**
	*	\brief Получение текущего установленного напряжения
	*	\return Текущее установленное напряжение
	*/
	double GetVoltage()
	{
		return (**this)->GetVoltage();
	}
	/**
	*	\brief Включение/выключение подачи напряжения
	*	\param state - true - включить, false - выключить
	*/
	void SetOutput(bool state)
	{
		return (**this)->SetOutput(state);
	}
	/**
	*	\brief Запрос текушего сотояния источника
	*	\return 1, если включен
	*/
	double IsOutput()
	{
		return (**this)->IsOutput();
	}
	/**
	*	\brief Измерение силы тока
	*	\return Измеренная сила тока
	*/
	double MeasureCurrent()
	{
		return (**this)->MeasureCurrent();
	}
	/**
	*	\brief Измерение напряжения
	*	\return Измереннное напряжение
	*/
	double MeasureVoltage()
	{
		return (**this)->MeasureVoltage();
	}
	/**
	*	\brief Самотестирование
	*	\return true, если тест прошел успешно
	*/
	///Обновление списка устройств
	void RenewDevices(){}
	/**
	*	\brief Самотестирование
	*	\param device - имя устройства
	*	\return  true, если тест прошел успешно
	*/
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "ИП PSH-3620";
	}
};

SINGLETON_DEF(PSH3620Module);