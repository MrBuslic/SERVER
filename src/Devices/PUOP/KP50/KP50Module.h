#pragma once

#include "KP50Device.h"

/**
*	\class I_Comp
*	\brief Класс для сравнения токов
*/
class I_Comp
{
public:
	/**
	*	\brief Конструктор класса I_Comp
	*	\param dev - указатель на устройство КП100-30
	*/
	I_Comp(KP50ModuleDevice* dev) : intf(dev){};
	/**
	*	\brief Проверка токов
	*	\param start - канал для проверки
	*	\return Признак успешности проверки
	*/
	bool check(KP50_CHANNELS start)
	{
		return intf->get_i(start) >= 0.05;
	}
private:
	///Указатель на устройство КП100-30
	KP50ModuleDevice* intf;

};

class I_Status
{
public:
	QString status(KP50_CHANNELS  start, bool f)
	{
		return QString("Канал %1 - состояние %2").arg((int)start).arg((f ? "запитан" : "не запитан"));
	}
};
class UI_Comp
{
	typedef double (KP50ModuleDevice::*get_U)(KP50_CHANNELS);
public:
	UI_Comp(KP50ModuleDevice* dev, double min, double max, get_U func) : intf(dev), get_u_(func), MAX(max), MIN(min) {};

	bool check(KP50_CHANNELS start)
	{
		double v = (intf->*get_u_)(start);
		return  v > MAX || v < MIN;
	}
private:
	KP50ModuleDevice* intf;
	get_U get_u_;
	double MAX;
	double MIN;

};

class UI_Status
{
public:
	QString status(KP50_CHANNELS  start, bool f)
	{
		return QString("Напряжение на канале %1 %2 за установленные пределы.").arg((int)start).arg(f ?  "выходит" : "не выходит");
	}
};


/**
*	\class KP50Module
*	\brief Класс модуля устройств КП100-30
*/
class KP50Module : public Dereferencer<KP50ModuleDevice>
{
private:
	///Конструктор класса KP50Module
	KP50Module();
	template <class StatusFormer, class Comp>
	bool checker(KP50_CHANNELS chan, Comp comp);
	QStringList sts;
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "КП100-30";
	}
	
	bool check_I_on_channel(KP50_CHANNELS chan);
	bool check_Uin_on_channel(KP50_CHANNELS chan, double MIN, double MAX);
	bool check_Uout_on_channel(KP50_CHANNELS chan, double MIN, double MAX);

	QString getStatus();
	void DropStatus();

	static KP50Module& Instance()
	{
		static KP50Module inst;
		return inst;
	}
	KP50Module(KP50Module const&) = delete;
	KP50Module& operator= (KP50Module const&) = delete;
};
