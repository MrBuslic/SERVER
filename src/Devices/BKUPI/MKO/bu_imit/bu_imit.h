#ifndef BU_IMIT
#define BU_IMIT

#include <QObject>
#include <QThread>
#include "omnibus.h"
#include "OMNIBUSModuleDevice.h"

class FOI_Interface;

enum IMIT_BU_STATES
{
	BU_PAUSE,
	BU_READ_DATA,
	BU_WRITE_DATA,
	BU_INTERRUPT
};

struct BU_Imit
{
	BU_Imit(int _type, int _adr, int _subaddr, QVariantList _data) : type(_type), adr(_adr), subaddr(_subaddr)
	{
		data = _data;
	}
	int type;
	int adr;
	int subaddr;
	QVariantList data;
};

/**
*	\class TPO_Imitator
*	\brief Класс имитатора ТПО
*/
class BU_Imitator : public QThread, public FOI_Interface
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса TPO_Imitator
	*/
	BU_Imitator();
	///Включение КШ
	void turn_on();
	///Отключение КШ
	void turn_off();
	/**
	*	\brief Установка данных
	*	\param _imit_data - маска ошибок
	*/
	void add_data(BU_Imit _imit_data);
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
	QList<BU_Imit> imit_data;
	HANDLE imit_event;
	HANDLE imit_start;
	bool on;
};

#endif BU_IMIT
