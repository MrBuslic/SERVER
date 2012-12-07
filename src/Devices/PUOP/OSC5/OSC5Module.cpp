#include "OSC5Module.h"

#pragma warning (push, 0)
#include <QSettings>
#include <QTextCodec>
#include <unmosc5.h>
#pragma warning (pop)

OSC5Module::OSC5Module() 
{
	RenewDevices();
	add_dep("БКОИ");
	add_dep("СМ,БРТК");
}

void OSC5Module::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<OSC5Module, OSC5ModuleDevice>(*this);
}

bool OSC5Module::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[OSC5ModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmosc5_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования ОСЦ5 %1 (%s)", self_status);
		
		err_msg = device+": протестирован успешно";
		(**this)->tested = true;
		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}

OSC5ModuleDevice::OSC5ModuleDevice(ViRsrc _addr) : HWMezonine(_addr), 
	path_to_etalons(QCoreApplication::applicationDirPath() + "/etalon_tables.ini"),
	osc_settings(QCoreApplication::applicationDirPath() + "/bkoi_osc_params.ini", QSettings::IniFormat)
{
	
	init();

	updateSettings();
}

void OSC5ModuleDevice::setConfig(channels ch, state ch_stat, ViReal64 range, ViReal64 dt, ViReal64 time, ViReal64 delay)
{
	int stat = unmosc5_ConfigInput(handler, ch, ch_stat, 0, 0, 0);
	if(stat)
		format_message("Мезонин ОСЦ5: Ошибка подключения (отключения) и задания параметров измерительного канала %i (%s)", stat);
	stat = unmosc5_ConfigAnalog(handler, ch, 0, range, 0);
	if(stat)
		format_message("Мезонин ОСЦ5: Ошибка задания аналоговых параметров измерительного канала: диапазона измерения и смещения уровня нуля%i (%s)", stat);
	/*if( (delay < (16*dt)) ||(delay > (time - 16*dt)) )
		format_message("Мезонин ОСЦ5: недопустимое время измерения, предшествующее приходу синхрособытия в секундах ", stat);*/
	stat = unmosc5_ConfigTime(handler, &dt, &time, &delay);
	if(stat)
		format_message("Мезонин ОСЦ5: Ошибка задания временных параметров измерения %i (%s)", stat);
	stat = unmosc5_ConfigGenerOC(handler, 0);
	if(stat)
		format_message("Мезонин ОСЦ5: Ошибка при установке источника опорной частоты (ОЧ) мезонина %i (%s)", stat);
}

void OSC5ModuleDevice::setConfigTrigger(bool master, sources source,events ev,ViReal64 lvl)
{
	ViReal64 tmp = 0.0;
	int stat = unmosc5_ConfigTrigger(handler,master,source,ev,&lvl,&tmp);
	if(stat)
		format_message("Мезонин ОСЦ5: Ошибка при установке параметров синхронизации запуска измерения мезонина %i (%s)", stat);
}

void OSC5ModuleDevice::readWaveform(ViInt16 ch,ViPReal64 t0,ViPReal64 dt,ViInt32 size,ViPReal64 buff)
{
	int stat = unmosc5_ReadWaveform_Real(handler,ch,t0,dt,&size,buff);
	if(stat)
		format_message("Мезонин ОСЦ5:  Ошибка при чтении результата измерения %i (%s)", stat);
}

void OSC5ModuleDevice::startMeasure()
{
	if(int stat = unmosc5_trigger(handler))
		format_message("Мезонин ОСЦ5: Ошибка при запуске процесса измерения %i (%s)", stat);
}

void OSC5ModuleDevice::stopMeasure()
{
	if(int stat = unmosc5_stop(handler))
		format_message("Мезонин ОСЦ5: Ошибка при остановке процесса измерения %i (%s)", stat);
}

bool OSC5ModuleDevice::statusReady(int chs)
{
	ViUInt16 ready;
	if(int stat = unmosc5_ready_Q(handler,&ready))
		format_message("Мезонин ОСЦ5: Ошибка при опросе состояния процесса измерения %i (%s)", stat);
	
	if(chs == CH_1)
		return ( (ready == BOTH_READY) || (ready == CH1_READY) );
	
	if(chs == CH_2)
		return ( (ready == BOTH_READY) || (ready == CH2_READY) );

	return (ready == BOTH_READY);
}

void OSC5ModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmosc5_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин ОСЦ5: Ошибка соединения с носителем %i (%s)", stat);
}

void OSC5ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmosc5_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw OSC5_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void OSC5ModuleDevice::init()
{
	int stat = unmosc5_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации ОСЦ5 %i (%s)", stat);
}

void OSC5ModuleDevice::deinit()
{
	unmosc5_close(handler);
}

void OSC5ModuleDevice::reset()
{
	unmosc5_reset(handler);
}

OSC5ModuleDevice::par_map OSC5ModuleDevice::calculateValues(ViPReal64 buff, double dt, double delay , int count, bool fix_lvls, double min_time, double max_time)
{
	par_map values;
	try
	{
		int wait_pulse = (int)(delay/dt);//количество дискретов предшествующее синхрособытию
		int min_dr = (int)(min_time/dt); //Минимальная длительность импульса выбрано для удобства

		double div = osc_settings.value("DIVERGENCE/"+controller_mode, 30e-9).toDouble();
		int proc_dr = (int)(div/dt); /*считается, что при уходе на 0,5 мкс от точки синхронизации или \
										от вычисленной точки середины спада все переходные процессы закончились.
										До уточнения берем удвоенную (Не берем))!*/
		int max_dr = (int)(max_time/dt); //для 7,5 мкс при максимальной длительности по ТЗ, равной 6 мкс
		
		int start_ind = getIndexForLvl((wait_pulse - (proc_dr * 2)), 0, buff[wait_pulse], buff, false) + (proc_dr * 2);//Ищем начало логического нуля

		double u0 = meanValue(start_ind, (wait_pulse - proc_dr), buff);//1)	Определение уровня логического нуля
		values.insert(ZERO_LEVEL, u0);

		double u1_vln = meanValue((wait_pulse + proc_dr),(wait_pulse + proc_dr + min_dr), buff);//2)Оценка уровня логической единицы

		double first_lvl_vln = u1_vln/2 + u0/2;	//4)	Начальная оценка длительности

		int n0 = getIndexForLvl((wait_pulse - proc_dr),(wait_pulse + proc_dr), first_lvl_vln, buff, false);
		int n1 = getIndexForLvl((n0 + proc_dr),(n0 + max_dr), first_lvl_vln, buff);//беру с запасом

		double u1 = meanValue((n0 + proc_dr),(n1 - proc_dr),buff);//5) Уточнение уровня логической единицы и уточнение амплитуды
		values.insert(HIGH_LEVEL, u1);

		double middle_lvl = 0, low_lvl = 0, high_lvl = 0;
		if(fix_lvls)
		{
			middle_lvl = osc_settings.value("FIXLEVEL/MIDDLE").toDouble();
			low_lvl = osc_settings.value("FIXLEVEL/LOW").toDouble();
			high_lvl = osc_settings.value("FIXLEVEL/HIGH").toDouble();
		}
		else
		{
			double amp = u1 - u0;

			middle_lvl = amp/2 + u0; //Уровень_0,5
			low_lvl = middle_lvl - 0.4 * amp;//Уровень_0,1
			high_lvl = middle_lvl + 0.4 * amp;//Уровень_0,9
		}
		//6)	Уточнение длительности, определение фронта и среза
		int middle_lvl_front = getIndexForLvl((n0 - proc_dr), (n0 + proc_dr), middle_lvl, buff, false);
		//int middle_lvl_tail = getIndexForLvl((middle_lvl_front + proc_dr), (middle_lvl_front + max_dr), middle_lvl, buff);//криво и не логично так по алгоритму
	    int middle_lvl_tail = getIndexForLvl((n1 - proc_dr), (n1 + proc_dr), middle_lvl, buff);//так логичней и быстрее, пока рискну

		int low_lvl_front = getIndexForLvl(middle_lvl_front - proc_dr, (middle_lvl_front), low_lvl, buff, false);
		int low_lvl_tail = getIndexForLvl(middle_lvl_tail, (middle_lvl_tail + proc_dr), low_lvl, buff);

		int high_lvl_front = getIndexForLvl(middle_lvl_front, (middle_lvl_front + proc_dr), high_lvl, buff, false);
		int high_lvl_tail = getIndexForLvl(middle_lvl_tail - proc_dr, middle_lvl_tail, high_lvl, buff);

		double dur = (middle_lvl_tail - middle_lvl_front) * dt; //длительность в микросекундах
		values.insert(PULSE_WIDTH, dur);

		double dur_fr = (high_lvl_front - low_lvl_front) * dt; //длительность фронта в микросекундах
		values.insert(PULSE_RT, dur_fr);

		int fr_start = low_lvl_front + (high_lvl_front - low_lvl_front) / 2;//Дискрет начала фронта ??
		values.insert(N_RT, fr_start);

		double dur_sr = (low_lvl_tail - high_lvl_tail) * dt;	//длительность среза в микросекундах
		values.insert(PULSE_FT, dur_sr);

		int sr_start = high_lvl_tail + (low_lvl_tail - high_lvl_tail) / 2;//Дискрет начала среза ??
		values.insert(N_FT, sr_start);
	}
	catch(std::exception& err)
	{
		return par_map();
	}
	return values;
}	
	
int OSC5ModuleDevice::getIndexForLvl(int bg_ind, int en_ind, double lvl, ViPReal64 buff, bool greater)
{
	int i = bg_ind;
	if(greater)
	{
		while( (buff[i] > lvl) && ((bg_ind < en_ind) ? i < en_ind : i > en_ind) )
			(bg_ind < en_ind) ?	++i : --i;
	}
	else
	{
		while( (buff[i] < lvl) && ((bg_ind < en_ind) ? i < en_ind : i > en_ind))
			(bg_ind < en_ind) ?	++i : --i;
	}
	
	return --i;

}

double OSC5ModuleDevice::meanValue(int bg_ind, int en_ind, ViPReal64 buff)
{
	return (en_ind >= bg_ind) ? std::accumulate(buff + bg_ind, buff + en_ind, 0.0)/(en_ind - bg_ind)
							  : std::accumulate(buff + en_ind, buff + bg_ind, 0.0)/(bg_ind - en_ind);
}

int OSC5Module::getModelCode()
{
	return UNMOSC5_MODEL_CODE;
}


OSC5ModuleDevice::par_map OSC5ModuleDevice::readOSC5Vals(int channel, double delay, double dt, float measure_delay, const ViInt32 pulse,  QString signal_type)
{
	startMeasure();
	Sleep(measure_delay * 1000);

	OSC5ModuleDevice::par_map calc_values;
	if(statusReady(channel))
	{
		ViReal64 t0 = 0;
		boost::shared_array<ViReal64> buff(new ViReal64[pulse]);
		readWaveform(channel, &t0, &dt, pulse, buff.get());
		
		QString min_str = QString("MIN_VAL/%1/%2").arg(signal_type).arg(controller_mode);
		double min = osc_settings.value(QString("MIN_VAL/%1/%2").arg(signal_type).arg(controller_mode)).toDouble();
		double max = osc_settings.value(QString("MAX_VAL/%1/%2").arg(signal_type).arg(controller_mode)).toDouble();
		calc_values = calculateValues(buff.get(), dt, delay, pulse, true, min, max);
	}
	return calc_values;
}


QString OSC5ModuleDevice::compareGeneralEtalons(par_map calc_values, QString table_name, QString sub_name, int vx, bool need_pulse_width, double dt, bool need_clock_time)
{

	EtalonsReader::etalon_map values;
	if(need_pulse_width)
		values.insert(EtalonsReader::PULSE_WIDTH, calc_values.value(OSC5ModuleDevice::PULSE_WIDTH));//длительность на уровне
	if(need_clock_time)
	{
		double clock_time = (calc_values.value(OSC5ModuleDevice::N_FT).toInt() - calc_values.value(OSC5ModuleDevice::N_RT).toInt())*dt;
		values.insert(EtalonsReader::CLOCK_WIDTH,clock_time); //Период повторения
	}
	values.insert(EtalonsReader::ZERO_LEVEL,calc_values.value(OSC5ModuleDevice::ZERO_LEVEL)); //Уровень лог. "0"
	values.insert(EtalonsReader::HIGH_LEVEL,calc_values.value(OSC5ModuleDevice::HIGH_LEVEL)); //Уровень лог. "1"
	values.insert(EtalonsReader::PULSE_RT,calc_values.value(OSC5ModuleDevice::PULSE_RT)); //Длительность фронта
	values.insert(EtalonsReader::PULSE_FT,calc_values.value(OSC5ModuleDevice::PULSE_FT)); //Длительность среза
	
	return EtalonsReader(path_to_etalons).compareValuesList(table_name, values, sub_name, vx);
}


QString OSC5ModuleDevice::calcDelay(par_map pulse_values, int ti_n, double dt, ViInt32 size, double lvl, int vx, QString table_name, QString sub_name, bool rise)
{
	int pulse_n = pulse_values.value(rise ? OSC5ModuleDevice::N_RT : OSC5ModuleDevice::N_FT).toInt();

	ViReal64 t0 = 0;
	boost::shared_array<ViReal64> buff(new ViReal64[size]);

	readWaveform(OSC5ModuleDevice::CH_1, &t0, &dt, size, buff.get());

	/*определить задержку переднего фронта СИ (момент синхронизации) относительно фронта ТИ
	(ближайший предшествующий отсчет канала 1 с уровнем 1,5 В)*/

	double delay = abs(pulse_n - getIndexForLvl(ti_n , 0, lvl, buff.get(), rise)) * dt;

	EtalonsReader::etalon_map tmp_values;
	tmp_values.insert(rise ? EtalonsReader::RT_CLOCK_DEL : EtalonsReader::FT_CLOCK_DEL, delay);

	return EtalonsReader(path_to_etalons).compareValuesList(table_name, tmp_values, sub_name, vx);
}

void OSC5ModuleDevice::createDirectiveParams(QString name, OSC5Options osc5opt)
{
	if(!osc_settings.contains(name + "/DT"))
		osc_settings.setValue(name + "/DT", osc5opt.dt);
	if(!osc_settings.contains(name + "/DELAY"))
		osc_settings.setValue(name + "/DELAY", osc5opt.delay);
	if(!osc_settings.contains(name + "/EVALUATE_LEVEL"))
		osc_settings.setValue(name + "/EVALUATE_LEVEL", osc5opt.ev_lvl);
	if(!osc_settings.contains(name + "/TIME"))
		osc_settings.setValue(name + "/TIME", osc5opt.time);
	if(!osc_settings.contains(name + "/INPUT_RANGE"))
		osc_settings.setValue(name + "/INPUT_RANGE", osc5opt.input_range);
}

void OSC5ModuleDevice::updateSettings()
{
	createDirectiveParams("BRTK", OSC5Options(200e-9, 6e-6, 1.0, 2048e-7, 10.0));
	createDirectiveParams("BKOI", OSC5Options(5e-9, 1e-6, 1.5, 2e-3, 10.0));
	createDirectiveParams("SM", OSC5Options(5e-9, 6e-6, 2.0, 20e-6, 10.0));

	if(!osc_settings.contains("DIVERGENCE/ПИ8"))
		osc_settings.setValue("DIVERGENCE/ПИ8", 5e-7);
	if(!osc_settings.contains("DIVERGENCE/ПИ15"))
		osc_settings.setValue("DIVERGENCE/ПИ15", 30e-9);

	if(!osc_settings.contains("FIXLEVEL/MIDDLE"))
		osc_settings.setValue("FIXLEVEL/MIDDLE", 1.5);
	if(!osc_settings.contains("FIXLEVEL/LOW"))
		osc_settings.setValue("FIXLEVEL/LOW", 0.7);
	if(!osc_settings.contains("FIXLEVEL/HIGH"))
		osc_settings.setValue("FIXLEVEL/HIGH", 2.2);

	QStringList st_list = QStringList() << "TI" << "SI" << "KI" << "SR";
	foreach(QString signal_type, st_list)
	{
		if(!osc_settings.contains(QString("MIN_VAL/%1/ПИ8").arg(signal_type)))
			osc_settings.setValue(QString("MIN_VAL/%1/ПИ8").arg(signal_type), 450e-9);
		if(!osc_settings.contains(QString("MAX_VAL/%1/ПИ8").arg(signal_type)))
			osc_settings.setValue(QString("MAX_VAL/%1/ПИ8").arg(signal_type), 600e-9);

		if(!osc_settings.contains(QString("MIN_VAL/%1/ПИ15").arg(signal_type)))
			osc_settings.setValue(QString("MIN_VAL/%1/ПИ15").arg(signal_type), 236e-9);
		if(!osc_settings.contains(QString("MAX_VAL/%1/ПИ15").arg(signal_type)))
			osc_settings.setValue(QString("MAX_VAL/%1/ПИ15").arg(signal_type), 350e-9);
	}

	osc_settings.sync();
}

OSC5Options OSC5ModuleDevice::getOptions(directives directive)
{
	QString group_name = "";

	switch(directive)
	{
		case BRTK : group_name = "BRTK"; break;
		case BKOI : group_name = "BKOI"; break;
		case SM :	group_name = "SM";	 break;
	}

	osc_settings.beginGroup(group_name);
	OSC5Options ret_opt(osc_settings.value("DT").toDouble(), 
						osc_settings.value("DELAY").toDouble(), 
						osc_settings.value("EVALUATE_LEVEL").toDouble(),
						osc_settings.value("TIME").toDouble(),
						osc_settings.value("INPUT_RANGE").toDouble());
	osc_settings.endGroup();
	return ret_opt;
}

void OSC5ModuleDevice::setControllerMode(QString mode)
{
	controller_mode = mode;
}
