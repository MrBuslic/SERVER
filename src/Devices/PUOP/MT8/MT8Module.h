#pragma once
#include "hwmodule.h"

class MT8_Err : public std::exception
{
public:

	MT8_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MT8ModuleDevice : public HWMezonine
{
public:
	MT8ModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr)
	{
		init();
	}
	~MT8ModuleDevice()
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
	int get_slot()
	{
		return slot;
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
	ViReal64* GetData();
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
	QString base_name;
	static const int max_buf_size = 256;

	friend class MT8Module;
};


class MT8Module : public Dereferencer<MT8ModuleDevice>
{
private:
	MT8Module();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MT8Module>;
public:
	bool selfTest(const QString& device);
	void RenewDevices();
	bool checkCBKtelemetry();
	static int getModelCode();
	static QString getNamePrefix() {return "МТ8-4Л";}

private:
	friend class MBASEModule;

};

SINGLETON_DEF(MT8Module);


