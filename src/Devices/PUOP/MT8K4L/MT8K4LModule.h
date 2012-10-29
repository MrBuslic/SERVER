#pragma once
#include "hwmodule.h"


class MT8K4L_Err : public std::exception
{
public:

	MT8K4L_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MT8K4LModuleDevice : public HWMezonine
{
public:
	MT8K4LModuleDevice(ViRsrc _addr) : HWMezonine(_addr)
	{
		init();
	}
	~MT8K4LModuleDevice()
	{
		deinit();
	}
	void init();
	void deinit();
	void set_host(ViSession handle, QString _base_name);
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
	static const int max_buf_size = 256;

	friend class MT8K4LModule;
};


class MT8K4LModule : public Dereferencer<MT8K4LModuleDevice>
{
private:
	MT8K4LModule();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MT8K4LModule>;
public:
	bool selfTest(const QString& device);
	void RenewDevices();
	static int getModelCode();
	static QString getNamePrefix() {return "МТ8-4Л";}

private:
	friend class MBASEModule;

};

SINGLETON_DEF(MT8K4LModule);


