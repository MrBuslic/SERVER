#pragma once
#include "hwmodule.h"

/*!
* \brief
* Класс исключений, генерируемых МДС
* 
*/
class MDS_Err : public std::exception
{
public:
	/*!
	 * \brief
	 * Конструктор исключения
	 * 
	 * \param msg
	 * Описание возникшей ошибки
	 * 
	 * \param err_code
	 * Код ошибки, возвращённый драйвером
	 * 
	 */
	MDS_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class MDSModuleDevice : public HWMezonine
{
public:
	MDSModuleDevice(ViRsrc _addr) : HWMezonine(_addr)
	{
		init();
	}
	~MDSModuleDevice()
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
	unsigned int GetTelemetry(const unsigned int mask = 0xFFFFFFFF);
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
	int slot;
	QString base_name;
	static const int max_buf_size = 256;

	friend class MDSModule;
#ifdef TEST_ENV
public:
	static int telemetry_test;
#endif
};


class MDSModule : public Dereferencer<MDSModuleDevice>
{
private:
	MDSModule();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MDSModule>;
public:
	bool selfTest(const QString& device);
	bool checkCBKtelemetry();
	void RenewDevices();
	static int getModelCode();
	static QString getNamePrefix() {return "МДС32";}

private:
	friend class MBASEModule;

};

SINGLETON_DEF(MDSModule);


