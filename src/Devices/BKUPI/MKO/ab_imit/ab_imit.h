#ifndef AB_IMIT
#define AB_IMIT

#include <QObject>
#include <QThread>
#include "omnibus.h"
#include "OMNIBUSModuleDevice.h"
#include "tpo_imit.h"


/**
*	\class TPO_Imitator
*	\brief Класс имитатора ТПО
*/
class AB_Imitator : public QObject
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса TPO_Imitator
	*/
	AB_Imitator(CHANNELS _chan, int _addr);
	///Включение имитатора
	void turn_on();
	///Отключение имитатора
	void turn_off();
	/**
	*	\brief Установка данных
	*	\param _imit_data - маска ошибок
	*/
	void add_data(int bv, Imit& _imit_data);
	///Очистка данных
	void clear_data();
	///Запуск циклограммы
	void start_program();
	void set_omnibus_handler(OMNIBUSModuleDevice* _omni_handler)
	{
		omni_handler = _omni_handler;
	}
	bool is_on()
	{
		return on;
	}
	bool is_working()
	{
		return working;
	}
	bool is_empty()
	{
		return imit_data.isEmpty();
	}
public slots:
	void BV_Slot(int bv, QDateTime UTC);
private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	///Канал для имитатора (такой же как у абонента МКПА)
	CHANNELS chan;
	QMap<int, Imit> imit_data;
	bool on;
	bool working;
	int addr;
};

#endif AB_IMIT
