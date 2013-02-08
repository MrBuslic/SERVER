#include "RFSWModule.h"

#pragma warning (push, 0)
#include <QApplication>
#include <QTextCodec>
#include <qsettings.h>

#include <unrfsw.h>
#pragma warning (pop)

RFSWModuleDevice::RFSWModuleDevice(ViRsrc _addr) : HWDevice(_addr), def_osc5_opt(200e-9, 6e-6, 1.0, 2048e-7, 10.0, 5e-7,1e-6, 64e-6)
{
	int err = unrfsw_init(_addr, 1, 1, &handler);
	if(err)
		throw RFSW_Err("модуль коммутатора RF SWITCH: Ошибка инициализации", err);

	defaultBRTKOSCOptionsToFile("osc5_options.ini");
}

RFSWModuleDevice::~RFSWModuleDevice()
{
	unrfsw_close(handler);
}

void RFSWModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
	unrfsw_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw RFSW_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

RFSWModule::RFSWModule()
{
	RenewDevices();
}

void RFSWModule::RenewDevices()
{
	SearchDevices<RFSWModuleDevice>("RFSW", UNRFSW_MODEL_CODE);
}

void RFSWModule::switchPort(int chan, int output)
{
	if((chan < 0) || (chan >6))
		(**this)->format_message("Коммутатор RF SWITCH: Ошибка конфигурации соединения - неверно задан номер входа. %i (%s)", 0);
	if((output < 1) || (output >4))
		(**this)->format_message("Коммутатор RF SWITCH: Ошибка конфигурации соединения - неверно задан номер выхода. %i (%s)", 0);
	int stat = unrfsw_switch((**this)->handler,chan,output);
	if(stat)
		(**this)->format_message("Коммутатор RF SWITCH: Ошибка соединения %i (%s)", stat);
}

bool RFSWModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return false;
	try
	{
		char tmp_str[RFSWModuleDevice::max_buf_size];

		ViInt16 test_res;

		err_msg = device;
		if(unrfsw_self_test((**this)->handler, &test_res, tmp_str))
		{
			QTextCodec* codec = QTextCodec::codecForName("CP1251");
			err_msg += codec->toUnicode(tmp_str);
			return false;
		}

		unrfsw_reset((**this)->handler);

		err_msg += ": протестирован успешно";
		(**this)->tested = true;
		return true;
	}
	catch(std::exception& err)
	{
		err_msg = err.what();
		res = false;
	}
	return res;
}


OSC5Options RFSWModuleDevice::getBRTKOSC5OptionsByFile(QString fname)
{
	QString group_name = "BRTK";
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

void RFSWModuleDevice::defaultBRTKOSCOptionsToFile(QString fname)
{
	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);

	osc_settings.beginGroup("BRTK");
	if(!osc_settings.contains("DT"))
		osc_settings.setValue("DT", def_osc5_opt.dt);
	if(!osc_settings.contains("DELAY"))
		osc_settings.setValue("DELAY", def_osc5_opt.delay);
	if(!osc_settings.contains("EVALUATE_LEVEL"))
		osc_settings.setValue("EVALUATE_LEVEL", def_osc5_opt.ev_lvl);
	if(!osc_settings.contains("TIME"))
		osc_settings.setValue("TIME", def_osc5_opt.time);
	if(!osc_settings.contains("INPUT_RANGE"))
		osc_settings.setValue("INPUT_RANGE", def_osc5_opt.input_range);

	if(!osc_settings.contains("DIVERGENCE"))
		osc_settings.setValue("DIVERGENCE", def_osc5_opt.div);

	if(!osc_settings.contains(QString("MIN_VAL")))
		osc_settings.setValue(QString("MIN_VAL"), def_osc5_opt.min_time);

	if(!osc_settings.contains(QString("MAX_VAL")))
		osc_settings.setValue(QString("MAX_VAL"), def_osc5_opt.max_time);

	osc_settings.endGroup();
	osc_settings.sync();
}
