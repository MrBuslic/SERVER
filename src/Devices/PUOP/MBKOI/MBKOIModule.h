#pragma once
#include "hwmodule.h"

class MBKOI_Err : public std::exception
{
public:

	MBKOI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};


class MBKOIModuleDevice : public HWMezonine
{

public:
	MBKOIModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr)
	{
		init();
	}
	~MBKOIModuleDevice()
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
    void SetInfoOutput(bool ch1, bool ch2, bool ch3); // false == inverse output
    void LoadData(const QVariantList& data, int dataOffset);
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
	ViSession handler;
	ViSession base_handle;
	ViRsrc addr;
	int slot;
	QString base_name; 
	static const int max_buf_size = 256;
	friend class MBKOIModule;
};


class MBKOIModule : public Dereferencer<MBKOIModuleDevice>
{
private:
	MBKOIModule();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MBKOIModule>;
	static int getModelCode();
public:
	void connectExits(int exit1, int exit2);
	bool selfTest(const QString& device);
	static QString getNamePrefix() {return QString("МБКОИ");}
private:
	friend class MBASEModule;
};

SINGLETON_DEF(MBKOIModule);