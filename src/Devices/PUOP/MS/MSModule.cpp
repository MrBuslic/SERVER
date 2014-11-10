#include "MSModule.h"
#include "MBASEModule.h"

#pragma warning (push, 0) 
// disabled warnings
#include <QTextCodec>
#include <QString>
#include <qcoreapplication.h>
#include <QSettings>
#include <unms.h>

#include <boost/format.hpp>
#include <boost/shared_ptr.hpp>
#pragma warning (pop) 


MSModule::MSModule()
{
	RenewDevices();
}

void MSModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MSModule, MSModuleDevice>(*this);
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

MSModuleDevice::MSModuleDevice(ViRsrc _addr) : HWMezonine(_addr), 
	def_osc5_opt(5e-9, 6e-6, 2.0, 20e-6, 10.0, 5e-7,1e-6, 6e-6)
{
	init();
	defaultSMOSCOptionsToFile(QCoreApplication::applicationDirPath() + 
		"/osc5_options.ini");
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
	char fmt_buffer[max_buf_size] = {0};
	unms_error_message (handler, err_code, fmt_buffer);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MS_Err((boost::format(msg) % err_code % 
		codec->toUnicode(fmt_buffer).toLocal8Bit().data()).str().c_str(), err_code);
}

void MSModuleDevice::init()
{
	hWaitSignal = NULL;
	if(int stat = unms_init(get_rsrc_addr(), 1/*производить идентификацию*/,
		1/*сбрасывать настройки при инициализации*/, &handler))
		format_message("МС: Ошибка инициализации %i (%s)", stat);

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

void MSModuleDevice::set_input(channel chan, syncSlope slope, 
	bool startTimer, bool translateOut)
{
	if (int stat = unms_chan_cfg(handler, chan, slope, startTimer, translateOut))
		format_message("МС: Ошибка конфигурации %i (%s)", stat);
}

/////////////////////////////////////////////////////////////////////////////////////////

void MSModuleDevice::allow_input(bool allowFlag)
{ 
	if (int stat = unms_input_trigger(handler, allowFlag))
		format_message("МС: Ошибка переключения входного реле %i (%s)", stat);
};

void MSModuleDevice::config_IRQ(channel chan, bool state)
{
	if (int stat = unms_irq_cfg(handler, chan, state))
		format_message("МС: Ошибка установки маски прерываний %i (%s)", stat);
}

void MSModuleDevice::reset_IRQ()
{
	if (int stat = unms_irq_reset(handler))
		format_message("МС: Ошибка сброса прерываний %i (%s)", stat);
}

bool MSModuleDevice::is_ready(channel chan)
{
	ViInt32 chanStateBuf[5];
	if (int stat = unms_irq_q(handler, chanStateBuf))
		format_message("МС: Ошибка опроса прерываний %i (%s)", stat);

	if (chan == CH_ALL)
		format_message("МС: Необходимо указать конкретный номер канала", 0);

	size_t chan_idx = static_cast<size_t>(chan) - 1;

	//QString tmp = QString("Chan states: %1 %2 %3 %4 %5\n").arg(chanStateBuf[0]).arg(chanStateBuf[1]).arg(chanStateBuf[2]).arg(chanStateBuf[3]).arg(chanStateBuf[4]);
	//OutputDebugStringA(tmp.toStdString().c_str());
	return (chanStateBuf[chan_idx] != 0); // УЗНАТЬ У ВОЛОШАНОВСКОГО КАКОЙ ЖЕ НОМЕР КАНАЛА
	//return false;
}

//static ViBoolean _VI_FUNCH EventHandler(ViSession mvi, ViBoolean* irq, void* pUserData)
//{
//	MSModuleDevice* pMSDev = reinterpret_cast<MSModuleDevice*>(pUserData);
//	pMSDev->setMeasurementReady();
//
//	return VI_FALSE; // запрет дальнейших прерываний 
//}
//
//void MSModuleDevice::waitForMeasurement()
//{
//	ResetEvent(hWaitSignal);
//	if (int stat = unms_installHandler(handler, &EventHandler, this))
//		format_message("Ошибка конфигурации обработчика прерывания МС %i (%s)", stat);
//
//	start(true);
//
//	if (WaitForSingleObject(hWaitSignal, measurement_timeout) == WAIT_TIMEOUT)
//		throw MS_Err("МС: истекло время ожидания измерения");
//}
//void MSModuleDevice::setMeasurementReady()
//{ 
//	SetEvent(hWaitSignal);
//	if (int stat = unms_installHandler(handler, nullptr, nullptr))
//		format_message("Ошибка сброса обработчика прерывания МС %i (%s)", stat);
//};

/////////////////////////////////////////////////////////////////////////////////////////

void MSModuleDevice::start(bool autoReset)
{
	if (int stat = unms_start(handler, autoReset))
		format_message("Ошибка запуска измерений МС %i (%s)", stat);
}

long long int MSModuleDevice::getTime(channel chan)
{
	ViUInt32 time1, time2;
	if(int stat = unms_time_q(handler, chan, &time1, &time2))
		format_message("МС: Ошибка запроса времени %i (%s)", stat);

	long long int ret = (static_cast<long long int>(time1) << 32) | time2;

	return ret;
}


int MSModule::getModelCode()
{
	return UNMS_MODEL_CODE;
}

int MSModuleDevice::queryTime(channel chan)
{
	ViUInt32 time1;
	ViUInt32 time2;
	int stat = unms_time_q(handler, chan, &time1, &time2);
	if(stat)
		format_message("Ошибка инициализации МС %i (%s)", stat);

	SErrorLog::Instance().writeln(QString("%1 %2").arg(time1).arg(time2));
	return 0;
}

OSC5Options MSModuleDevice::getSMOSC5OptionsByFile(QString fname)
{
	QString group_name = "SM";
	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);
	osc_settings.beginGroup(group_name);
	OSC5Options ret_opt(osc_settings.value("DT", def_osc5_opt.dt).toDouble(), 
						osc_settings.value("DELAY", def_osc5_opt.delay).toDouble(), 
						osc_settings.value("EVALUATE_LEVEL", def_osc5_opt.ev_lvl).toDouble(),
						osc_settings.value("TIME", def_osc5_opt.time).toDouble(),
						osc_settings.value("INPUT_RANGE", def_osc5_opt.input_range).toDouble(),
						osc_settings.value("DIVERGENCE", def_osc5_opt.div).toDouble(),
						osc_settings.value(QString("MIN_VAL"), def_osc5_opt.min_time).toDouble(),
						osc_settings.value(QString("MAX_VAL"), def_osc5_opt.max_time).toDouble());
	osc_settings.endGroup();
	return ret_opt;
};

void MSModuleDevice::defaultSMOSCOptionsToFile(QString fname)
{

	class
	{
	public:
		void operator()(QSettings* settings, QString groupName, OSC5Options options)
		{
			settings->beginGroup(groupName);
			if(!settings->contains("DT"))
				settings->setValue("DT", options.dt);
			if(!settings->contains("DELAY"))
				settings->setValue("DELAY", options.delay);
			if(!settings->contains("EVALUATE_LEVEL"))
				settings->setValue("EVALUATE_LEVEL", options.ev_lvl);
			if(!settings->contains("TIME"))
				settings->setValue("TIME", options.time);
			if(!settings->contains("INPUT_RANGE"))
				settings->setValue("INPUT_RANGE", options.input_range);

			if(!settings->contains("DIVERGENCE"))
				settings->setValue("DIVERGENCE", options.div);

			if(!settings->contains(QString("MIN_VAL")))
				settings->setValue(QString("MIN_VAL"), options.min_time);

			if(!settings->contains(QString("MAX_VAL")))
				settings->setValue(QString("MAX_VAL"), options.max_time);

			settings->endGroup();
			settings->sync();
		}
	} makeSMDefaultData;

	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);

	makeSMDefaultData(&osc_settings, "SM", def_osc5_opt);
}