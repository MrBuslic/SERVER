#include "MBASEModule.h"
#include "MDSModule.h"

#pragma warning (push, 0) 
#include <QTextCodec>

extern "C"
{
	#include <unmds32.h>
}
#include <boost/format.hpp>
#pragma warning (pop)


MDSModule::MDSModule()
{
	RenewDevices();
	add_dep("ЦБК,ЛКА 14Р733");
	add_dep("ЛКА 14Р732,ОНА");
}

void MDSModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MDSModule, MDSModuleDevice>(*this);
}

bool MDSModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MDSModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmds32_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МДС32 %1 (%s)", self_status);
		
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

unsigned int MDSModuleDevice::GetTelemetry(const unsigned int mask)
{
	int err = unmds32_input_trigger(handler, true);
	if(err)
		format_message("Ошибка переключения входных реле МДС32 0x%X (%s)", err);

	ViUInt32 buff;
	ViUInt32 begin_time;
	ViUInt32 duration;
	err = unmds32_start(handler);
	if(err)
		format_message("Ошибка чтения каналов МДС32 0x%X (%s)", err);

	Sleep(100);//задержка для получения данных

	err = unmds32_read_sample (handler, &buff, &begin_time, &duration);
	if(err)
		format_message("Ошибка чтения кадра МДС32 0x%X (%s)", err);

	err = unmds32_input_trigger(handler, false);
	if(err)
		format_message("Ошибка переключения входных реле МДС32 0x%X (%s)", err);

	return (buff & mask);
}

bool MDSModule::checkCBKtelemetry()
{
	return ((**this)->GetTelemetry(0xFE) != 0xFE);
}

void MDSModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmds32_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МДС32: Ошибка соединения с носителем %i (%s)", stat);

	ViUInt32 tmp;
	stat = unmds32_alloc_q(handler, &tmp);
	if(stat)
		format_message("Мезонин МДС32: Ошибка определения памяти  %i (%s)", stat);

	if (!tmp)
	{
		stat = unmds32_alloc(handler, 10); //объем в кадрах >=1
		if(stat)
			format_message("Мезонин МДС32: Ошибка выделения памяти  %i (%s)", stat);
	}
}

void MDSModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unmds32_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw MDS_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MDSModuleDevice::init()
{
	int stat = unmds32_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МДС32 %i (%s)", stat);
}

void MDSModuleDevice::deinit()
{
	unmds32_close(handler);
}

int MDSModule::getModelCode() 
{
	return UNMDS32_MODEL_CODE;
}
