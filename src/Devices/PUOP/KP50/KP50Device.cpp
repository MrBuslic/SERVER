#include "KP50Device.h"

#pragma warning (push, 0) 
#include <QTextCodec>
#include <unkp50.h>
#include <boost/format.hpp>
#include <boost/shared_ptr.hpp>
#pragma warning (pop) 

const char* KP50ModuleDevice::lines[] = {"ВСЕ","НК","К1","К2"};
const int KP50ModuleDevice::line_count = sizeof(lines)/sizeof(lines[0]);

KP50_CHANNELS operator ++ (KP50_CHANNELS& V)
{
	return V = KP50_CHANNELS(V + 1);
}

KP50_CHANNELS operator ++ (KP50_CHANNELS& V,int)
{
	return V = KP50_CHANNELS(V + 1);
}


KP50ModuleDevice::KP50ModuleDevice(ViRsrc _addr) : HWDevice(_addr), throw_exceptions(true)
{
	init();
}

KP50ModuleDevice::~KP50ModuleDevice()
{
	deinit();
}

void KP50ModuleDevice::deinit()
{
	unkp50_close(handler);	
}

void KP50ModuleDevice::init()
{
	int err = unkp50_init(get_rsrc_addr(), 1, 1, &handler);//проверяем id устройства, но сброс не делаем, чтобы питание БКУПИ не выключалось
	if(err)
		throw KP50_Err("модуль КП100-30: инициализация завершилась с ошибкой", err);
}

KP50_CHANNELS KP50ModuleDevice::get_chan_nom(const char* memo)
{
	//const char** itr = std::find_if(lines, lines + line_count, bl::bind(&strcmp, memo, bl::_1) == 0);
	const char** itr = std::find_if(lines, lines + line_count, [memo](const char* str){return !strcmp(memo, str);});
	if(itr == lines + line_count)
		throw KP50_Err("Обращение к несуществующему каналу", -1);
	
	return KP50_CHANNELS(std::distance(lines, itr));
}

const char* KP50ModuleDevice::get_chan_memo(KP50_CHANNELS n)
{
	if(n < 0 || n > KPLAST)
		throw KP50_Err("Обращение к несуществующему индексу канала управления питанием", n);

	return lines[n];
}

int KP50ModuleDevice::switch_chan(KP50_CHANNELS n, bool on)
{
	int err = 0;
	if(err = unkp50_switch_channel(handler, n, on))
		get_error(n, err);

	if(n == KPALL_CHANNELS)
		return check_allchan_state(on);

	return get_chan_state(n) == on;
}

int KP50ModuleDevice::check_allchan_state(bool on)
{
	bool s[KPLAST - 1];

	for(KP50_CHANNELS chan = KPCHANNEL_1; chan != KPLAST; ++chan)
		s[chan - KPCHANNEL_1] = get_chan_state(chan);
	return  std::count_if(s, s + sizeof(s), std::bind2nd(std::equal_to<bool>(), on));
}

bool KP50ModuleDevice::get_chan_state(KP50_CHANNELS n)
{
	unsigned int err_code_mask = 0x400;
	ViUInt16 err_code;
	ViUInt16 warn_code;
	unsigned int res = unkp50_channel_state_Q(handler, n, &err_code, &warn_code);
	if (res)
		get_error(n, res);
	if((err_code & err_code_mask) != 0)
	{
		return true;
	}
	return false;
}

int KP50ModuleDevice::get_status(KP50_CHANNELS n, std::string& msg)
{
	static const char* err_msg[] = {	"напряжение обратной полярности на входе канала", 
										"значение напряжения на входе канала больше предельно допустимого", 
										"замыкание на корпус линии \"Вход+\" канала",
										"замыкание на корпус линии \"Вход-\" канала",
										"обратный ток в канале",
										"значение силы тока в канале больше предельно допустимого",
										"не включается реле цепи \"Выход+\" канала",
										"не включается реле цепи \"Выход-\" канала"};

	ViUInt16 state;
	ViUInt16 state2;
	unkp50_channel_state_Q(handler, n, &state, &state2);
	if(state)
		msg = err_msg[state - 1];

	return state;
}

double KP50ModuleDevice::get_i(KP50_CHANNELS n)
{
	return get_param(n, &unkp50_meas_I);
}

double KP50ModuleDevice::get_uin(KP50_CHANNELS n)
{
	return get_param(n, &unkp50_meas_Uin);
}

double KP50ModuleDevice::get_uout(KP50_CHANNELS n)
{
	return get_param(n, &unkp50_meas_Uout);
}

void KP50ModuleDevice::ThrowExceptions(bool enable)
{
	throw_exceptions = enable;
}

void KP50ModuleDevice::FormExceptionOnErrors()
{
	if(errors.empty())
		return;

	std::string err_msg = "";
	for(STRLIST::const_iterator itr = errors.begin(); itr != errors.end(); ++itr)
		err_msg += *itr;
	errors.clear();
	
	throw KP50_Err(err_msg.c_str());
}

void KP50ModuleDevice::get_error(KP50_CHANNELS chan, int stat)
{
	char buf[max_buf_size];
	unkp50_error_message(handler, stat, buf);
	QTextCodec* codec = QTextCodec::codecForName("CP1251");
	std::string msg = (boost::format("Ошибка канала %i 0x%X. %s") % chan % stat % codec->toUnicode(buf).toLocal8Bit().data()).str();
	throw_exceptions ?	throw KP50_Err(msg.c_str(), stat) :  
						errors.push_back  (msg);
}

double KP50ModuleDevice::get_param(KP50_CHANNELS n, ViStatus (__stdcall * func)(ViSession _vi, ViInt16 _chan, ViReal64*))
{
	ViReal64 Val = 0.0;
	ViStatus res = func(handler, n, &Val);
	if(res)
		get_error(n, res);

	return Val;
}

double KP50ModuleDevice::get_ChannelPower(const char* memo)
{
	return get_ChannelPower(get_chan_nom(memo));
}

double KP50ModuleDevice::get_ChannelPower(KP50_CHANNELS chan)
{
	KP50_CHANNELS start = chan;
	KP50_CHANNELS end = KPLAST;
	
	if(chan != KPALL_CHANNELS)
		end = ++chan;

	double P = 0.0;
	for (; start != end; ++start)
		P += get_i(start) * get_uout(start);

	return P;
}



void NPK_Power_Thread::run()
{
	execute = true;
	while (execute)
	{
		double cur_power = 0;
		for(KP50_CHANNELS chan = KPCHANNEL_1; chan != KPLAST; ++chan)
			cur_power += (kp50_handler->get_i(chan)*kp50_handler->get_uout(chan));
		
		if ( cur_power > max_power )
			emit overPower();
		Sleep(2000);
	}
}


