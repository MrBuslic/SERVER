#ifndef KPRD_DEV
#define KPRD_DEV

#include "OLSModule.h"
typedef QList<int> CHAN_LIST;

enum KPI_SYNC_CODE
{
	NIS = 5,
	NKR = 6,
	NKP = 7,
	NKL = 8,
	NVS = 9,
	OTS = 0,
	KS_KL = 17
};
enum KPI_KPI_CODE
{
	NIS_K         = 0x10,
	NK_K          = 0x0A,
	NPR_K         = 0x0B,
	KPI_B_SP    = 0x0C,
	KPI2_B_KPI1 = 0x0D,
	NKR_K         = 0x0E
};

enum OLS2_SPEED
{
	VERY_LOW  = 1500,
	LOW       = 1290,
	MID       = 1000,
	FAST      = 710,
	VERY_FAST = 500,
	LIT       = 50
};

enum OLS2_CHANNELS
{
	FREQ_P_CLOCK    = 0,
	FREQ_P_DATA     = 1,
	FREQ_P_ENABLE   = 2,


	FREQ_0_CLOCK    = 8,
	FREQ_0_DATA     = 9,
	FREQ_0_ENABLE   = 10,

	FREQ_1_CLOCK    = 16,
	FREQ_1_DATA     = 17,
	FREQ_1_ENABLE   = 18,

	KPI_P           = 24,
	KPI_0           = 25,
	KPI_1           = 26,
	KPI_R           = 27,

	ATTEN_1_1       = 32,
	ATTEN_1_2       = 33,
	ATTEN_1_4       = 34,
	ATTEN_1_8       = 35,
	ATTEN_1_16      = 36,
	ATTEN_1_32      = 37,

	ATTEN_2_1       = 38,
	ATTEN_2_2       = 39,
	ATTEN_2_4       = 40,
	ATTEN_2_8       = 41,
	ATTEN_2_16      = 42,
	ATTEN_2_32      = 43,

	MNA2_PLUS_U     = 48,
	MNA1_MINUS_U    = 49,
	MNA1_PLUS_U     = 50,
	MNA2_MINUS_U    = 51
};

struct KPI
{
	///номер искажаемого разряда
	unsigned char nr;
	///значение поля 4 синхропосылки для пк1 пк2
	unsigned char nkl;
	///значение поля 3 синхропосылки
	unsigned char nkp;
	unsigned char nvs;
	unsigned char schzk[10];
	unsigned char nk;
	unsigned char pr;
	unsigned char sync[16];
	char* speed;
	char* len;
};

class KPRD_Err : public std::exception
{
public:

	KPRD_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};



class KPRDModuleDevice : public HWDevice
{
public:
	
	KPRDModuleDevice(ViRsrc _addr);

	void set_channels(const Chan_group& chan_group);
	void init();
	
	bool set_input_freq(float _freq);
	float get_input_freq();

	void form_kpi_channels(unsigned char kpi_arr[16]);
	void form_kpi_din_channels(unsigned char kpi_arr[16], int start_power, bool incr);
	void form_freq_chan_groups(int code_0, int code_1, int code_p);
	void form_list_one_num(int num, int start_chan, int stop_chan, CHAN_LIST& chan_list)
	{
		int st_chan = start_chan; 
		for (int i = 0; i <= stop_chan - st_chan; i++)
		{
			if(num & (1 << i))
				chan_list.push_back(OLS2_CHANNELS(i+st_chan));
		}
	}

	
	QMap<QString, QString> addr_map;
	
	bool toggle_ant(const CHAN_LIST& channels);

	void set_kprd_freq(int code_0, int code_1, int code_p);
	void set_kprd_power(int _power);
	
	void vch_sync(QString com_chan_mnem);
	void vch_autosync(QString com_chan_mnem, int k);
	void vch_message(unsigned char* msg);
	void vch_kpi1(unsigned int _word, bool _si);
	void vch_kpi2(unsigned int _word, int mkpi2, bool _si = false);
	void vch_rkn(unsigned int _word);
	void vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2);
	
	void add_channels(Chan_group& _group, int n = 0);
	void vydat_kprd(OLS2_CHANNELS chan);
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
private:
	void format_message(const char* msg, int err_code) const;
	void throw_error(int stat);
	OLS2_CHANNELS make_isk(bool val, int byte_num, int bit_num) const
	{
		return (val ^ ((byte_num*8 + bit_num) == kpi.nr)) ? KPI_1 : KPI_0;
	}


private:
	KPI kpi;

	Chan_group ant_group;
	Chan_group power_group;
	Chan_group freq_group;
	Chan_group kpi_group;
	Chan_group kpi_din_group;

	friend class KPRDModule;
	static const int max_buf_size = 256;
	int cur_ols_freq;
	int cur_kprd_power;

};

#endif