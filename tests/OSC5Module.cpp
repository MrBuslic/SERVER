#include "OSC5Module.h"
#include <QSettings>
#include <unmosc5.h>

QList<class QVariant> OSC5Module::test_val = QList<class QVariant>();
QList<QList<double> > OSC5Module::test_buffers = QList<QList<double> >();
int OSC5Module::cur_buffer = 0;
std::bitset<10> OSC5Module::data_ready = 1;
int OSC5Module::cur_data_ready = -1;

OSC5Module::OSC5Module() : path_to_etalons("../test_etalon_tables.ini")
{
	SMBASEModule::Instance().SearchMezonines<OSC5Module, OSC5ModuleDevice>(*this);
}

bool OSC5Module::selfTest(const QString& device)
{

	return true;
}
/*
ch - Номер канала: 0 - канал 1; 1 - канал 2; 2 - оба канала.
ch_stat - состояния канала:1 - канал подключен; 0 - канал отключен.
range - Диапазон измерения напряжения в вольтах
dt - Период дискретизации в секундах.
pulse - количество регистрируемых отсчетов (от 1024(1К) до 20971520(20М))
delay - время измерения, предшествующее приходу синхрособытия в секундах
time - время измерения
*/
void OSC5Module::setConfig(channels ch, state ch_stat, ViReal64 range, ViReal64 dt, ViReal64 time, ViReal64 delay)
{

}
/*
master - Назначение мезонина мастером запуска по синхроканалу: 0 - не мастер,1 - мастер; 
source - Источника запуска измерения:0 - программа, 1 - канал 1, 2 - канал 2,3 - канал СВ, 4 – входной соединитель «СИНХР ВХ»;
ev - событие, по которому произойдет запуск мезонина (Задается для параметров запуска от 1-го, 2-го или СВ каналов): 0 – фронт, 1 – срез;
lvl - порог запуска в вольтах задается в случае, если источником запуска выбран канал 1, канал 2 или канал СВ;
*/
void OSC5Module::setConfigTrigger(bool master, sources source,events ev,ViReal64 lvl)
{

}
/*
ch - Номер канала: 0 - канал 1; 1 - канал 2; 
t0 - Время начала измерений относительно момента синхронизации в секундах;
dt - Значение дискрета времени в секундах
size - Размер буфера данных;
buff - Буфер измеренных значений в вольта;
*/
void OSC5Module::readWaveform(ViInt16 ch,ViPReal64 t0,ViPReal64 dt,ViInt32 size,ViPReal64 buff)
{
	QList<double> test_buff = test_buffers[cur_buffer];
	std::copy(test_buff.begin(), test_buff.end(), buff);
	++cur_buffer;
}

void OSC5Module::startMeasure()
{
	
}

void OSC5Module::stopMeasure()
{
	
}

bool OSC5Module::statusReady(int chs)
{
	return data_ready[++cur_data_ready];
}

void OSC5ModuleDevice::set_host(ViSession handle, QString _base_name)
{

}

void OSC5ModuleDevice::format_message(const char* msg, int err_code)
{

}

void OSC5ModuleDevice::init()
{

}

void OSC5ModuleDevice::deinit()
{

}

OSC5Module::par_map OSC5Module::calculateValues(ViPReal64 buff, double dt, double delay , int count,  double lvl, double min_time)
{
	par_map values;
	/*QFile file("test_big_array.txt");
    file.open(QIODevice::Text | QIODevice::WriteOnly);
    QTextStream out(&file);
	for(int i = 100 ; i < 2000; ++i)
	{
		out << QString("\n %1: %2").arg(i).arg(buff[i]);
	}
	file.close();*/
	try
	{
		int wait_pulse = (int)(delay/dt);//количество дискретов предшествующее синхрособытию
		int min_dr = (int)(min_time/dt); //Минимальная длительность импульса выбрано для удобства
		int proc_dr = (int)(5e-7/dt); //считается, что при уходе на 0,5 мкс от точки синхронизации или \
										от вычисленной точки середины спада все переходные процессы закончились. \
										До уточнения берем удвоенную (Не берем))!
		int max_dr = (int)((6e-6)/dt); //для 7,5 мкс при максимальной длительности по ТЗ, равной 6 мкс

		double u0 = meanValue(0, (wait_pulse - /*2**/proc_dr), buff);//1)	Определение уровня логического нуля
		values.insert(ZERO_LEVEL, u0);

		double u1_vln = meanValue((wait_pulse + /*2**/proc_dr),(wait_pulse + /*2**/proc_dr + min_dr), buff);//2)Оценка уровня логической единицы
		//double amp_vln = u1_vln - u0; //3)	Оценка амплитуды
		double first_lvl_vln = u1_vln/2 + u0/2;	//4)	Начальная оценка длительности

		int n0 = getIndexForLvl((wait_pulse - /*2**/proc_dr),(wait_pulse + /*2**/proc_dr), first_lvl_vln, buff, false);
		int n1 = getIndexForLvl((n0 + /*2**/proc_dr),(n0 + max_dr), first_lvl_vln, buff);//беру с запасом
		//int duration = n1 - n0; //оценка длительности в дискретах по уровню

		double u1 = meanValue((n0 + proc_dr),(n1 - proc_dr),buff);//5) Уточнение уровня логической единицы и уточнение амплитуды
		values.insert(HIGH_LEVEL, u1);

		double amp = u1 - u0;

		double koef_left = -0.4;//для уровня 0.1
		double koef_right = 0.4;//для уровня 0.9
		//6)	Уточнение длительности, определение фронта и среза
		double middle_lvl = amp/2 + u0; //Уровень_0,5
		double low_lvl = middle_lvl + koef_left * amp;//Уровень_0,1
		double high_lvl = middle_lvl + koef_right * amp;//Уровень_0,9

		int middle_lvl_front = getIndexForLvl((n0 - proc_dr), (n0 + proc_dr), middle_lvl, buff, false);
		int middle_lvl_tail = getIndexForLvl((middle_lvl_front + proc_dr), (middle_lvl_front + max_dr), middle_lvl, buff);
	   // int middle_lvl_tail = getIndexForLvl((n1 - proc_dr), (n1 + proc_dr), middle_lvl, buff);//так логичней и быстрее, но пока не рискну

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
		err_msg = err.what();
		return par_map();
	}
	return values;
}	
	
int OSC5Module::getIndexForLvl(int bg_ind, int en_ind, double lvl, ViPReal64 buff, bool greater)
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

double OSC5Module::meanValue(int bg_ind, int en_ind, ViPReal64 buff)
{
	return (en_ind >= bg_ind) ? std::accumulate(buff + bg_ind, buff + en_ind, 0.0)/(en_ind - bg_ind)
							  : std::accumulate(buff + en_ind, buff + bg_ind, 0.0)/(bg_ind - en_ind);
}

int OSC5Module::getModelCode()
{
	return UNMOSC5_MODEL_CODE;
}

//Вспомогательные функции для оператора контроля импульсов синхронизации на БКОИ(3.35) KONTR_SINXR_BKOI
OSC5Module::par_map OSC5Module::readOSC5Vals(int channel, double delay, double dt, float measure_delay, const ViInt32 pulse, QString name, double lvl)
{
	startMeasure();
	Sleep(measure_delay*1000);

	OSC5Module::par_map calc_values;
	if(statusReady(channel))
	{
		ViReal64 t0 = 0;
		boost::shared_array<ViReal64> buff(new ViReal64[pulse]);
		readWaveform(channel, &t0, &dt, pulse, buff.get());
		calc_values = calculateValues(buff.get(), dt, delay, pulse, lvl);	
	}
	return calc_values;
}


QString OSC5Module::compareGeneralEtalons(par_map calc_values, QString table_name, QString sub_name, int vx, bool need_pulse_width, double dt, bool need_clock_time)
{

	EtalonsReader::etalon_map values;
	if(need_pulse_width)
		values.insert(EtalonsReader::PULSE_WIDTH, calc_values.value(OSC5Module::PULSE_WIDTH));//длительность на уровне
	if(need_clock_time)
	{
		double clock_time = (calc_values.value(OSC5Module::N_FT).toInt() - calc_values.value(OSC5Module::N_RT).toInt())*dt;
		values.insert(EtalonsReader::CLOCK_WIDTH,clock_time); //Период повторения
	}
	values.insert(EtalonsReader::ZERO_LEVEL,calc_values.value(OSC5Module::ZERO_LEVEL)); //Уровень лог. "0"
	values.insert(EtalonsReader::HIGH_LEVEL,calc_values.value(OSC5Module::HIGH_LEVEL)); //Уровень лог. "1"
	values.insert(EtalonsReader::PULSE_RT,calc_values.value(OSC5Module::PULSE_RT)); //Длительность фронта
	values.insert(EtalonsReader::PULSE_FT,calc_values.value(OSC5Module::PULSE_FT)); //Длительность среза
	
	return EtalonsReader(path_to_etalons).compareValuesList(table_name, values, sub_name, vx);
}


QString OSC5Module::calcDelay(par_map pulse_values, int ti_n, double dt, ViInt32 size, double lvl, int vx, QString table_name, QString sub_name, bool rise)
{
	int pulse_n = pulse_values.value(rise ? OSC5Module::N_RT : OSC5Module::N_FT).toInt();

	ViReal64 t0 = 0;
	boost::shared_array<ViReal64> buff(new ViReal64[size]);

	readWaveform(OSC5Module::CH_1, &t0, &dt, size, buff.get());

	/*определить задержку переднего фронта СИ (момент синхронизации) относительно фронта ТИ
	(ближайший предшествующий отсчет канала 1 с уровнем 1,5 В)*/
	int h = getIndexForLvl(ti_n , 0, lvl, buff.get(), false);
	double delay = (pulse_n - getIndexForLvl(ti_n , 0, lvl, buff.get(), false)) * dt;

	EtalonsReader::etalon_map tmp_values;
	tmp_values.insert(rise ? EtalonsReader::RT_CLOCK_DEL : EtalonsReader::FT_CLOCK_DEL, delay);

	return EtalonsReader(path_to_etalons).compareValuesList(table_name, tmp_values, sub_name, vx);
}

