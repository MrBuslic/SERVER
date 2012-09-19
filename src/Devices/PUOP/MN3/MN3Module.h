#pragma once
#include "hwmodule.h"
#include <QTimer>
class MN3_Err : public std::exception
{
public:

	MN3_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class I_Err : public std::exception
{
public:
	I_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MN3ModuleDevice : public QObject, public HWMezonine
{
	Q_OBJECT
public:
	MN3ModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr)
	{
		init();
	}
	~MN3ModuleDevice()
	{
		deinit();
	}
	void init();
	void reset();
	void deinit();
	void set_host(ViSession handle, QString _base_name);
	void start_measuring();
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
	void get_currents(QVariantList& currents);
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
	static const int sample_count = 500000;
	static const int voltage_level = 24;
	static const int interval_min = 150;
	static const int interval_max = 250;
	static const int chan_interval = 10;
	bool received_flag;
	bool time_ended;
	friend class MN3Module;
	QTimer timeout_timer;
};


class MN3Module : public Dereferencer<MN3ModuleDevice>
{
private:
	MN3Module();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MN3Module>;
public:
	bool selfTest(const QString& device);
	static int getModelCode();
	static QString getNamePrefix() {return "МН3И";}
	void RenewDevices();
private:
	friend class MBASEModule;
};

SINGLETON_DEF(MN3Module);