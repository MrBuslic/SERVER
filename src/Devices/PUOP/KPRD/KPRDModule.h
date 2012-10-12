#pragma once
#include "KPRDModuleDevice.h"

#include "OmnibusKPI.h"


class KPRDModule : public Dereferencer<KPRDModuleDevice>
{
private:
	KPRDModule()
	{
		AddDevice<KPRDModuleDevice>("КПРД", "0");
		mbk2_ant["МНА1_минус_У"] = MNA1_MINUS_U;
		mbk2_ant["МНА1_плюс_У"] = MNA1_PLUS_U;
		mbk2_ant["МНА2_минус_У"] = MNA2_MINUS_U;
		mbk2_ant["МНА2_плюс_У"] = MNA2_PLUS_U;
		
		kpi_freq["ОМ"] = VERY_LOW;
		kpi_freq["М"] = LOW;
		kpi_freq["Н"] = MID;
		kpi_freq["Б"] = FAST;
		kpi_freq["ОБ"] = VERY_FAST;

		kpi_length["Н"] = 256;
		kpi_length["У"] = 192;
		kpi_length["К"] = 64;

		kpi_sync_code["НИС"] = NIS;
		kpi_sync_code["НКР"] = NKR;
		kpi_sync_code["НКП"] = NKP;
		kpi_sync_code["НКЛ"] = NKL;
		kpi_sync_code["НВС"] = NVS;
		kpi_sync_code["ОТС"] = OTS;
		kpi_sync_code["ОШ_КС_КЛ"] = KS_KL;

		kpi_kpi_code["НИС"] = NIS_K;
		kpi_kpi_code["НК"] = NK_K;
		kpi_kpi_code["НПР"] = NPR_K;
		kpi_kpi_code["КПИ_ДО_СП"] = KPI_B_SP;
		kpi_kpi_code["КПИ2_ДО_КПИ1"] = KPI2_B_KPI1;
		kpi_kpi_code["НКР"] = NKR_K;

	}
	friend struct Loki::CreateUsingNew<KPRDModule>;

	QMap<QString, OLS2_CHANNELS> mbk2_ant;
	QMap<QString, OLS2_SPEED> kpi_freq;
	QMap<QString, int> kpi_length;
	QMap<QString, KPI_SYNC_CODE> kpi_sync_code;
	QMap<QString, KPI_KPI_CODE> kpi_kpi_code;

	boost::shared_ptr<OmnibusKPI> omnibusKPI;
	unsigned int schbk;
public:
	void setTransport(OMNIBUSModule* omni)
	{
		omnibusKPI = boost::shared_ptr<OmnibusKPI>(new OmnibusKPI(omni));
	}
	KPI_SYNC_CODE getKPI_SYNC_code(const QString& SOM) const
	{
		QMap<QString, KPI_SYNC_CODE>::const_iterator itr = kpi_sync_code.constFind(SOM);
		if(itr == kpi_sync_code.constEnd())
			throw std::exception("Неверное наименование режима");
		return *itr;
	}
	KPI_KPI_CODE getKPI_kpi_code(const QString& SOM) const
	{
		QMap<QString, KPI_KPI_CODE>::const_iterator itr = kpi_kpi_code.constFind(SOM);
		if(itr == kpi_kpi_code.constEnd())
			throw std::exception("Неверное наименование режима");
		return *itr;
	}

	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "КПРД";
	}
	bool switch_on();
	bool switch_off();
	void RenewDevices(){}
	bool set_kprd_power(int _power);
	bool toggle_ant(QString ANT);
	bool set_kprd_freq(int code_0, int code_1, int code_p);
	bool set_kpi_freq(QString _freq);
	bool set_kpi_length(QString _length);
	void set_nr(unsigned char _nr)
	{
		(**this)->kpi.nr = _nr;
	}
	void set_nkl(unsigned char _nkl)
	{
		(**this)->kpi.nkl = _nkl;
	}
	void set_nkp(unsigned char _nkp)
	{
		(**this)->kpi.nkp = _nkp;
	}
	void set_nvs(unsigned char _nvs)
	{
		(**this)->kpi.nvs = _nvs;
	}
	void set_schzk(unsigned short s1, unsigned short s2, unsigned short s3, unsigned short s4, unsigned short s5)
	{
		unsigned short tmp_arr[5];
		tmp_arr[0] = s1;
		tmp_arr[1] = s2;
		tmp_arr[2] = s3;
		tmp_arr[3] = s4;
		tmp_arr[4] = s5;
		memcpy((**this)->kpi.schzk, tmp_arr, 10);
	}
	void set_nk(int _nk)
	{
		(**this)->kpi.nk = _nk;
	}
	/////////////////////////////
	unsigned char get_nr()
	{
		return (**this)->kpi.nr;
	}
	unsigned char get_nkl()
	{
		return (**this)->kpi.nkl;
	}
	unsigned char get_nkp()
	{
		return (**this)->kpi.nkp;
	}
	unsigned char get_nvs()
	{
		return (**this)->kpi.nvs;
	}
	int get_nk()
	{
		return (**this)->kpi.nk;
	}
	char* get_len()
	{
		return (**this)->kpi.len;
	}
	char* get_speed()
	{
		return (**this)->kpi.speed;
	}
	///////////////////////////////
	bool vch_sync(QString com_chan_mnem);
	bool vch_autosync(QString com_chan_mnem, int k);
	void send_message(BYTE *MESSAGE, BYTE *Kvit, BYTE **SCHBK);
	bool vch_kpi1(unsigned int _word, bool _si);
	bool vch_kpi2(unsigned int _word, int mkpi2, bool _si = false);
	bool vch_rkn(unsigned int _word);
	bool vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2);
	int getPUPS();
	QVariantList getKPI();
	unsigned int getSCHBK();
	void setSCHBK(unsigned int _schbk);
};
SINGLETON_DEF(KPRDModule);