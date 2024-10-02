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
	MBK_D0 = 0,
/*	MBK_D1 = 1,
	MBK_D2 = 2,
	MBK_D3 = 3,
	MBK_D4 = 4,
	MBK_D5 = 5,
	MBK_D6 = 6,
	MBK_D7 = 7,

	MBK_ADR0 = 9,
	MBK_ADR1 = 10,
	MBK_ADR2 = 11,
	MBK_ADR3 = 12,
	MBK_ADR4 = 13,

	MBK_NSMA = 15,
	MBK_ZP = 16,
	MBK_CHT = 17,
	MBK_SI1 = 18,
	MBK_ISH = 19,

	ZAPR_0 = 21,
	ZAPR_1 = 22,
	*/
	MBK_END_CHAN = 64
};
class MBK02_Err : public std::exception
{
public:

	MBK02_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

struct Detect
{
	Detect() : High(false), Low(false){}
	bool High;
	bool Low;
};

#define OLS_MAX_PERIOD_READ 4194304

class MBK02ModuleDevice : public HWDevice
{
public:
	
	MBK02ModuleDevice(ViRsrc _addr);

	void set_channels(const Chan_group& chan_group);
	void init();
	void deinit(){}
	void set_length(int _len)
	{
		len = _len;
	}
	void set_PK(QString _PK)
	{
		PK = _PK;
	}
	void process_file(QString _file_name);
	void send_data(int subaddr, int data);
	int receive_data(int subaddr);
	void start_register(uint periods_to_receive = OLS_MAX_PERIOD_READ);
	void stop_register(uint expected_periods = 0);
//	void start_register();
//	void stop_register();
	void get_stat(int& _counter_0, int& _counter_1);
	QString get_word();
	int get_n();
	CHAN_LIST list_from_byte(int byte);
	CHAN_LIST addr_from_int(int addr);
	bool set_input_freq(float _freq);
	float get_input_freq();
	QMap<QString, QString> addr_map;
	QMap<QString, int> mbk_chans;
	VERY_LONG chans_to_mask(CHAN_LIST tmp_list);
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
private:
	void format_message(const char* msg, int err_code) const;
	void throw_error(int stat);

	CHAN_LIST get_chan(QString mnemo);


private:
	int len;
	int counter_0;
	int counter_1;
	QString reg_word;
	int n;
	QString PK;
	Chan_group mbk_group;
	friend class MBK02Module;
	double mbk_speed;
	bool logging;
	static const int max_buf_size = 256;
	static const int SEND_PERIODS = 23;
	static const int RECEIVE_PERIODS = 27;
	static const int CHANNELS_SHIFT = 32;
	double cur_ols_freq;
	typedef QList<Detect> AWAITED_FRAME;
	QList<AWAITED_FRAME> awaited;
};

#endif