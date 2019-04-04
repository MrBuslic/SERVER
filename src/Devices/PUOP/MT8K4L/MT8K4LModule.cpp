#include "MBASEModule.h"
#include "MT8K4LModule.h"

#pragma warning (push, 0) 
#include <QTextCodec>

extern "C"
{
	#include <unmt8k4l.h>
}
#pragma warning (pop)

#include <boost/format.hpp>

MT8K4LModule::MT8K4LModule()
{
	RenewDevices();
	add_dep("Термодатчики БСДК,ОНА БКУПИ");
	add_dep("Термодатчики УКП");
	add_dep("Нагреватели");
}

void MT8K4LModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MT8K4LModule, MT8K4LModuleDevice>(*this);
}

bool MT8K4LModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MT8K4LModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmt8k4l_self_test((**this)->handler, 
			&test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МТ8-4Л %1 (%s)", self_status);
		
		err_msg = device+": протестирован успешно";
		(**this)->tested = true;
		(**this)->reset_settings();
		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}

ViReal64* MT8K4LModuleDevice::GetData()
{
	int err = unmt8k4l_input_trigger(handler, true);
	if(err)
		format_message("Ошибка переключения входных реле МТ8-4Л 0x%X (%s)", err);
	Sleep(300);//задержка для подключения реле
	ViUInt16 frame_width;
	ViUInt16 width_in_bytes;
	err = unmt8k4l_sample_width_q(handler, &frame_width, &width_in_bytes);
	// FIXME: Oleg: потенциальная утечка
	ViReal64* buff = new ViReal64[frame_width];
	ViUInt32 begin_time;
	ViUInt32 duration;
	err = unmt8k4l_start(handler);
	if(err)
		format_message("Ошибка чтения каналов МТ8-4Л 0x%X (%s)", err);
	err = unmt8k4l_start(handler);
	Sleep(300);//задержка для получения данных

	err = unmt8k4l_read_sample (handler, buff, &begin_time, &duration);
	if(err)
		format_message("Ошибка чтения кадра МТ8-4Л 0x%X (%s)", err);

	err = unmt8k4l_input_trigger(handler, false);
	if(err)
		format_message("Ошибка переключения входных реле МТ8-4Л 0x%X (%s)", err);

	return buff;
}

void MT8K4LModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmt8k4l_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МТ8-4Л: Ошибка соединения с носителем %i (%s)", stat);

	reset_settings();
}

void MT8K4LModuleDevice::reset_settings()
{
	ViUInt32 tmp;
	int stat = unmt8k4l_alloc_q(handler, &tmp);
	if (stat)
		format_message("Мезонин МТ8-4Л: Ошибка определения памяти  %i (%s)", stat);

	if (!tmp)
	{
		stat = unmt8k4l_alloc(handler, 10); //объем в кадрах >=1
		if (stat)
			format_message("Мезонин МТ8-4Л: Ошибка выделения памяти  %i (%s)", stat);
	}

	stat = unmt8k4l_mode_1(handler);
	if (stat)
		format_message("Мезонин МТ8-4Л: Ошибка установки одиночного режима  %i (%s)", stat);

	stat = unmt8k4l_sample_period(handler, 0.05, 1);
	if (stat)
		format_message("Мезонин МТ8-4Л: Ошибка установки настроек семплирования  %i (%s)", stat);
}

void MT8K4LModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unmt8k4l_error_message (handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MT8K4L_Err((boost::format(msg) % err_code % 
		codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MT8K4LModuleDevice::init()
{
	int stat = unmt8k4l_init(get_rsrc_addr(), 1/*производить идентификацию*/, 
		1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МТ8-4Л %i (%s)", stat);
}

void MT8K4LModuleDevice::deinit()
{
	unmt8k4l_close(handler);
}

int MT8K4LModule::getModelCode() 
{
	return UNMT8K4L_MODEL_CODE;
}
