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
	AB_Imitator(CHANNELS _chan, int _addr);
	///Включение имитатора
	void turn_on();
	///Отключение имитатора
	void turn_off();
	/**
	*	\brief Установка данных
	*	\param _imit_data - данные
	*/
	void add_data_bv(int bv, int _subadr, QVariantList _data, unsigned short rwd = 0);
	void add_data(Imit _imit_data);

	void test_imit_os(unsigned short OS);
	///Очистка данных
	void clear_data();
	///Запуск циклограммы
	void start_program();
	///Рабочий цикл потока
	void run();
	void reset_all_data();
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
		return imit_data_bv.isEmpty();
	}
	int get_channel()
	{
		return chan;
	}
public slots:
	void BV_Slot(int bv, QDateTime UTC);
	void start_slot();
signals:
	void start_signal();
private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	///Канал для имитатора (такой же как у абонента МКПА)
	CHANNELS chan;
	typedef QPair<QVariantList, int> IMIT_DATA;
	typedef QMap<int, IMIT_DATA> SUBADR_MAP;
	QMap<int, SUBADR_MAP> imit_data_bv;
	QList<Imit> imit_data;
	bool on;
	bool working;
	int addr;
	QMutex mutex;
};

#endif AB_IMIT
