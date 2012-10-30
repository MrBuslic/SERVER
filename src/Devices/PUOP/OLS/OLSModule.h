#pragma once
#include "hwmodule.h"

typedef unsigned long long VERY_LONG;

struct form_sost
{
	ViUInt32 data[2];
	ViUInt32 mask[2];
};

enum OLS_PARTS
{
	REGISTER  = 1,
	GENERATOR = 2
};

/**
*	\class OLS_Err
*	\brief Класс описывающий ошибки ОЛС
*/
class OLS_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса OLS_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	OLS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class Chan_group
*	\brief Класс, позволяющий работать с группой каналов ОЛС
*	Класс позволяет задавать значения отдельных каналов или маски каналов, учитывая положительную/отрицательную логику.
*	Возвращает массивы данных и масок в формате дрйвера ОЛС
*/
class Chan_group : boost::noncopyable
{
public:
	/**
	*	\brief Конструктор класса Chan_group
	*	\param _start_chan - номер первого канала в группе
	*	\param _start_chan - номер последнего канала в группе
	*	\param _pos - признак положительно/отрицательной логики
	*/
	Chan_group(int _start_chan, int _stop_chan, int n_max, bool _pos);
	/*!
	*	\brief Устанавливает значения каналов для заданного такта, стирая при этом содержимое. Получает на вход список каналов
	*	\param chan_list - список каналов для установки
	*	\param n - номер такта
	*/
	void set_channels(const QList<int>& chan_list, int n = 0);
	/*!
	*	\brief Устанавливает значения каналов для заданного такта, стирая при этом содержимое. Получает на вход номер канала
	*	\param _chan - код каналов для установки
	*	\param n - номер такта
	*/
	void set_channels(int _chan, int n =0);
	/*!
	*	\brief Устанавливает значения каналов для заданного такта, стирая при этом содержимое. Получает на вход маску каналов
	*	\param chans - маска каналов
	*	\param n - номер такта
	*/
	void set_channels_mask(VERY_LONG chans, int n = 0);
	/*!
	*	\brief Устанавливает значения каналов для заданного такта, не удаляя уже установленные. Получает на вход маску каналов
	*	\param chans - маска каналов
	*	\param n - номер такта
	*/
	void add_channels_mask(VERY_LONG chans, int n = 0);
	///Очищает массив каналов по тактам
	void clear_channels()
	{
		std::fill(chan_data.get(), chan_data.get()+max_periods, pos?0:mask);
	}
	/*!
	*	\brief Получает текущее значение тактов
	*	\return текущее значение тактов
	*/
	int get_periods() const
	{
		return cur_periods;
	}
	/*!
	*	\brief Устанавливает число тактов
	*	\param _periods устанавливаемое число тактов
	*/
	void set_periods(int _periods)
	{
		cur_periods = _periods;
	}
	/*!
	*	\brief Получает массив данных
	*	\return массив данных
	*/
	VERY_LONG* get_data() const
	{
		return chan_data.get();
	}
	/*!
	*	\brief Получает массив масок
	*	\return массив масок
	*/
	VERY_LONG* get_mask() const
	{
		return chan_mask.get();
	}

	/*!
	*	\brief Установка маски каналов для данной группы и такта. Если номер такта = -1, то для всех тактов
	*	\param mask - маска каналов
	*	\n - номер такта
	*/
	void set_mask(VERY_LONG mask, int n=-1);

	/*!
	*	\brief Формирование маски каналов по номерам первого и последнего каналов
	*	\param start_chan - номер первого канала
	*	\param end_chan - номер последнего канала
	*	\return полученное значение маски
	*/
	static VERY_LONG form_mask(int start_chan, int end_chan);

private:
	///Массив масок
	boost::shared_array<VERY_LONG> chan_mask;
	///Массив данных
	boost::shared_array<VERY_LONG> chan_data;
	///Номер первого канала
	int start_chan;
	///Номер последнего канала
	int end_chan;

	///Признак положительной/отрицательной логики
	bool pos;

	///Рассчитанное по номерам каналов значение маски
	VERY_LONG mask;

	///Максимальное число тактов
	int max_periods;
	///Текущее число тактов
	int cur_periods;
};

/**
*	\class OLSModuleDevice
*	\brief Класс устройств ОЛС
*/
class OLSModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса OLSModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	OLSModuleDevice(ViRsrc _addr);
	///Деструктор класса OLSModuleDevice
	~OLSModuleDevice();
	/**
	*	\brief Чтение данных с запуском
	*	\param count - число периодов
	*	\param tmp_arr - массив данных для приема
	*/
	void read_channels(int count, VERY_LONG* tmp_arr);
	/**
	*	\brief Чтение данных без запуска
	*	\param count - число периодов
	*	\return Массив принятых данных
	*/
	DWORD* read_data(int count);
	void set_channels(const Chan_group& chan_group, bool mask_flag=false);
	void set_channel(int _chan, int _value);
	void kprd_init(float _freq);
	void kprm_init(float _freq);
	void gsch_init();
	void mbk02_init(float _freq);
	float set_ols_freq(float _freq);
	float get_ols_freq();
	void set_mask(VERY_LONG _mask)
	{
		mask = _mask;
	}
	static bool sent;
	static bool received;
private:
	void wait_ready();
	void wait_sended();
	void wait_received(int count);
	VERY_LONG mask;
	void format_message(const char* msg, int err_code) const;
	void throw_error(int stat);
	friend class OLSModule;
	static const int max_buf_size = 256;
#ifdef TEST_ENV
public:
	static ViReal64 pulse_period;
	static bool gen_normal_vals;
	static const int normal_vals_count = 4096;
	static BYTE normal_vals[normal_vals_count];
#endif

};

class OLSModule : public Dereferencer<OLSModuleDevice>
{
private:
	OLSModule();
	friend struct Loki::CreateUsingNew<OLSModule>;
	OLSModuleDevice* cur_ols_device;
public:
	bool selfTest(const QString& device);
	void RenewDevices();
	static QString getNamePrefix()
	{
		return "ОЛС";
	}

};
SINGLETON_DEF(OLSModule);