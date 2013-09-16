#ifndef AB_IMIT
#define AB_IMIT

#include <QObject>
#include <QThread>
#include "omnibus.h"
#include "OMNIBUSModuleDevice.h"


/**
*	\class UKP_Imitator
*	\brief Класс имитатора УКП
*/
class UKP_Imitator : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса UKP_Imitator
	*/
	UKP_Imitator();
	///Включение имитатора
	void turn_on();
	///Отключение имитатора
	void turn_off();
	/**
	*	\brief Установка данных
	*	\param _imit_data - маска ошибок
	*/
	void add_data(int subadr, int BV, QVariantList _data);
	///Очистка данных
	void clear_data();
	typedef QMap<int, unsigned short*> ARRAY_DATA;
	typedef QMap<int, ARRAY_DATA> UKP_DATA;
private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	UKP_DATA imit_data;
	bool on;
	QTimer bku_timer;
	int cur_BV;
	QDateTime cur_UTC;
public slots:
	void bku_timer_slot();
	void BV_Slot(int bv, QDateTime UTC);
};

#endif UKP_IMIT
