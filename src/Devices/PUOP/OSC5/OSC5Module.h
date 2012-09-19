#pragma once
#include "hwmodule.h"
#include "MBASEModule.h"
#include <QVariantMap>
#include "etalons_reader.h"
#include <numeric>
#ifdef TEST_ENV
#include <bitset>
#endif
/**
 *!\class OSC5_Err
 *	\brief Генератор исключений
 *	
 */
class OSC5_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса OSC5_Err
	*/
	OSC5_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код исключения
	int code;
};

/**
 *!\class OSC5ModuleDevice
 *	\brief Устройство цифрового осциллографа ОСЦ5 
 */
class OSC5ModuleDevice : public HWMezonine
{
public:
	/**
	*	\brief Конструктор класса OSC5ModuleDevice
	*/
	OSC5ModuleDevice(ViRsrc _addr) : HWMezonine(), path_to_etalons(QCoreApplication::applicationDirPath()+"/etalon_tables.ini"), addr(_addr)
	{
		init();
	}
	~OSC5ModuleDevice()
	{
		deinit();
	}
	/**
	 *  \brief Инициализиция и подключение к носителю
	 */ 
	void init();
	/**
	 *  \brief Отключение от носителя
	 */ 
	void deinit();
	/**
	 *  \brief Присоединение мезонина к носителю
	 *	\param handle - сеанс связи с носителем
	 *	\param _base_name - имя носителя
	 */ 
	void set_host(ViSession handle, QString _base_name);
	/**
	 *  \brief задает номер носителя в мезонине
	 */
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code);
	/**
	 *  \brief Возвращает сеанс связи с инструментом
	 */ 
	ViSession get_base_handler()
	{
		return base_handle;
	}
	/**
	 *  \brief Возвращает имя носителя 
	 */ 
	QString get_base_name()
	{
		return base_name;
	}
	/**
	 *  \brief Возвращает VXI адрес носителя
	 */ 
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
	///Номер канала: CH_1 - канал 1; CH_2 - канал 2; CH_BOTH - оба канала.
	enum channels {CH_1, CH_2, CH_BOTH};
	/* Источник запуска измерения :
	* PROGRAM - программа
	* CHAN_1 - канал 1
	* CHAN_2 - канал 2
	* CH_SV - канал СВ
	* SYNCH_VX – входной соединитель «СИНХР ВХ»;
	*/
	enum sources {PROGRAM, CHAN_1, CHAN_2, CH_SV, SYNCH_VX};
	///Запускающее событие: фронт, срез
	enum events {PULSE_FRONT, PULSE_TAIL};
	//enum generators {INT_GEN,INT_GEN_OCH_VIX,EXT_GEN,EXT_GEN_OCH_VIX};
	/*
	 * NO_CH_DATA - данных нет, идет процесс измерения;
	 * CH1_READY – измерение завершено, данные в 1-ом канале готовы для считывания;
	 * CH2_READY - измерение завершено, данные во 2-ом канале готовы для считывания;
	 * BOTH_READY - измерение завершено, данные в обоих каналах готовы для считывания.
	 */
	enum channels_state {NO_CH_DATA, CH1_READY, CH2_READY, BOTH_READY};
	///Состояния канала : OFF - канал отключен; ON - канал подключен.
	enum state {OFF, ON};
	/* Cписок названий всех параметров:
	 * ZERO_LEVEL - уровень лог. "0"
	 * HIGH_LEVEL - уровень лог. "1"
	 * PULSE_WIDTH - длительность импульса
	 * PULSE_RT - длительность фронта (RT - RISE TIME)
	 * PULSE_FT - длительность среза (FT - FALL TIME)
	 * N_RT - дискрет начала фронта
	 * N_FT - дискрет начала среза
	 */
	enum par_name{ZERO_LEVEL, HIGH_LEVEL, N_RT, N_FT, PULSE_WIDTH, PULSE_RT, PULSE_FT};
	///Список соответствия названий параметров и их значений
	typedef QMap<par_name, QVariant> par_map;
	/**
	 *  \brief Запуск измерения
	 */ 
	void startMeasure();
	/**
	 *  \brief Останов измерения
	 */ 
	void stopMeasure();
	/** 
	*   \brief Установка конфигурации
	*	\param ch - номер канала
	*	\param ch_stat - состояния канала: 1 - канал подключен; 0 - канал отключен
	*	\param range - диапазон измерения напряжения в вольтах
	*	\param dt - период дискретизации в секундах.
	*	\param pulse - количество регистрируемых отсчетов (от 1024(1К) до 20971520(20М))
	*	\param time - время измерения
	*	\param delay - время измерения, предшествующее приходу синхрособытия в секундах
	*/
	void setConfig(channels ch, state ch_stat, ViReal64 range, ViReal64 dt, ViReal64 time, ViReal64 delay);
	/** 
	*   \brief Установка параметров синхронизации
	*	\param master - назначение мезонина мастером запуска по синхроканалу: 0 - не мастер,1 - мастер
	*	\param source - источник запуска измерения
	*	\param ev - событие, по которому произойдет запуск мезонина (Задается для параметров запуска от 1-го, 2-го или СВ каналов): 0 – фронт, 1 – срез
	*	\param lvl - порог запуска в вольтах задается в случае, если источником запуска выбран канал 1, канал 2 или канал СВ
	*/
	void setConfigTrigger(bool master, sources source, events ev, ViReal64 lvl);
	/** 
	*   \brief Чтение данных
	*	\param ch - номер канала
	*	\param t0 - время начала измерений относительно момента синхронизации в секундах
	*	\param dt - значение дискрета времени в секундах
	*	\param size - размер буфера данных
	*	\param buff - буфер измеренных значений в вольтах
	*/
	void readWaveform(ViInt16 ch, ViPReal64 t0, ViPReal64 dt, ViInt32 size, ViPReal64 buff);
	/** 
	*   \brief Запрос готовности
	*	\param chs - Номер канала
	*	\return Флаг готовности
	*/
	bool statusReady(int chs);
	/** 
	*   \brief Алгоритм расчета параметров импульсов 
	*	\param buff - буфер измеренных значений в вольтах
	*	\param dt - значение дискрета времени в секундах
	*	\param wait_time - время предшествующее синхрособытию
	*	\param count - размер буфера данных
	*	\param fix_lvls - флаг использования фиксированных уровней(0.7, 1.5 и 2.2 В)
	*	\param min_time - минимальная длительность импульса
	*	\return Список с расчетными значениями
	*/
	par_map calculateValues(ViPReal64 buff, double dt, double wait_time, int count,  bool fix_lvls = false, double min_time = 1e-6);
	/** 
	*   \brief Поиск индекса выходящего за границу заданного уровня
	*	\param bg_ind - индекс начала поиска
	*	\param en_ind - индекс окончания поиска
	*	\param lvl - уровень
	*	\param greater - флаг поиска на превышение уровня
	*/
	static int getIndexForLvl(int bg_ind, int en_ind, double lvl, ViPReal64 buff, bool greater = true);
	///Вспомогательные функции для оператора контроля импульсов синхронизации на БКОИ KONTR_SINXR_BKOI
	/** 
	*   \brief Запуск, ожидание чтение данных и расчет параметров импульсов
	*	\param channel - номер канала
	*	\param delay - время ожидания в секундах
	*	\param dt - значение дискрета времени в секундах
	*	\param measure_delay - флаг поиска на превышение уровня
	*	\param pulse - количество регистрируемых отсчетов
	*	\param name - название измеряемого импульса
	*	\return Список с расчетными значениями
	*/
	OSC5ModuleDevice::par_map readOSC5Vals(int channel, double delay, double dt, float measure_delay, const ViInt32 pulse, QString name);
	/** 
	*   \brief Сравнение расчетных параметров с эталонными значениями
	*	\param calc_values - список с расчетными значениями
	*	\param table_name - имя таблицы с эталонными значениями
	*	\param sub_name - имя режима + название измеряемого импульса
	*	\param vx - номер контролируемого выхода импульсов синхронизации на БКОИ
	*	\param need_pulse_width - флаг необходимости сранения длительности импульса
	*	\param need_clock_time - флаг необходимости сранения периода повторения
	*	\return Строка с резльтом сравнения параметров
	*/
	QString compareGeneralEtalons(par_map calc_values, QString table_name, QString sub_name, int vx, bool need_pulse_width = true, double dt = 0.0, bool need_clock_time = false);
	/** 
	*   \brief Определение задержки фронта измеряемого импульса относительно фронта ТИ и сравнение с эталоном
	*	(чтение данных, расчет параметров импульсов, сравнение расчетных параметров с эталонными значениями)
	*	\param pulse_values - список с расчетными значениями
	*	\param ti_n - дискрет начала фронта ТИ
	*	\param dt - значение дискрета времени в секундах
	*	\param size - размер буфера данных
	*	\param lvl - уровень запускающего события
	*	\param vx - номер контролируемого выхода импульсов синхронизации на БКОИ
	*	\param table_name - имя таблицы с эталонными значениями
	*	\param sub_name - имя режима + название измеряемого импульса
	*	\param rise - флаг измерения по переднему фронту(false - по заднему фронту)
	*	\return Строка с резльтом сравнения параметров
	*/
	QString calcDelay(par_map pulse_values, int ti_n, double dt, ViInt32 size, double lvl, int vx, QString table_name, QString sub_name, bool rise = true);
	///Путь к файлу с таблицами эталонов
	const QString path_to_etalons;
private:
	/** 
	*   \brief Нахождение суммы элементов последовательности
	*	\param bg_ind - индекс начала
	*	\param en_ind - индекс окончания
	*	\param buff - буфер измеренных значений в вольтах
	*	\return Сумма элементов последовательности
	*/
	double meanValue(int bg_ind, int en_ind, ViPReal64 buff);
	///Сеанс связи с инструментом
	ViSession base_handle;
	///VXI адрес носителя
	ViRsrc addr;
	///Номер слота в мезонине
	int slot;
	///Базовое имя
	QString base_name;
	///Вспомогательный буфер
	static const int max_buf_size = 256;
	friend class OSC5Module;
};

/**
 *!\class OSC5Module
 *	\brief Модуль для устройств(осциллограф)
 *	
 */
class OSC5Module : public Dereferencer<OSC5ModuleDevice>
{
private:
	/**
	*	\brief Конструктор класса OSC5Module
	*/
	OSC5Module();

	friend struct Loki::CreateUsingNew<OSC5Module>;
	
public:
	void RenewDevices();
	/*
	*	\brief Возвращает код носителя
	**	\return код носителя
	*/
	static int getModelCode();
	/*
	*	\brief Самоконтроль
	*	\param device - имя устройства
	*	\return Флаг успешности самоконтроля
	*/
	bool selfTest(const QString& device);
	/*
	*	\brief Возвращает строковое имя модуля
	*	\return Строковое имя модуля
	*/
	static QString getNamePrefix()
	{
		return "ОСЦ5";
	}
private:
	
	friend class MBASEModule;
#ifdef TEST_ENV
public:
	static QVariantList test_val;
	static QList<QList<double> >test_buffers;
	static int cur_buffer;
	static int cur_data_ready;
	static std::bitset<4> data_ready;
	static QList<double> makeImp(int begin, int err, int len, double lvl)
	{
		QList<double> ret_list;
		if(begin < err)
			begin = err;
		for(int i = 0; i < begin-err; ++i)
		   ret_list << lvl * i/(begin * 100) ;
		int n = begin+err;
		for(int i = begin-err; i < n; ++i)
		   ret_list << ret_list[i-1] + lvl/(double)(1.3*err);

		for(int i = n; i < n+len; ++i)
			ret_list << ret_list[i-1] - lvl/(double)(2.7*len);
		n = n+len;
		for(int i= n; i < n+2*len; ++i)
			ret_list << ret_list[i-1] - lvl/(double)(1.5*len);
		n = n+2*len;
		for(int i= n; i < n+len/2; ++i)
			ret_list << ret_list[i-1] + lvl/(double)(1.8*len);

		return ret_list;
	}
#endif
};

SINGLETON_DEF(OSC5Module);