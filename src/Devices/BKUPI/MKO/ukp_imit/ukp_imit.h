#ifndef UKP_IMIT
#define UKP_IMIT

#include <QObject>
#include <QThread>
#include <socket_rpc.h>
#include "OMNIBUSModuleDevice.h"

enum UKP_SUBADRESSES
{
	STATE_SUBADR = 2,
	INF_SUBADR = 3,
	TMCI_SUBADR = 5,
	TM_SUBADR = 6,
	MIRPK_SUBADR = 7,

	TIME_SUBADR = 11,
	NAV_SUBADR = 8,
	ORIENT_SUBADR = 9,
	KORRMCA_SUBADR = 14,
	MCI_SUBADR = 13,
	UPR_SUBADR = 12
};

enum UKP_SIZES
{
	STATE_SIZE = 31,
	INF_SIZE = 252,
	TMCI_SIZE = 640,
	TM_SIZE = 14,
	MIRPK_SIZE = 27,

	TIME_SIZE = 5,
	NAV_SIZE = 17,
	ORIENT_SIZE = 32,
	KORRMCA_SIZE = 32,
	MCI_SIZE = 32,
	UPR_SIZE = 31
};


/**
*	\class UKP_Imitator
*	\brief Класс имитатора УКП
*/
class UKP_Imitator : public QThread
{
	Q_OBJECT
public:
	static const int UKP_ADDRESS = 27; // адрес абонента на шине МКО
	/**
	*	\brief Конструктор класса UKP_Imitator
	*/
	UKP_Imitator();
	///Включение имитатора
	void turn_on(int _bv);
	///Отключение имитатора
	void turn_off(int _bv);
	/**
	*	\brief Установка данных
	*	\param _imit_data - маска ошибок
	*/
	void add_data(int subadr, int BV, QVariantList _data);
	void add_data(QString file_name);
	///Очистка данных
	void clear_data();
	void set_omnibus_handler(OMNIBUSModuleDevice* _omni_handler)
	{
		omni_handler = _omni_handler;
	}
	void setMonitorSignal(std::shared_ptr<RPC_SIGNAL_Object> _monitor)
	{
		monitor_signal = _monitor;
	}
	void setMonitorSlot(std::shared_ptr<RPC_SLOT_Object> _monitor)
	{
		monitor_slot = _monitor;
	}
	void run();
	typedef boost::shared_array<unsigned short> SHORT_ARRAY;
	class UKP_FRAME
	{
	public:
		UKP_FRAME(int _size);
		bool new_array;
		SHORT_ARRAY array_data;
		static SHORT_ARRAY form_array(int _size);
		static unsigned short eval_crc(SHORT_ARRAY _array, int _size);
	};
	typedef QMap<int, UKP_FRAME> ARRAY_DATA;
	typedef QMap<int, ARRAY_DATA> UKP_DATA;
	ARRAY_DATA form_arrays();
	bool isEmpty();
	bool is_ab_on();
	int Sost_imit_ukp();
	void set_time_ignore();

	const QDateTime& get_last_inf_time()
	{
		return last_inf_time;
	}
private:
	///Указатель на OMNIBUS
	OMNIBUSModuleDevice* omni_handler;
	std::shared_ptr<RPC_SIGNAL_Object> monitor_signal;
	std::shared_ptr<RPC_SLOT_Object> monitor_slot;
	UKP_DATA imit_data;
	bool ab_on;
	QTimer* bku_timer;
	QTimer* time_array_timer;
	int cur_BV;
	int old_BV;
	int start_BV;
	int stop_BV;
	QDateTime cur_UTC;
	OMNI_Abonent* ab;
	int state_KK;
	int inf_KK;
	int tmci_KK;
	int tm_KK;
	int mirpk_KK;
	SHORT_ARRAY last_inf;
	SHORT_ARRAY last_tmci;
	SHORT_ARRAY last_mirpk;
	SHORT_ARRAY last_tm;
	SHORT_ARRAY last_state;
	unsigned short utc_arr[2];
	int time_KK;
	int tmp_time_KK;
	int nav_KK;
	int orient_KK;
	int korrMCA_KK;
	int mci_KK;
	int upr_KK;
	int time_KS;
	int nav_KS;
	int orient_KS;
	int korrMCA_KS;
	int mci_KS;
	int upr_KS;
	int last_inf_KS;

	bool time_ignore;

	QDateTime last_inf_time;
signals:
	void bku_timer_start();
	void bku_timer_stop();

	void time_timer_start();
	void time_timer_stop();

public slots:
	void bku_timer_slot();
	void BV_Slot(int bv, QDateTime UTC);
	void KSFound(int, int, QVariantList, int);
	void time_array_timer_slot();
};

#endif UKP_IMIT
