#pragma once
#include "hwmodule.h"
#include <QMutex>
#include <cstdint>

// FIXME: Олег: stdint / uint64_t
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

enum MODES
{
	NONE,
	KPRD,
	KPRM,
	GSCH,
	FRAME,
	MPSHR,
	BKOI,
	MBK04,
	BKOI_READ,
	USU,
	USU_WRITE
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
	void add_channels(const QList<int>& chan_list, int n = 0);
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

	///Инициализация устройства
	void init();

	///Деинициализация устройства
	void deinit();
	/**
	*	\brief Чтение данных с запуском
	*	\param count - число периодов
	*	\param tmp_arr - массив данных для приема
	*/
	void read_channels(int count, VERY_LONG* tmp_arr, bool _extern = false);
	/**
	*	\brief Чтение данных без запуска
	*	\param count - число периодов
	*	\return Массив принятых данных
	*/
	DWORD* read_data(int count);
	QByteArray read_data_arr(int count);
	void set_data(int _periods, const QByteArray& _mask, const QByteArray& _values);
	void start_gen();
	void reset_ols();
	/**
	*	\brief Выдача данных через ОЛС
	*	\param Chan_group - структура содержащая как массив данных, так и массив масок
	*	\param mask_flag - признак использования общей маски для всех каналов, или указанной в Chan_group
	*/	
	void set_channels(const Chan_group& chan_group, bool mask_flag=false, int _cycles=1, bool extern_trig=false, bool sync=false);
	/**
	*	\brief Установка сигнала на одном канале
	*	\param _chan - номер канала
	*	\param _value - состояние для установки
	*/
	void set_channel(int _chan, int _value);
	/**
	*	\brief Инициализация ОЛС для устройства КПРД
	*	\param _freq - частота выдачи данных через ОЛС
	*/
	void kprd_init(float _freq);
	/**
	*	\brief Инициализация ОЛС для устройства КПРМ
	*	\param _freq - частота выдачи данных через ОЛС
	*/
	void kprm_init(float _freq);

	/**
	*	\brief Инициализация ОЛС для устройств 14H736/14H737
	*/
	void mpshr_init();
	void bkoi_init(int rezh);
	void bkoi_init_read();
	void usu_init();
	void usu_write_init();
	void usu_config();
	/**
	*	\brief Инициализация ОЛС для устройства ГСЧ
	*/
	void gsch_init();
	void oscilator_init(float _freq);
	/**
	*	\brief Инициализация ОЛС для устройства МБК02
	*	\param _freq - частота выдачи данных через ОЛС
	*/
	void mbk02_init(float _freq);
	void mbk04_init();
	/**
	*	\brief Инициализация ОЛС для формирования кадра
	*/
	void frame_init();
	/**
	*	\brief Установка частоты выдачи данных через ОЛС
	*	\param _freq - частота выдачи данных через ОЛС
	*	\return Реально установленная частота
	*/
	float set_ols_freq(float _freq);
	float set_ols_freq_ext(float _freq);
	/**
	*	\brief Получение частоты выдачи данных через ОЛС
	*	\return Частота выдачи данных через ОЛС
	*/
	float get_ols_freq();
	void set_gen_state(ViUInt32* _mask, int _on);
	/**
	*	\brief Установка общей маски каналов
	*	\param _mask - общая маска каналов
	*/
	void set_mask(VERY_LONG _mask)
	{
		mask = _mask;
	}
	///Остановка ОЛС
	void stop_ols(int _device);
	///Признак успешного окончания передачи данных
	static bool sent;
	///Признак успешного окончания приема данных
	static int received;
	///Признак окончания выдачи строки
	static bool string_end;
	static bool m_sent;
	static bool m_read;
	static int m_frames_read;
	static int frame_count;
	static QMutex string_end_mutex;
	static QMap<int, int> m_send_interrupts;
	static QDateTime last_m_time;
	void set_frame_mode(QString _mode);
	void load_frame(QString _path, bool remastered = true);
	void start_frames(int _frame_count);
	void reset_frames();
	void stop_frames();
	void set_frames_count(int _count);
	void set_ols_Uout(ViReal64 Uout);
	int get_state();
	///Ожидание окончания приема данных
	void wait_received(int count);
	void config_ols_recieve(ViInt32 freq, ViInt32 count);
	void save_from_ols(QString path);
	int getFrameInfo();
private:
	int _rezh;
	int framenum;
	QString frame_type;
	ViStatus unols_mWrite_dataKF_remastered(ViSession vi, QString file_name);
	ViStatus unols_mRead_dataKR_remastered(ViSession vi, int packet, QString dir_name);
	void In32(ViSession vi, ViBusAddress offset, ViUInt32& buf32);
	void Out32(ViSession vi, ViBusAddress offset, ViUInt32 buf32);
	QMap<QString, int> frame_modes;
	QMap<QString, int> frame_periods;
	///Ожидание готовности устройства ОЛС к выдаче или приему данных
	void wait_ready();
	///Ожидание окончания передачи данных
	void wait_sended(int _cycles = 1);

	///Общая маска каналов
	VERY_LONG mask;
	///Частота выдачи
	float freq;
	///Текущий режим работы
	MODES mode;
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code) const;
	/**
	*	\brief Обертка обработчика 
	*	\param stat - статус последней операции с драйвером
	*/
	void throw_error(int stat, QString _msg="");
	friend class OLSModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;

#ifdef TEST_ENV
public:
	static ViReal64 pulse_period;
	static bool gen_normal_vals;
	static const int normal_vals_count = 4096;
	static BYTE normal_vals[normal_vals_count];
#endif

};

/**
*	\class OLSModule
*	\brief Класс модуля устройств ОЛС
*/
class OLSModule : public Dereferencer<OLSModuleDevice>
{
private:
	///Конструктор класса OLSModule
	OLSModule();
public:
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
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
		return "ОЛС";
	}
	static OLSModule& Instance()
	{
		static OLSModule inst;
		return inst;
	}
	OLSModule(OLSModule const&) = delete;
	OLSModule& operator= (OLSModule const&) = delete;
};
typedef OLSModule SOLSModule;