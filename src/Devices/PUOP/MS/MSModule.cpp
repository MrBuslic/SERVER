#include "MSModule.h"
#include "MBASEModule.h"

#pragma warning (push, 0) 
// disabled warnings
#include <QTextCodec>
#include <unms.h>

#include <boost/format.hpp>
#include <boost/shared_ptr.hpp>
#pragma warning (pop) 


MSModule::MSModule()
{
	SMBASEModule::Instance().SearchMezonines<MSModule, MSModuleDevice>(*this);
	//add_dep("РБШ");
}

bool MSModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MSModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unms_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МС %1 (%s)", self_status);
		
		err_msg = device+": протестирован успешно";

		res = true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}


void MSModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;
	int stat = unms_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МС: Ошибка соединения с носителем %i (%s)", stat);
}

void MSModuleDevice::format_message(const char* msg, int err_code)
{
	char fmt_buffer[max_buf_size];
	unms_error_message (handler, err_code, fmt_buffer);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw MS_Err((boost::format(msg) % err_code % codec->toUnicode(fmt_buffer).toLocal8Bit().data()).str().c_str(), err_code);
}

void MSModuleDevice::init()
{
  hWaitSignal = NULL;
	if(int stat = unms_init(addr, 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler))
		format_message("Ошибка инициализации МС %i (%s)", stat);

  // unnamed non-signaled manual trigger event
  hWaitSignal = CreateEvent(NULL, TRUE, FALSE, NULL);
}

void MSModuleDevice::deinit()
{
  if (hWaitSignal)
  {
    CloseHandle(hWaitSignal);
    hWaitSignal = NULL;
  }
	unms_close(handler);
}

void MSModuleDevice::set_slot(int _slot)
{
	slot = _slot;
}

void MSModuleDevice::set_input(channel chan, syncSlope slope, 
  bool startTimer, bool translateOut)
{
  if (int stat = unms_chan_cfg(handler, chan, slope, startTimer, translateOut))
    format_message("Ошибка конфигурации МС %i (%s)", stat);
}

static ViBoolean _VI_FUNCH EventHandler(ViSession mvi, ViBoolean* irq, void* pUserData)
{
  MSModuleDevice* pMSDev = reinterpret_cast<MSModuleDevice*>(pUserData);
  pMSDev->setMeasurementReady();

  return VI_FALSE; // запрет дальнейших прерываний 
}

void MSModuleDevice::waitForMeasurement()
{
  ResetEvent(hWaitSignal);
  if (int stat = unms_installHandler(handler, &EventHandler, this))
    format_message("Ошибка конфигурации обработчика прерывания МС %i (%s)", stat);

  start(true);

  if (WaitForSingleObject(hWaitSignal, measurement_timeout) == WAIT_TIMEOUT)
    throw MS_Err("МС: истекло время ожидания измерения");
}

void MSModuleDevice::setMeasurementReady()
{ 
  SetEvent(hWaitSignal);
  if (int stat = unms_installHandler(handler, nullptr, nullptr))
    format_message("Ошибка сброса обработчика прерывания МС %i (%s)", stat);
};

void MSModuleDevice::start(bool autoReset)
{
  if (int stat = unms_start(handler, autoReset))
    format_message("Ошибка запуска измерений МС %i (%s)", stat);}

int MSModuleDevice::queryTime()
{
	ViUInt32 time1;
	ViUInt32 time2;
	int stat = unms_time_q(handler, 0, &time1, &time2);
	if(stat)
		format_message("Ошибка инициализации МС %i (%s)", stat);

	SErrorLog::Instance().writeln(QString("%1 %2").arg(time1).arg(time2));
	return 0;
}

int MSModule::getModelCode()
{
	return UNMS_MODEL_CODE;
}

long long int MSModuleDevice::getTime()
{
  ViUInt32 time1, time2;
  if(int stat = unms_time_q(handler, 0, &time1, &time2))
    format_message("МС: Ошибка запроса времени %i (%s)", stat);

  long long int ret = time1 << 32 | time2;

  return ret;
}


