#include "KPRDModuleDevice.h"
#include "SCHWARZModule.h"

#ifdef MBK02_SERVER
#include "MBK02Module.h"
#endif

#pragma warning (push, 0)
extern "C"
{
#include "mkpa.h"
}
#include <bitset>
#pragma warning (pop)

#include <QTime>

KPRDModuleDevice::KPRDModuleDevice(ViRsrc _addr) :	HWDevice(), 
										ant_group	 (MNA2_PLUS_U,	    MNA2_MINUS_U,	1,    false),
										power_group	 (ATTEN_1_1,		ATTEN_2_32,		1,    true), 	
										freq_group	 (FREQ_P_CLOCK,	    FREQ_1_ENABLE,	54,   true),
										kpi_group	 (KPI_P,			KPI_R,			2500,  false),
										kpi_din_group(KPI_P,			ATTEN_2_32,		5001, true),
										kpi_tech_group(KPI_P,			KPI_R,		    2500, true)
{
	// FIXME: Oleg: use boost::assign
	mbk2_ant["МНА1_минус_У"] = MNA1_MINUS_U;
	mbk2_ant["МНА1_плюс_У"] = MNA1_PLUS_U;
	mbk2_ant["МНА2_минус_У"] = MNA2_MINUS_U;
	mbk2_ant["МНА2_плюс_У"] = MNA2_PLUS_U;

	kpi_device_kprd = true;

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

	kpi_type_code["КПИ1_У"] = KPI1_U;
	kpi_type_code["КПИ1_В"] = KPI1_W;
	kpi_type_code["КПИ1_П"] = KPI1_P;
	kpi_type_code["РКН1"] = RKN1;
	kpi_type_code["РКН2"] = RKN2;
	kpi_type_code["КПИ2_ИС"] = KPI2_IS;
	kpi_type_code["КПИ2_КС"] = KPI2_KS;


	kpi_din_group.set_mask(Chan_group::form_mask(KPI_P, KPI_R) | Chan_group::form_mask(ATTEN_1_1, ATTEN_2_32));
	kpi_group.set_channels(KPI_P);
	kpi.pause_cycles = 0;
	kpi.len = "Н";
	kpi.nk = 0;
	kpi.nkl = 0;
	kpi.nkp = 0;
	kpi.nr = 0xFF;
	kpi.nvs = 0;
	kpi.pr = 0;
	kpi.duty = 2;
	kpi.speed = "Н";
	freq_group.set_channels(QList<int>() << FREQ_P_ENABLE << FREQ_0_ENABLE << FREQ_1_ENABLE);
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());

}

bool KPRDModuleDevice::set_kpi_length(QString _length)
{
	if (kpi_length.find(_length) == kpi_length.end())
		throw std::exception("Неверное наименование длины");
	kpi.len = _length;
	kpi_group.set_periods(kpi_length[_length]);
	return true;
}

void KPRDModuleDevice::set_channels(const Chan_group& chan_group, int _cycles)
{
	ols()->set_channels(chan_group, false, _cycles);
}

void KPRDModuleDevice::init()
{
	ols()->kprd_init(MID*1e-6f);
	ols()->set_mask(ant_group.get_mask()[0] | power_group.get_mask()[0] | freq_group.get_mask()[0] | kpi_group.get_mask()[0]);
	kpi_group.set_channels(KPI_P);
	freq_group.set_channels(CHAN_LIST() << FREQ_0_ENABLE << FREQ_1_ENABLE << FREQ_P_ENABLE);
	add_channels(ant_group);
	set_channels(ant_group);
}

void KPRDModuleDevice::deinit()
{
}

void KPRDModuleDevice::format_message(const char* msg, int err_code) const
{
	char tmp[max_buf_size] = {0};
//	unols_error_message (handler, err_code, tmp);   // FIXME: Oleg
	throw KPRD_Err((boost::format(msg) % err_code % "").str().c_str(), err_code);
}
bool KPRDModuleDevice::set_input_freq(float _freq)
{
	const double min_razr = 1e-6;
	float freq = ols()->set_ols_freq(_freq);
	cur_ols_freq = freq;
	return (((_freq*min_razr) - min_razr) <= freq) && ((_freq*min_razr) + min_razr) >= freq;
}

void KPRDModuleDevice::vydat_kprd(OLS2_CHANNELS chan) 
{
		kpi_group.set_channels(chan);
		add_channels(ant_group);
		set_channels(ant_group);
}
void KPRDModuleDevice::form_kpi_din_channels(unsigned char kpi_arr[16], int start_power, bool incr)
{
	int power_step = incr?1:-1;
	cur_kprd_power = start_power;
	CHAN_LIST chan_list;
	kpi_group.clear_channels();
	kpi_group.set_channels(CHAN_LIST() << KPI_P);
	kpi_din_group.set_periods(2500);
	// FIXME: Oleg: magic -> static const 
	for (int k = 0; k < 2500; k++)//циклограмма мощности
	{
		if (!(k%100))//на каждом 100-м такте
		{
			chan_list.clear();
			cur_kprd_power += power_step;
			CHAN_LIST chan_list;
			int first_atten = 45;
			int second_atten=0;
			if (cur_kprd_power<45)
			{
				first_atten = cur_kprd_power;
			}else
			{
				second_atten = cur_kprd_power - 45;
			}
			form_list_one_num(first_atten, ATTEN_1_1, ATTEN_1_32, chan_list);
			form_list_one_num(second_atten, ATTEN_2_1, ATTEN_2_32, chan_list);
		}
		kpi_din_group.set_channels(chan_list, k);
		kpi_din_group.add_channels_mask(ant_group.get_data()[0]&ant_group.get_mask()[0], k);
		// FIXME: Oleg: magic -> static const 
		if (k < 2244)
			kpi_din_group.add_channels_mask(kpi_group.get_data()[0]&kpi_group.get_mask()[0], k);
	}
	const int kpi_n = 2244;//начало кпи последовательности

	int pause_n = kpi_n - kpi.pause_cycles*kpi.duty;
	int n=pause_n;

	for (; n<kpi_n; n+=kpi.duty)
	{
		kpi_group.set_channels(KPI_P, n-pause_n);
		kpi_din_group.add_channels_mask(kpi_group.get_data()[n-pause_n]&kpi_group.get_mask()[0], n);
	} 

	n=kpi_n;
	kpi_group.clear_channels();

	for (int i=0; i<16; i++)
	{
		for (int j=0; j<8; j++)
		{
			CHAN_LIST chan_list;
			std::bitset<8> val = (kpi_arr[i]);
			chan_list.push_back(make_isk(val[j], i, j));

			kpi_group.set_channels(chan_list, n-kpi_n);
			kpi_din_group.add_channels_mask(kpi_group.get_data()[n-kpi_n]&kpi_group.get_mask()[0], n);//слепляем мощность и кпи
			n++;
			kpi_group.set_channels(CHAN_LIST() << KPI_P, n-kpi_n);
			kpi_din_group.add_channels_mask(kpi_group.get_data()[n-kpi_n]&kpi_group.get_mask()[0], n);
			n++;
		}
	}
}

void KPRDModuleDevice::form_kpi_channels(unsigned char kpi_arr[16])
{
	kpi_group.clear_channels();
	kpi_group.set_periods(kpi_length[kpi.len]+(kpi.pause_cycles*kpi.duty));
	for (int ii = 0; ii<kpi.pause_cycles; ii++)
	{
		kpi_group.set_channels(KPI_P, kpi.duty*ii);
		add_channels(kpi_group, kpi.duty*ii);
	}
	int n=kpi.pause_cycles*kpi.duty;
	for (int i=0; i<16; i++)
	{
		std::bitset<8> val = (kpi_arr[i]);
		for (int j=0; j<8; j++)
		{
			kpi_group.set_channels(make_isk(val[j], i, j), n);
			add_channels(kpi_group, n);
			n++;
			kpi_group.set_channels(KPI_P, n);
			add_channels(kpi_group, n);
			n++;
		}
	}
}
void KPRDModuleDevice::form_freq_chan_groups(int code_0, int code_1, int code_p)
{
	int n = 0;
	// FIXME: Oleg: magic -> static const 
	for (int i=0; i<26; i++)
	{
		CHAN_LIST chan_list;
		//коды частот передаются вместе. здесь сборка пакета
		if(code_0 & (1 << (25-i)))
			chan_list.push_back(FREQ_0_DATA);
		if(code_1 & (1 << (25-i)))
			chan_list.push_back(FREQ_1_DATA);
		if(code_p & (1 << (25-i)))
			chan_list.push_back(FREQ_P_DATA);
		freq_group.set_channels(chan_list, n);
		add_channels(freq_group, n);
		n++;

		chan_list.push_back(FREQ_0_CLOCK);
		chan_list.push_back(FREQ_1_CLOCK);
		chan_list.push_back(FREQ_P_CLOCK);
		freq_group.set_channels(chan_list, n);
		add_channels(freq_group, n);
		n++;
	}

	CHAN_LIST chan_list;
	freq_group.set_channels(chan_list, n);
	add_channels(freq_group, n);
	n++;
	chan_list.push_back(FREQ_0_ENABLE);
	chan_list.push_back(FREQ_1_ENABLE);
	chan_list.push_back(FREQ_P_ENABLE);
	freq_group.set_channels(chan_list, n);
	add_channels(freq_group, n);
	n++;
	set_channels(freq_group);
	freq_group.set_channels(QList<int>() << FREQ_P_ENABLE << FREQ_0_ENABLE << FREQ_1_ENABLE);
}
void KPRDModuleDevice::throw_error(int stat)
{
	if (stat)
		format_message("Ошибка ОЛС КПРД 0x%X (%s)", stat);
}

float KPRDModuleDevice::get_input_freq()
{
	return ols()->get_ols_freq();
}


void KPRDModuleDevice::set_kprd_freq(int code_0, int code_1, int code_p)
{
		float _freq = get_input_freq();
		set_input_freq(LIT*1e-6f);
		form_freq_chan_groups(code_0, code_1, code_p);
		set_input_freq(_freq);
}
void KPRDModuleDevice::set_kprd_power(int _power)
{
		CHAN_LIST chan_list;
		// FIXME: Oleg: magic -> static const 
		int first_atten = 45; //было = 60
		int second_atten = 0;
		if (_power<45) //было < 60
		{
			first_atten = _power;
		}
		else
		{
			second_atten = _power - 45; //было - 60
		}
		form_list_one_num(first_atten, ATTEN_1_1, ATTEN_1_32, chan_list);
		form_list_one_num(second_atten, ATTEN_2_1, ATTEN_2_32, chan_list);
		power_group.set_channels(chan_list);
		add_channels(power_group);
		set_channels(power_group);
		cur_kprd_power = _power;
}
void KPRDModuleDevice::vch_sync(QString com_chan_mnem)
{
	kpi.pr =  (!com_chan_mnem.compare("ПК1"))?0:2;
	CreateSync(kpi.schzk, kpi.pr, kpi.nkp, kpi.nkl, kpi.nvs, kpi.sync);
	vch_message(kpi.sync);
	kpi.nvs++;
}

void KPRDModuleDevice::vch_sync_new(QString com_chan_mnem)
{
	kpi.pr =  (!com_chan_mnem.compare("ПК1"))?0:2;
	CreateSync_new(kpi.schzk, kpi.pr, kpi.nkp, kpi.nkl, kpi.nvs, kpi.sync);
	vch_message(kpi.sync);
	kpi.nvs++;
}

void KPRDModuleDevice::vch_autosync(QString com_chan_mnem, int k)
{
	int res = 0;
	kpi.pr =  (!com_chan_mnem.compare("ПК1"))?0:2;
	if((res = AutoSync(kpi.pr,kpi.nkp, kpi.nkl, kpi.nvs, k)) != 5)
		throw std::exception(QString("Ошибка автосинхронизации %1").arg(res).toLocal8Bit());

	kpi.nk = 3;
	kpi.nvs++;
}

bool KPRDModuleDevice::vch_message(unsigned char* msg) //была void
{
	unsigned int* msg_int = (unsigned int*)msg;
	QString tmp_str = "0x";
	for (int i = 3; i>= 0; --i)
#ifdef MBK02_SERVER
		tmp_str += QString("%1").arg(msg_int[i],8,16,QChar('0'));
#else
		tmp_str += QString("%1").arg(msg_int[3 - i], 8, 16, QChar('0'));
#endif

	if (kpi_device_kprd == true)
	{
		SSignalClass::Instance().toProtocol("Данные для выдачи на ОЛС: " + tmp_str);
		form_kpi_channels(msg);

#ifdef MBK02_SERVER

		MBK02ModuleDevice* mbk = (*SMBK02Module::Instance());

		mbk->start_register();
#endif
		if (kpi_device_kprd)
		{
			set_channels(kpi_group);
		}
		else
			SCHWARZModule::Instance().send_kpi(msg);
#ifdef MBK02_SERVER
		Sleep(12);

		mbk->stop_register();
#endif
		kpi_group.set_channels(KPI_P);
#ifdef MBK02_SERVER
		int tmp_n = mbk->get_n();
		if (tmp_n > 128)
		{
			SSignalClass::Instance().toProtocol("Приняты данные: " + mbk->get_word());
			throw std::exception(QString("Лишние импульсы: %1").arg(tmp_n).toStdString().c_str());
		}
		if (tmp_n < 128)
		{
			SSignalClass::Instance().toProtocol("Приняты данные: " + mbk->get_word());
			throw std::exception(QString("Нехватает импульсов: %1").arg(tmp_n).toStdString().c_str());
		}
		if (mbk->get_word().compare(tmp_str))
		{
			SSignalClass::Instance().toProtocol("Приняты данные: " + mbk->get_word());
			throw std::exception("Принятые данные не совпали");
		}
#endif

		return true;
	}
	else
	{
		SSignalClass::Instance().toProtocol("Данные для выдачи на TRX-6G: " + tmp_str);
		//**********************************************TRX**********************************************//
		TCP_Serv().sendToClient(QByteArray(QString("SHKPI," + tmp_str.remove(0, 2)).toLocal8Bit()));
		//**********************************************TRX**********************************************//
		bool res = false;
		if (cmn::waitForSignal(10000, &TCP_Serv(), "s_answer()"))
		{
			QByteArray answer = TCP_Serv().ANSWER;
			if (answer.contains("SHKPI") && !answer.contains("NE NORMA"))
				res = true;
		}
		else
			SSignalClass::Instance().toProtocol("Время ожидания ответа от клиента истекло");
		return res;
	}

}

void KPRDModuleDevice::vch_message_timer(unsigned char* msg, int timeout)
{
	unsigned int* msg_int = (unsigned int*)msg;
	QString tmp_str = "0x";
	for (int i = 3; i>= 0; --i)
#ifdef MBK02_SERVER
		tmp_str += QString("%1").arg(msg_int[i], 8, 16, QChar('0'));
#else
		tmp_str += QString("%1").arg(msg_int[3 - i], 8, 16, QChar('0'));
#endif

	kpi.nvs++;

		SSignalClass::Instance().toProtocol("Данные для выдачи на ОЛС: " + tmp_str);
		form_kpi_channels(msg);
		int tmp_cycles = ((double)timeout)/cur_ols_freq/256.0;
		set_channels(kpi_group, tmp_cycles);
		kpi_group.set_channels(KPI_P);
}

void KPRDModuleDevice::vch_message_tech(int CHISLO, int Tz, QString SIMV, int Tv)
{
	kpi_tech_group.clear_channels();
	int tmp_pause_length = Tz/cur_ols_freq-1;
	int tmp_symb_length = tmp_pause_length+CHISLO+2;
	int tmp_cycles = Tv/cur_ols_freq/tmp_symb_length;
	kpi_tech_group.set_periods(tmp_symb_length);
	for (int i = 0; i < SIMV.size(); i++)
	{
		for (int j = 0; j < tmp_pause_length; j++)
			kpi_tech_group.set_channels(KPI_P, i*tmp_symb_length+j);
		if (SIMV.at(i) == QChar('0'))
			kpi_tech_group.set_channels(KPI_0, i*tmp_symb_length+CHISLO);
		else
			kpi_tech_group.set_channels(KPI_1, i*tmp_symb_length+CHISLO);
		kpi_tech_group.set_channels(KPI_P, i*tmp_symb_length+CHISLO+1);
	}
	set_channels(kpi_tech_group, tmp_cycles);
}

void KPRDModuleDevice::vch_kpi1(unsigned int _word, bool _si)
{
	CreateZKPI((BYTE*)&_word, 1, 0, 0, kpi.nk, kpi.sync);
	if(_si)
		FirstZKPI(kpi.sync);

	kpi.nk++;
	vch_message(kpi.sync);
}
void KPRDModuleDevice::vch_kpi2(unsigned int _word, int mkpi2, bool _si)
{
	CreateZKPI((BYTE*)&_word, 3, 0, mkpi2, kpi.nk, kpi.sync);
	if(_si)
		FirstZKPI(kpi.sync);
	kpi.nk++;
	vch_message(kpi.sync);
}

void KPRDModuleDevice::vch_rkn(unsigned int _word)
{
	CreateZKPI((BYTE*)&_word, 3, 1, 0, kpi.nk, kpi.sync);
	kpi.nk++;
	vch_message(kpi.sync);
}

void KPRDModuleDevice::vch_kpi2_din(bool _incr, unsigned int _word, int mkpi2)
{
	// FIXME: Oleg: magic -> static const 
	if (_incr && (cur_kprd_power > (110-25)))
		throw std::exception("Недостаточный запас до границы диапазона");

	// FIXME: Oleg: magic -> static const 
	if ((!_incr) && (cur_kprd_power < 25))
		throw std::exception("Недостаточный запас до границы диапазона");

	CreateZKPI((BYTE*)&_word, 3, 0, mkpi2, kpi.nk, kpi.sync);
	kpi.nk++;
	form_kpi_din_channels(kpi.sync, cur_kprd_power, _incr);
	set_channels(kpi_din_group);
	kpi_group.set_channels(KPI_P);
}


void KPRDModuleDevice::vch_kpi_din(bool _incr, int _kprd)
{
	// FIXME: Oleg: magic -> static const 
	if (_incr && (cur_kprd_power < 40))
		throw std::exception(QString("Недостаточный запас до границы диапазона. Выдана мощность %1 (больше -40)").arg(QString::number(cur_kprd_power)).toLatin1());

	// FIXME: Oleg: magic -> static const 
	if ((!_incr) && (cur_kprd_power > 50))
		throw std::exception(QString("Недостаточный запас до границы диапазона. Выдана мощность %1 (меньше -50)").arg(QString::number(cur_kprd_power)).toLatin1());


	int start_power = cur_kprd_power;
	int power_step = _incr ? -1 : 1;//Это работает так как тут отрицательные числа

	CHAN_LIST chan_list;
	kpi_group.clear_channels();
	kpi_group.set_channels(CHAN_LIST() << KPI_P);
	kpi_din_group.set_periods(5001);
	// FIXME: Oleg: magic -> static const 
	for (int k = 0; k < 5001; k++)//циклограмма мощности
	{
		kpi_group.clear_channels();

		if (!(k % 100))//на каждом 100-м такте
		{
			chan_list.clear();
			cur_kprd_power += power_step;
		//CHAN_LIST chan_list;

			if (k == 5000)
				cur_kprd_power = start_power;

			int first_atten = 45;
			int second_atten = 0;
			if (cur_kprd_power<45)
			{
				first_atten = cur_kprd_power;
			}
			else
			{
				second_atten = cur_kprd_power - 45;
			}
			form_list_one_num(first_atten, ATTEN_1_1, ATTEN_1_32, chan_list);
			form_list_one_num(second_atten, ATTEN_2_1, ATTEN_2_32, chan_list);
		}
		
		if ((k%2) == 0)
			kpi_group.set_channels(CHAN_LIST() << KPI_P);
		else
			kpi_group.set_channels(CHAN_LIST() << ((_kprd==1) ? KPI_1 : KPI_0));



		kpi_din_group.set_channels(chan_list, k);
		kpi_din_group.add_channels_mask(ant_group.get_data()[0] & ant_group.get_mask()[0], k);
		kpi_din_group.add_channels_mask(kpi_group.get_data()[0] & kpi_group.get_mask()[0], k);
	}

	set_channels(kpi_din_group);
	kpi_group.set_channels(KPI_P);
}

///////////////////////////////////////////////////////////////

void KPRDModuleDevice::vch_kpi1_new(unsigned int _word, QString vid)
{
	QMap<QString, int>::iterator itr = kpi_type_code.find(vid);
	if (itr == kpi_type_code.end())
		throw std::exception("Неизвестный тип КПИ1");
	CreateZKPI_new((BYTE*)&_word, *itr, kpi.nk, kpi.sync);
	kpi.nk++;
	vch_message(kpi.sync);
}
void KPRDModuleDevice::vch_kpi2_new(unsigned int _word, int mkpi2, bool _si)
{
	int code = KPI2_IS;
	if (mkpi2==1)
		code = KPI2_KS;
	CreateZKPI_new((BYTE*)&_word, code, kpi.nk, kpi.sync);
	kpi.nk++;
	vch_message(kpi.sync);
}

void KPRDModuleDevice::vch_rkn_new(unsigned int _word, int rkn_type)
{
	int code = RKN1;
	if (rkn_type==1)
		code = RKN2;
	CreateZKPI_new((BYTE*)&_word, code, kpi.nk, kpi.sync);
	kpi.nk++;
	vch_message(kpi.sync);
}

void KPRDModuleDevice::vch_kpi2_din_new(bool _incr, unsigned int _word, int mkpi2)
{
	// FIXME: Oleg: move to separate method
	if (_incr && (cur_kprd_power > (110-25)))
		throw std::exception("Недостаточный запас до границы диапазона");

	if ((!_incr) && (cur_kprd_power < 25))
		throw std::exception("Недостаточный запас до границы диапазона");
	int code = KPI2_IS;
	if (mkpi2 == 1)
		code = KPI2_KS;
	CreateZKPI_new((BYTE*)&_word, code, kpi.nk, kpi.sync);
	kpi.nk++;
	form_kpi_din_channels(kpi.sync, cur_kprd_power, _incr);
	set_channels(kpi_din_group);
	kpi_group.set_channels(KPI_P);
}


//////////////////////////////////////////////////////////////

void KPRDModuleDevice::add_channels(Chan_group& _group, int n)
{
	// FIXME: Oleg: закешировать результаты вызова функций
	_group.set_channels_mask(_group.get_data()[n]&_group.get_mask()[n], n);
	_group.add_channels_mask(power_group.get_data()[0]&power_group.get_mask()[0], n);
	_group.add_channels_mask(ant_group.get_data()[0]&ant_group.get_mask()[0], n);
	if (_group.get_mask()[n] != kpi_group.get_mask()[0])
		_group.add_channels_mask(kpi_group.get_data()[0]&kpi_group.get_mask()[0], n);
	if (_group.get_mask()[n] != freq_group.get_mask()[0])
		_group.add_channels_mask(freq_group.get_data()[0]&freq_group.get_mask()[0], n);
}

bool KPRDModuleDevice::toggle_ant(const CHAN_LIST& channels)
{
		ant_group.set_channels(channels);
		add_channels(ant_group);
		set_channels(ant_group);
		return true;
}

void KPRDModuleDevice::form_list_one_num(int num, int start_chan, int stop_chan, CHAN_LIST& chan_list)
{
	int st_chan = start_chan; 
	for (int i = 0; i <= stop_chan - st_chan; i++)
	{
		if(num & (1 << i))
			chan_list.push_back(OLS2_CHANNELS(i+st_chan));
	}
}

OLS2_CHANNELS KPRDModuleDevice::make_isk(bool val, int byte_num, int bit_num) const
{
	return (val ^ ((byte_num*8 + bit_num) == kpi.nr)) ? KPI_1 : KPI_0;
}
