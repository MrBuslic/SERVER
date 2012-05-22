#ifndef MSDEVICE_H
#define MSDEVICE_H

#include "hwmodule.h"


class MS_Err : public std::exception
{
public:
	MS_Err(const char* msg, int err_code = -1) : std::exception(msg), code(err_code){}
	int code;
};

class MSModuleDevice : public HWMezonine
{
public:
	MSModuleDevice(ViRsrc _addr) : HWMezonine(), addr(_addr)
	{
		init();
	}
	~MSModuleDevice()
	{
		deinit();
	}
	void set_slot(int _slot);
	void init();
	void deinit();
	void set_host(ViSession handle, QString _base_name);
	void format_message(const char* msg, int err_code);

	QString get_base_name() const
	{
		return base_name;
	}
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}
	int queryTime();
private:
	ViSession handler;
	ViSession base_handle;
	int slot;
	ViRsrc addr;
	QString base_name;
	ViStatus stat;

	//static consts go here
	static const int max_buf_size = 255;
	friend class MSModule;

};

class MSModule : public Dereferencer<MSModuleDevice>
{
private:
	MSModule();

	friend struct Loki::CreateUsingNew<MSModule>;
	friend class MBASEModule;

	void format_message(const char* msg, int err_code);
	
public:
	static int getModelCode();

	static QString getNamePrefix() 
	{
		return "МС";
	}

	bool configureChan();

	bool configIRQ();

	bool configTimer();



public:
	bool selfTest(const QString& device);
};

SINGLETON_DEF(MSModule);


#endif