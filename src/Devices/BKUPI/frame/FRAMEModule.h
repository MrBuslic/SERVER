#pragma once
#include "hwmodule.h"
#include "OLSModule.h"
#include <QThread>
#include <QMutex>
typedef QList<int> CHAN_LIST;
///Класс описывающий ошибки имитатора кадра
class FRAME_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса FRAME_Err
	*  \param msg - сообщение о ошибке
	*  \param err_code
	*/
	FRAME_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

typedef boost::shared_array<BYTE> BYTE_ARRAY;

enum OLS4_CHANNELS
{
	FRAME_TRIG_1    = 36,
	FRAME_TRIG_2    = 37,

	FRAME_D_1 = 49,
	FRAME_D_2 = 50,
	FRAME_D_3 = 51,
	FRAME_D_4 = 52

};

/**
* \class FrameThread
* Данные кадров.
*
*/
class FrameDataIncluder
{
public:
	FrameDataIncluder()
	{
	}
	enum KVIT {DA_SCHZK=0, NET_SCHZK, DA_KPI, NET_KPI};
	void setMode(QString _mode)
	{
		mode = _mode;
	}
	void setModeParams(QList<int> _params)
	{
		params = _params;
	}
	//pi15_str_indent - для режима ПИ15 количество строк до начала информации. По умолчанию 1;
	//В ПИ15 информация СЧБК лежит столбцом из 32 байт окруженных нулями
	void includeSCHBK(BYTE* frame_data, BYTE* SCHBK, int len, int pi15_str_indent = 1) const;
	void clearSCHBK(BYTE* frame_data, int pi15_str_indent = 1) const; 
	void includeSCHBI(BYTE* frame_data, BYTE* SCHBI, int len) const;
	void includeKVIT(BYTE* frame_data, int kvit_num, int line_num) const;
	void clearKVIT(BYTE* frame_data, int line_num) const;
	void includeCBK(BYTE* frame_data, BYTE* CBK, int cbk_count);
	void includeSP(BYTE* frame_data, BYTE* SP, int len) const;
	
private:
	QString mode;
	QList<int> params;
};

/**
* \class FrameThread
* Поток для кадров.
*
*/
class FrameThread : public QThread
{
public:
	//Конструктор
	FrameThread();
	//Деструктор
	~FrameThread();
	//Выбор олса
	void set_ols(int i, boost::shared_ptr<OLSModuleDevice> _ols)
	{
		ols_map[i] = _ols;
	}
	//Запуск потока
	void run();
	//Изменить кадр
	void modify_frame(BYTE_ARRAY _frame);
	//Изменить строку
	void modify_string(int str_num, Chan_group& chan_group);
	//Включение приёма кадров
	void turn_on();
	//Выключение приёма кадров
	void turn_off();
	//Установка каналов
	void set_channels(int i, const Chan_group& chan_group);
	//Первый приём
	void first_trig();
	//Установка параметров режима
	void setModeParams(QList<int> _params)
	{
		params = _params;
		frame_group0 = boost::shared_ptr<Chan_group>(new Chan_group(FRAME_TRIG_1,	    FRAME_D_4,		(params[1]+params[26])*8*params[27],		true));
		frame_group1 = boost::shared_ptr<Chan_group>(new Chan_group(FRAME_TRIG_1,	    FRAME_D_4,		(params[1]+params[26])*8*params[27],		true));
	}
	//Установка режима
	void setMode(QString _mode)
	{
		mode = _mode;
	}
	//Установка петли кадров
	void set_loop_frames(QList<BYTE_ARRAY> _loop_frames)
	{
		frame_mutex.lock();
		loop_frames = _loop_frames;
		frame_mutex.unlock();
	}
	void set_mt_flag(bool flag)
	{
		mt_flag = flag;
		if (!flag)
			mt_data = QByteArray();
	}
public slots:
	int new_mt_data(QByteArray new_data);
public:
	//Кадровый мьютекс
	QMutex frame_mutex;
private:
	//Список зависимых устройств
	QMap<int,boost::shared_ptr<OLSModuleDevice> > ols_map;
	//Список параметров
	QList<int> params;
	//Флаг новгого кадра
	bool new_frame;
	//Флаг включения
	bool on;
	//режим
	QString mode;
	//Группа каналов для имитации кадра 0
	boost::shared_ptr<Chan_group> frame_group0; 
	//Группа каналов для имитации кадра 1
	boost::shared_ptr<Chan_group> frame_group1;
	//Группа каналов
	Chan_group trig_group;
	//Кадр
	BYTE_ARRAY frame;
	//Кадры в петле
	QList<BYTE_ARRAY> loop_frames;
	bool mt_flag;
	QMutex mt_mutex;
	QByteArray mt_data;
};


/**
*	\class FRAMEModuleDevice
*	\brief Класс для имитации кадра
*/
class FRAMEModuleDevice : public HWDevice
{
public:
	
	/**
	*	\brief Конструктор класса FRAMEModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	FRAMEModuleDevice(ViRsrc _addr);
	~FRAMEModuleDevice(){}
	///Инициализация модуля кадра
	void init();
	///Деинициализация модуля кадра
	void deinit();
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code)
	{
		char tmp[max_buf_size] = {0};
		//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
		throw FRAME_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
	}

	/**
	*	\brief Получение указателя на связанный ОЛС
	*	\return указатель на связанный ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
	static const int d_width = 2;/*125мкс*/
	//static const int STRING_SIZE = 684;//todo FIX!!!
	//static const int STRING_SIZE_BYTE = STRING_SIZE*8;
	//static const int STRING_COUNT = 6;
	//static const int FRAME_SIZE = STRING_SIZE*STRING_COUNT*8;


private:
	///Связь с модулем
	friend class FRAMEModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

/**
*	\class FRAMEModule
*	\brief Класс модуля кадра
*/
class FRAMEModule : public Dereferencer<FRAMEModuleDevice>
{
protected:
	///Конструктор класса FRAMEModule
	FRAMEModule();
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
private:
	//Форматирование сообщения
	void format_message(const char* msg, int err_code);
	//Считать кадры
	BYTE_ARRAY read_frame(QString filename);
	//Кадр
	BYTE_ARRAY frame;
	//Выходной кадр
	BYTE_ARRAY out_frame;
	//ПСП
	BYTE_ARRAY psp;
	//Дата
	FrameDataIncluder data_includer;
	//Добавить псп
	void add_psp();
	//Флаг запуска
	bool running;
	///Список зависимых устройств
	typedef QMap<int,boost::shared_ptr<OLSModuleDevice> > DEV_MAP;
	//Список устройств
	DEV_MAP dev_map;
	//Список параметров
	QList<int> params;
	//Флаг для добавления псп
	bool add_psp_flag;
public:
	static FRAMEModule& Instance()
	{
		static FRAMEModule inst;
		return inst;
	}
	FRAMEModule(FRAMEModule const&) = delete;
	FRAMEModule& operator= (FRAMEModule const&) = delete;
	///Установка связи между именем устройства и его номером
	void set_dev_num(int i, boost::shared_ptr<HWDevice> _dev);
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	/**
	*  \brief Запуск имитации
	*
	*  
	*/
	void start_imit();
	/**
	*  \brief Остановка имитации
	*
	* 
	*/
	void stop_imit();
	/**
	*  \brief Установка добавления псп
	*
	* 
	*/
	void set_psp_add(bool _on)
	{
		add_psp_flag = _on;
	}
	void set_mt_flag(bool flag)
	{
		frame_thread->set_mt_flag(flag);
	}

	void new_mt_data(QByteArray new_data);

	///Режим
	QString rezh;
	TESTABLE bool is_running();
	///Обновление списка устройств
	void RenewDevices(){}
	/**
	*	\brief Создание зависимости
	*	\param dep_name - имя зависимого модуля
	*	\param dev_name - имя устройства в модуле для проставления зависимости
	*	\param _dev - указатель на зависимое устройство
	*
	*	\return Ссылка на текущий модуль
	*/
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "кадр";
	}
	/**
	*  \brief Установка счбк
	*
	*  
	*/
	void set_schbk(int SCHBK);
	/**
	*  \brief Очистка счбк
	*
	*
	*/
	void clear_schbk();
	TESTABLE void set_schbi(QVariantList SCHBI);
	TESTABLE void set_kvit(int _kvit, int line_num = 2);
	/**
	*  \brief Очистка квитанции
	*
	*
	*/
	void clear_kvit(int line_num = 2);
	/**
	*  \brief Установка информации
	*
	*
	*/
	void set_inf(BYTE_ARRAY inf_cbk, int _len);
	/**
	*  \brief Установка сп
	*
	*
	*/
	void set_sp(BYTE_ARRAY sp, int _len);
	/**
	*  \brief Инициализация кадров
	*
	*
	*/
	void init_frame(BYTE_ARRAY _frame);
	/**
	*  \brief Установка псп
	*
	*
	*/
	void set_psp(BYTE_ARRAY _psp);
	/**
	*  \brief Установка кадра
	*
	*
	*/
	void set_frame(QString filename);
	/**
	*  \brief Установка режима
	*
	*
	*/
	void setMode(QString _mode);
	/**
	*  \brief Установка параметров режима
	*
	*
	*/
	void setModeParams(QList<int> _params);

  boost::shared_ptr<FrameThread> frame_thread;
};

typedef FRAMEModule SFRAMEModule;