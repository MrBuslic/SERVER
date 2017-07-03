#ifndef TPO_IMIT
#define TPO_IMIT

#include <QObject>
#include <QThread>
#include "omnibus.h"
#include "OMNIBUSModuleDevice.h"

class FOI_Interface;

enum IMIT_STATES
{
	PAUSE,
	DATA,
	INTERRUPT
};

struct Imit
{
	Imit(int _type, int _subaddr, QVariantList _data, unsigned short _rwd = 0) : type(_type), subaddr(_subaddr), data(_data), rwd(_rwd) {}
	int type;
	int subaddr;
	QVariantList data;
	unsigned short rwd;
};

/**
*	\class TPO_Imitator
*	\brief Класс имитатора ТПО
*/
class TPO_Imitator : public QThread, public FOI_Interface
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса TPO_Imitator
	*/
	TPO_Imitator();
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
public slots:
	/**
	*	\brief Обработка перехватываемых прерываний
	*/
	int CBK_interupt();

private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	///Канал для имитатора (такой же как у абонента МКПА)
	CHANNELS chan;
	QList<Imit> imit_data;
	HANDLE imit_event;
	HANDLE imit_start;
	bool on;
};

#endif TPO_IMIT
