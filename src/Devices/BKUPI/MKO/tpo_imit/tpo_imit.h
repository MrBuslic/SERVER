#ifndef TPO_IMIT
#define TPO_IMIT

#include <QThread>
#include "omnibus.h"
#include "OMNIBUSModuleDevice.h"

enum IMIT_STATES
{
	PAUSE,
	DATA,
};

struct Imit
{
	Imit(int _type, int _subaddr, QVariantList _data) : type(_type), subaddr(_subaddr), data(_data) {}
	int type;
	int subaddr;
	QVariantList data;
};

/**
*	\class TPO_Imitator
*	\brief Класс имитатора ТПО
*/
class TPO_Imitator : public QThread
{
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
	*	\brief Обработка перехватываемых прерываний
	*/
	void interrupt();
	/**
	*	\brief Установка данных
	*	\param data - маска ошибок
	*/
	void add_data(Imit _imit_data);
	///Рабочий цикл потока
	void run();
private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	///Канал для имитатора (такой же как у абонента МКПА)
	CHANNELS chan;
	QList<Imit> imit_data;
	HANDLE imit_event;
};

#endif TPO_IMIT
