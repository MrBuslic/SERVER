#pragma once
#include "hwmodule.h"
#include "MBASEModule.h"
#include <QVariantMap>
#include "etalons_reader.h"
#include <numeric>
#ifdef TEST_ENV
#include <bitset>
#endif
class OSC5_Err : public std::exception
{
public:
	OSC5_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class OSC5ModuleDevice : public HWMezonine
{
public:
	OSC5ModuleDevice(ViRsrc _addr) : HWMezonine(), path_to_etalons(QCoreApplication::applicationDirPath()+"/etalon_tables.ini"), addr(_addr)
	{
		init();
	}
	~OSC5ModuleDevice()
	{
		deinit();
	}
	void init();

	void deinit();
	void set_host(ViSession handle, QString _base_name);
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
	ViSession get_base_handler()
	{
		return base_handle;
	}
	QString get_base_name()
	{
		return base_name;
	}
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
	enum channels {CH_1,CH_2,CH_BOTH};
	enum sources {PROGRAM,CHAN_1,CHAN_2,CH_SV,SYNCH_VX};
	///Запускающее событие: фронт, срез
	enum events {PULSE_FRONT,PULSE_TAIL};
	//enum generators {INT_GEN,INT_GEN_OCH_VIX,EXT_GEN,EXT_GEN_OCH_VIX};
	/*
	 * 0 - данных нет, идет процесс измерения;
	 * 1 – измерение завершено, данные в 1-ом канале готовы для считывания;
	 * 2 - измерение завершено, данные во 2-ом канале готовы для считывания;
	 * 3 - измерение завершено, данные в обоих каналах готовы для считывания.
	 */
	enum channels_state {NO_CH_DATA, CH1_READY, CH2_READY, BOTH_READY};
	enum state {OFF,ON};
	/* Cписок всех параметров:
	 * 0 - ZERO_LEVEL - Уровень лог. "0"
	 * 1 - HIGH_LEVEL - Уровень лог. "1"
	 * 2 - PULSE_WIDTH - Длительность импульса
	 * 3 - PULSE_RT - Длительность фронта (RT - RISE TIME)
	 * 4 - PULSE_FT - Длительность среза (FT - FALL TIME)
	 * 5 - N_RT - дискрет начала фронта
	 * 6 - N_FT - дискрет начала среза
	 */
	enum par_name{ZERO_LEVEL,HIGH_LEVEL,N_RT,N_FT,PULSE_WIDTH,PULSE_RT,PULSE_FT};
	typedef QMap<par_name, QVariant> par_map;
	void startMeasure();
	void stopMeasure();
	
	void setConfig(channels ch, state ch_stat, ViReal64 range, ViReal64 dt, ViReal64 time, ViReal64 delay);
	void setConfigTrigger(bool master, sources source, events ev, ViReal64 lvl);
	void readWaveform(ViInt16 ch,ViPReal64 t0,ViPReal64 dt,ViInt32 size,ViPReal64 buff);
	bool statusReady(int chs);
	//Алгоритм расчета параметров импульсов 
	par_map calculateValues(ViPReal64 buff, double dt, double wait_time , int count,  bool fix_lvls = false, double min_time = 1e-6);
	static int getIndexForLvl(int bg_ind, int en_ind, double lvl, ViPReal64 buff, bool greater = true);
	OSC5ModuleDevice::par_map readOSC5Vals(int channel, double delay, double dt, float measure_delay, const ViInt32 pulse, QString name);
	QString compareGeneralEtalons(par_map calc_values, QString table_name, QString sub_name, int vx, bool need_pulse_width = true, double dt = 0.0, bool need_clock_time = false);
	QString calcDelay(par_map pulse_values, int ti_n, double dt, ViInt32 size, double lvl, int vx, QString table_name, QString sub_name, bool rise=true);
	const QString path_to_etalons;

private:
	double meanValue(int bg_ind, int en_ind, ViPReal64 buff);
	ViSession base_handle;
	ViRsrc addr;
	int slot;
	QString base_name;
	static const int max_buf_size = 256;

	friend class OSC5Module;
};


class OSC5Module : public Dereferencer<OSC5ModuleDevice>
{
private:
	OSC5Module();

	friend struct Loki::CreateUsingNew<OSC5Module>;
	
public:
	static int getModelCode();
	bool selfTest(const QString& device);
	static QString getNamePrefix(){return "ОСЦ5";}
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