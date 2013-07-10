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
class AB_Imitator : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса TPO_Imitator
	*/
	AB_Imitator(int _addr, CHANNELS _chan);
	///Включение КШ
	void turn_on();
	///Отключение КШ
	void turn_off();
	/**
	*	\brief Установка данных
	*	\param _imit_data - маска ошибок
	*/
	void add_data(Imit _imit_data);
	///Очистка данных
	void clear_data();
	///Запуск циклограммы
	void start_program();
	///Рабочий цикл потока
	void run();
	void set_omnibus_handler(OMNIBUSModuleDevice* _omni_handler)
	{
		omni_handler = _omni_handler;
	}
	bool is_on()
	{
		return on;
	}

private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	///Канал для имитатора (такой же как у абонента МКПА)
	CHANNELS chan;
	QList<Imit> imit_data;
	HANDLE imit_event;
	HANDLE imit_start;
	bool on;
	int addr;
};

#endif TPO_IMIT
