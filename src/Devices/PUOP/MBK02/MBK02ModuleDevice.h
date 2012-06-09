#ifndef MBK02_DEV
#define MBK02_DEV

#include "OLSModule.h"
typedef QList<int> CHAN_LIST;

enum OLS1_SPEED
{
	MBK_VERY_LOW  = 1500,
	MBK_LOW       = 1290,
	MBK_MID       = 1000,
	MBK_FAST      = 690,
	MBK_VERY_FAST = 500,
	MBK_LIT       = 50
};

enum OLS1_CHANNELS
{
	STUB = 0
};

class MBK02_Err : public std::exception
{
public:

	MBK02_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};



class MBK02ModuleDevice : public HWDevice
{
public:
	
	MBK02ModuleDevice(ViRsrc _addr);

	void set_channels(const Chan_group& chan_group);
	void init();
	
	bool set_input_freq(float _freq);
	float get_input_freq();
	QMap<QString, QString> addr_map;
	
private:
	void format_message(const char* msg, int err_code) const;
	void throw_error(int stat);
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}

private:

	friend class MBK02Module;
	static const int max_buf_size = 256;
	int cur_ols_freq;
};

#endif