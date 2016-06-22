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


class FrameThread : public QThread
{
public:
	FrameThread();
	~FrameThread();
	void set_ols(int i, boost::shared_ptr<OLSModuleDevice> _ols)
	{
		ols_map[i] = _ols;
	}
	void run();
	void modify_frame(BYTE_ARRAY _frame);
	void modify_string(int str_num, Chan_group& chan_group);
	void turn_on();
	void turn_off();
	///Выдача группы каналов через ОЛС
	void set_channels(int i, const Chan_group& chan_group);  
	void first_trig();
	void setModeParams(QList<int> _params)
	{
		params = _params;
		frame_group0 = boost::shared_ptr<Chan_group>(new Chan_group(FRAME_TRIG_1,	    FRAME_D_4,		(params[1]+params[26])*8*params[27],		true));
		frame_group1 = boost::shared_ptr<Chan_group>(new Chan_group(FRAME_TRIG_1,	    FRAME_D_4,		(params[1]+params[26])*8*params[27],		true));
	}
	void setMode(QString _mode)
	{
		mode = _mode;
	}
	void set_loop_frames(QList<BYTE_ARRAY> _loop_frames)
	{
		frame_mutex.lock();
		loop_frames = _loop_frames;
		frame_mutex.unlock();
	}
public:
	QMutex frame_mutex;
private:
	///Список зависимых устройств
	QMap<int,boost::shared_ptr<OLSModuleDevice> > ols_map;
	QList<int> params;
	bool new_frame;
	bool on;
	QString mode;
	///Группа каналов для имитации кадра
	boost::shared_ptr<Chan_group> frame_group0;  
	boost::shared_ptr<Chan_group> frame_group1; 
	Chan_group trig_group;
	BYTE_ARRAY frame;
	QList<BYTE_ARRAY> loop_frames;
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

enum BKOI_FRAME_IMIT_REZH
{
	SHPK_REZH = 0,
	UPK_REZH = 1,
	FKPCH_REZH = 2
};


class BKOI_FrameModule
{
protected:
	BKOI_FrameModule() : shpk_frames_count(0), upk_frames_count(0) { bkoi_thr = boost::shared_ptr<BKOI_Frame_Thread>(new BKOI_Frame_Thread()); }
private:
	///Список зависимых устройств
	typedef QMap<int,boost::shared_ptr<OLSModuleDevice> > DEV_MAP;
	DEV_MAP dev_map_shpk;
	DEV_MAP dev_map_upk;
	friend struct Loki::CreateUsingNew<BKOI_FrameModule>;
	int shpk_frames_count;
	int upk_frames_count;
	bool cycle;

	static const int FRAMES_BY_OLS = 50;
	class BKOI_Frame_Thread : public QThread
	{
	public:
		BKOI_Frame_Thread() : QThread() { setObjectName("bkoi_thr"); }
		DEV_MAP dev_map_shpk;
		DEV_MAP dev_map_upk;
		int shpk_frames_count;
		int upk_frames_count;
		bool cycle;
		bool work;
	protected:
		void run();
	};
	boost::shared_ptr<BKOI_Frame_Thread> bkoi_thr;
public:
	void set_cycle(bool _cycle);
	///Установка связи между именем устройства и его номером
	void set_dev_num_shpk(int i, boost::shared_ptr<HWDevice> _dev);
	void set_dev_num_upk(int i, boost::shared_ptr<HWDevice> _dev);
	bool load_frame_shpk(QString filename, bool _r);
	bool load_frame_upk(QString filename, bool _r);
	void setUout(double Uout);
	void start_imit();
	void stop_imit();
	void reset_imitator(bool shpk);
	bool set_frames_count(int _count, bool shpk);
	int opr_sost();
};

SINGLETON_DEF(BKOI_FrameModule);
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
	void format_message(const char* msg, int err_code);
	BYTE_ARRAY read_frame(QString filename);
	friend struct Loki::CreateUsingNew<FRAMEModule>;
	BYTE_ARRAY frame;
	BYTE_ARRAY out_frame;
	BYTE_ARRAY psp;
	FrameDataIncluder data_includer;
	void add_psp();
	bool running;
	///Список зависимых устройств
	typedef QMap<int,boost::shared_ptr<OLSModuleDevice> > DEV_MAP;
	DEV_MAP dev_map;
	QList<int> params;
	bool add_psp_flag;
public:
	///Установка связи между именем устройства и его номером
	void set_dev_num(int i, boost::shared_ptr<HWDevice> _dev);
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	void start_imit();
	void stop_imit();
	void set_psp_add(bool _on)
	{
		add_psp_flag = _on;
	}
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

	void set_schbk(int SCHBK);
	void clear_schbk();
	TESTABLE void set_schbi(QVariantList SCHBI);
	TESTABLE void set_kvit(int _kvit, int line_num = 2);
	void clear_kvit(int line_num = 2);
	void set_inf(BYTE_ARRAY inf_cbk, int _len);
	void set_sp(BYTE_ARRAY sp, int _len);
	void init_frame(BYTE_ARRAY _frame);
	void set_psp(BYTE_ARRAY _psp);
	void set_frame(QString filename);


	void setMode(QString _mode);
	void setModeParams(QList<int> _params);

  boost::shared_ptr<FrameThread> frame_thread;
};
SINGLETON_DEF(FRAMEModule);
