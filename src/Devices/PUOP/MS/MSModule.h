#ifndef MSDEVICE_H
#define MSDEVICE_H

#include "hwmodule.h"
#include <QObject>


class MS_Err : public std::exception
{
public:
	MS_Err(const char* msg, int err_code = -1) : std::exception(msg), code(err_code){}
	int code;
};

class MSModuleDevice : public HWMezonine
{
public:
	enum channel
	{
		CH_ALL = 0,
		CH_1,
		CH_2,
		CH_3,
		CH_4
	};

	enum syncSlope
	{
		SLOPE_UP = 0,  // TODO: confirm
		SLOPE_DOWN = 1 // TODO: confirm
	};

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
	
	void allow_input(bool allowFlag);
	void set_input(channel chan, syncSlope slope, bool startTimer, bool translateOut);

	void start(bool autoReset);

	void config_IRQ(channel chan, bool state);
	void reset_IRQ();
	bool is_ready(channel chan);
	
	long long int getTime(channel chan);
	int  queryTime(channel chan); // toProtocol
	//void waitForMeasurement();
	//void setMeasurementReady();

private:
	ViSession base_handle;
	int slot;
	ViRsrc addr;
	QString base_name;
	ViStatus stat;

	HANDLE hWaitSignal;

	//static consts go here

	// максимальное время ожидания результата измерения
	static const int measurement_timeout = 1500; //INFINITE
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
	void RenewDevices();
	static QString getNamePrefix() 
	{
		return "МС";
	}

	bool selfTest(const QString& device);
};

SINGLETON_DEF(MSModule);


#endif