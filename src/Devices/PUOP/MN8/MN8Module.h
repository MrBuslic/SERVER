#pragma once
#include "hwmodule.h"
#include <QTimer>
class MN8_Err : public std::exception
{
public:

	MN8_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class AI_Err : public std::exception
{
public:
	AI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MN8ModuleDevice : public QObject, public HWMezonine
{
	Q_OBJECT
public:
	MN8ModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr), voltage_level(22)
	{
		init();
		connect(&timeout_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
	}
	~MN8ModuleDevice()
	{
		deinit();
	}
	void init();
	void reset(bool one_peroid = false);
	void deinit();
	void set_host(ViSession handle, QString _base_name);
	void start_measuring(bool one_peroid = false);
	void stop_measuring();
	void set_slot(int _slot)
	{
		slot = _slot;
	}

	ViSession get_base_handler() const
	{
		return base_handle;
	}
	QString get_base_name() const
	{
		return base_name;
	}
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}
	void set_received_flag(bool _flag)
	{
		received_flag = _flag;
	}
	bool get_received_flag()
	{
		return received_flag;
	}
	bool get_time_ended()
	{
		return time_ended;
	}
	bool check_data(QList<int>& plus_chan, QList<int>& minus_chan);
	double get_chan_val(int ch_num);
	QStringList get_err_list()
	{
		return err_list;
	}
	void set_voltage_level(int _level)
	{
		voltage_level = _level;
	}
public slots:
	void timer_timeout();
private:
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

private:
	ViSession base_handle;
	ViRsrc addr;
	int slot;
	ViUInt16 frame_width;
	QString base_name;
	boost::shared_array<ViReal64> received_data;
	static const int max_buf_size = 256;
	static const int sample_count = 2000;
	int voltage_level;
	static const int interval_min = 150;
	static const int interval_max = 250;
	static const int chan_interval = 10;
	bool received_flag;
	bool time_ended;
	friend class MN8Module;
	QTimer timeout_timer;
	QStringList err_list;
};


class MN8Module : public Dereferencer<MN8ModuleDevice>
{
private:
	MN8Module();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MN8Module>;

public:
	bool selfTest(const QString& device);
	void RenewDevices();
	static int getModelCode();
	static QString getNamePrefix() {return "МН8И";}


private:
	friend class MBASEModule;
};

SINGLETON_DEF(MN8Module);