#include "MVI102Module.h"

#pragma warning (push, 0) 
// disabled warnings
#include <unmvi102.h>
#include <QTextCodec>
#pragma warning (pop)


#include <boost/format.hpp>
#include <bitset>

MVI102Module::MVI102Module()
{
	RenewDevices();
}

void MVI102ModuleDevice::init()
{
	int stat = unmvi102_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МВИ102 %i (%s)", stat);
}

void MVI102ModuleDevice::deinit()
{
	unmvi102_close(handler);
}

void MVI102Module::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MVI102Module, MVI102ModuleDevice>(*this);
}

int MVI102Module::getModelCode()
{
	return UNMVI102_MODEL_CODE;
}

bool MVI102Module::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MVI102ModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmvi102_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МВИ102 %i (%s)", self_status);
		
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


void MVI102ModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;
	int stat = unmvi102_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка соединения с носителем %i (%s)", stat);
}

void MVI102ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unmvi102_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw MVI102_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MVI102ModuleDevice::switch_bkupi(int vh1, int at)
{
	ViInt32 tmp_at28 = 0;
	ViInt32 tmp_at29 = 0;
	ViInt32 tmp_at30 = 0;
	ViInt32 tmp_at31 = 0;
	switch (at) 
	{
	case 28:
		tmp_at28 = 1;
		break;
	case 29:
		tmp_at29 = 1;
		break;
	case 30:
		tmp_at30 = 1;
		break;
	case 31:
		tmp_at31 = 1;
		break;
	case 0:
		break;
	default:
		throw std::exception("Неверный номер разъема");
	};
	int stat = unmvi102_switching_b(handler, vh1, &tmp_at28, &tmp_at29, &tmp_at30, &tmp_at31);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка коммутации БКУПИ %i (%s)", stat);
}

void MVI102ModuleDevice::switch_rius(int vh1, int at)
{
	ViInt32 tmp_at84 = 0;
	ViInt32 tmp_at85 = 0;
	ViInt32 tmp_at89 = 0;
	switch (at) 
	{
	case 84:
		tmp_at84 = 1;
		break;
	case 85:
		tmp_at85 = 1;
		break;
	case 89:
		tmp_at89 = 1;
		break;
	case 0:
		break;
	default:
		throw std::exception("Неверный номер разъема");
	};
	int stat = unmvi102_switching_r(handler, vh1, &tmp_at84, &tmp_at85, &tmp_at89);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка коммутации БКУПИ %i (%s)", stat);
}

void MVI102ModuleDevice::set_att_bkupi(double _att)
{
	int stat = unmvi102_attenuator_b(handler, _att);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка установки ослабления БКУПИ %i (%s)", stat);
	bkupi_att = _att;
}
void MVI102ModuleDevice::set_att_rius(double _att)
{
	int stat = unmvi102_attenuator_r(handler, _att);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка установки ослабления РИУС %i (%s)", stat);
	rius_att = _att;
}
void MVI102ModuleDevice::set_range_bkupi(double _low, double _high)
{
	unmvi102_change_limit_b(handler, _low, _high);
}
void MVI102ModuleDevice::set_range_rius(double _low, double _high)
{
	unmvi102_change_limit_r(handler, _low, _high);
}
void MVI102ModuleDevice::get_power_bkupi(double& _pow)
{
	ViReal64 tmp_buf;
	int stat = unmvi102_input_power(handler, 1, &tmp_buf);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка измерения мощности БКУПИ %i (%s)", stat);

	_pow = tmp_buf;
	_pow -= bkupi_att;
}
void MVI102ModuleDevice::get_power_rius(double& _pow)
{
	ViReal64 tmp_buf;
	int stat = unmvi102_input_power(handler, 2, &tmp_buf);
	if(stat)
		format_message("Мезонин МВИ102: Ошибка измерения мощности РИУС %i (%s)", stat);

	_pow = tmp_buf;
	_pow -= rius_att;
}