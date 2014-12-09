#include "MBASEModule.h"
#include "MBKOIModule.h"

#pragma warning (push, 0)
#include <QTextCodec>
#include <unmbkoi.h>

#include <qt/qapplication.h>
#pragma warning (pop)

#include <boost/format.hpp>
#include <qsettings.h>

MBKOIModule::MBKOIModule()
{
	RenewDevices();
}

void MBKOIModule::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MBKOIModule, MBKOIModuleDevice>(*this);
}

int MBKOIModule::getModelCode()
{
	return UNMBKOI_MODEL_CODE;
}

//////////////////////////////////////////////////////////////////

void MBKOIModuleDevice::init()
{
	int stat = unmbkoi_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации мезонина БКОИ %i (%s)", stat);

}

void MBKOIModuleDevice::deinit()
{
	unmbkoi_close(handler);
}

void MBKOIModuleDevice::start(bool cycle)
{
	if (int stat = unmbkoi_start(handler, cycle))
		format_message("Ошибка запуска выдачи на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::stop()
{
	if (int stat = unmbkoi_stop(handler))
		format_message("Ошибка остановки выдачи на мезонине БКОИ %i (%s)", stat);
	if (IsBusy())
		throw MBKOI_Err("Мезонин БКОИ занят после останова", -1);
};

void MBKOIModuleDevice::reset()
{
	ViSession nm_handler = get_base_handler();
	imSP = false;
	parSP = false;
	if (int stat = unmbkoi_reset(handler))
		format_message("Ошибка сброса мезонина БКОИ %i (%s)", stat);
	/*
	set_host(nm_handler, "");

	if (int stat = unmbase_reset(nm_handler))
		format_message("Ошибка сброса НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_out16(nm_handler, 0x0006, 0x0001))
		format_message("Ошибка unmbase_m_out16 (параметры 6, 1) НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_out16(nm_handler, 0x0004, 0x0000))
		format_message("Ошибка unmbase_m_out16 (параметры 4, 0) НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_out16(nm_handler, 0x0026, 0x0000))
		format_message("Ошибка unmbase_m_out16 (параметры 0x0026, 0) НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_out16(nm_handler, 0x000A, 0x0000))
		format_message("Ошибка unmbase_m_out16 (параметры 0x000A, 0) НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_out16(nm_handler, 0x000C, 0x0000))
		format_message("Ошибка unmbase_m_out16 (параметры 0x000C, 0) НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_out16(nm_handler, 0x000E, 0x0000))
		format_message("Ошибка unmbase_m_out16 (параметры 0x000E, 0) НМ БКОИ %i (%s)", stat);
	
	if (int stat = unmbase_m_first_delay(nm_handler, 1, 10))
		format_message("Ошибка вызова функции задержки первых данных НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_sample_width(nm_handler, 1, 8))
		format_message("Ошибка вызова функции установки ширины кадра НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_clock(nm_handler, 1, 20))
		format_message("Ошибка вызова функции установки периода опроса мезонина НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_trig_length(nm_handler, 1))
		format_message("Ошибка вызова функции установки вида сигнала ПУСК НМ БКОИ %i (%s)", stat);

	if (int stat = unmbase_m_mode(nm_handler, 1, 1))
		format_message("Ошибка вызова функции установки режима работы НМ БКОИ %i (%s)", stat);
		*/

};

void MBKOIModuleDevice::enableOutputs(bool ch1, bool ch2, bool ch3)
{
	if (int stat = unmbkoi_chan_select(handler, ch1, ch2, ch3))
		format_message("Ошибка установки режима каналов на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::setDataLength(int length)
{

	if (int stat = unmbkoi_data_len(handler, length))
		format_message("Ошибка установки объёма передаваемых данных на мезонине БКОИ %i (%s)", stat);
};

#include <fstream>
void MBKOIModuleDevice::loadData(const std::vector<ViInt8>& data, int dataOffset, bool doNotSave)
{
	/*
	std::ofstream ofs("c:/kadr.dat", std::ios::app);
	ofs << "Offs: " << dataOffset << " data : " ;
	std::copy(data.begin(), data.end(), std::ostream_iterator<unsigned short>(ofs, " : "));
	ofs << std::endl;
	*/

	if (int stat = unmbkoi_load_data(handler, dataOffset, data.size(), const_cast<ViInt8*>(&data[0])))
			format_message("Ошибка передачи данных в мезонин БКОИ %i (%s)", stat);

	if (!doNotSave)
		latestData.assign(data.begin(), data.end());
		imSP = true;
};

void MBKOIModuleDevice::ReapplyLatestConfig()
{
	if (int stat = unmbkoi_alloc(handler, 126 * 1024 * 1024)) //выделение мезонину 126 МБ
		format_message("Ошибка установки размера буфера данных на мезонине БКОИ %i (%s)", stat);
    reset();
	
	setFrameMode(pi8ModeFlag); // используем сохранённый флаг режима
	setDataLength(latestData.size());
	loadData(latestData, 0, true);
	setTransChannel(MAJOR_2_3); // 4)
	enableOutputs(true, true, true);
	configSync(syncSource, syncSource, syncSource);	// 5)
	//setInfoOutputMode(false, true, true); //6)
	setInfoOutputMode(outputModes[0], outputModes[1], outputModes[2]); //6)
	//!!!убрана повторная загрузка данных, т.к. Волошановский сделал повторный запуск без загрузки
};

void MBKOIModuleDevice::setInfoOutputMode(bool ch1, bool ch2, bool ch3)
{
	if (int stat = unmbkoi_invers(handler, ch1, ch2, ch3))
		format_message("Ошибка установки инверсиии на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::setTransChannel(CHANNEL_TRANS_MODE mode)
{
	if (int stat = unmbkoi_config_trans_ctrl(handler, mode))
		format_message("Ошибка установки канала управления передачей на мезонине БКОИ %i (%s)", stat);
};

void MBKOIModuleDevice::configSync(CHANNEL_TRANS_MODE ch1mode, CHANNEL_TRANS_MODE ch2mode, CHANNEL_TRANS_MODE ch3mode)
{
	if (int stat = unmbkoi_config_sync(handler, ch1mode, ch2mode, ch3mode))
		format_message("Ошибка конфигурирования импульсов прерываний на мезонине БКОИ %i (%s)", stat);
};

bool MBKOIModule::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MBKOIModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmbkoi_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования мезонина БКОИ %i (%s)", self_status);
		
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

void MBKOIModuleDevice::connectExits(int out1, int out2)
{
	if (int stat = unmbkoi_ext_connect(handler, out1, out2))
		format_message("Мезонин БКОИ: Ошибка подключения выходов БКОИ %i (%s)", stat); 
}

void MBKOIModuleDevice::setFrameMode(bool isPI8)
{
	pi8ModeFlag = isPI8;
	if (int stat = unmbkoi_config_frame_type(handler, pi8ModeFlag ? 1 : 0))
		format_message("Мезонин БКОИ: Ошибка установки режима кадра БКОИ %i (%s)", stat); 
};

void MBKOIModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	if (int stat = unmbkoi_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE))
		format_message("Мезонин БКОИ: Ошибка соединения с носителем %i (%s)", stat);
}

void MBKOIModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unmbkoi_error_message (handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MBKOI_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MBKOIModuleDevice::StoreConfiguration(CHANNEL_TRANS_MODE syncSrc, bool ch1mode, bool ch2mode, bool ch3mode)
{
	syncSource = syncSrc;
	outputModes[0] = ch1mode;
	outputModes[1] = ch2mode;
	outputModes[2] = ch3mode;
	parSP = true;
};

bool MBKOIModuleDevice::IsBusy()
{
	ViInt32 state, ch1stat, ch2stat, ch3stat;
	int stat = unmbkoi_state_q(handler, &state, &ch1stat, &ch2stat, &ch3stat);
	SSignalClass::Instance().toProtocol(QString("Запрос состояния БКОИ: статус: %1, канал 1: %2, канал 2: %3, канал 3: %4").arg(state).arg(ch1stat).arg(ch2stat).arg(ch3stat));
	if(stat)
		format_message("Ошибка запроса состояния мезонина БКОИ %i (%s)", stat);
	return (state == VI_TRUE);
}


MBKOIModuleDevice::MBKOIModuleDevice(ViRsrc _addr) 
	: HWMezonine(_addr), imSP(false), parSP(false), 
	def_osc5_opt(5e-9, 1e-6, 1.5, 2e-3, 10.0, 5e-7,1e-6, 6e-6)
{
	init();
	defaultOSCOptionsToFile(QCoreApplication::applicationDirPath() + "/osc5_options.ini");
	dataSender = boost::shared_ptr<BKOI_Sender>(new BKOI_Sender(this));
}

void MBKOIModuleDevice::TransmitCycle()
{
	ReapplyLatestConfig();
	start(); // 7)
};

bool MBKOIModuleDevice::IsInTransmitCycle()
{ 
	return dataSender->isRunning(); 
};

bool MBKOIModuleDevice::StartTransmitCycle(bool cycleFlag)
{
	if (!imSP || !parSP)
		return false;

	if (dataSender->isRunning())
		return false;

	//TransmitCycle(); // 7)
	//reset(); //!!уже не требуется
	stop();
	reset();
	ReapplyLatestConfig();
	start(); // 7) TBD: проверить эквивалентность
	Sleep(3500); // 8)

	int i=0;
	for (; i < 11; ++i) // 9)
	{
		if (!IsBusy())
		{
			if (cycleFlag) //9.1
				break;
			stop();				//9.2
			//Sleep(100);
			//if (IsBusy()) //NB: без контроля останова!
			SSignalClass::Instance().toLog("Имитация СП закончена (без сброса контроллера БКОИ)",
				ClientMessage::msgDebugLogging);
			return true;
		}
		Sleep(500);
	}
	if (i == 11) // 10)
	{
		SSignalClass::Instance().toLog("Контроллер БКОИ не освобождается при начальном запуске",
			ClientMessage::msgDebugLogging);
		reset();
		return false;
	}

	Sleep(3300); //11)
	if (IsBusy()) //12)
	{
		SSignalClass::Instance().toLog("Контроллер БКОИ не освобождается за ожидаемое время",
			ClientMessage::msgDebugLogging);
		reset();
		return false;
	}

	dataSender->start();	// 11+
	return true;
};

bool MBKOIModuleDevice::StopTransmitCycle()
{

	//if (!dataSender->isRunning())
	//		return false;

	dataSender->stop();

	Sleep(5000);
	stop();
	reset();
	return true;
};

// Background thread
/////////////////////////////////////////////////////////////////////////////////

void BKOI_Sender::run()
{
	stopRequest = false;
	cycleCount = 0;
	while(!stopRequest)
	{
		QApplication::processEvents();
		try
		{
			resetAndPostData(); //15)
			Sleep(3000); // 13)
		}
		catch(const std::exception& e)
		{
			parent->StopTransmitCycle();
			SSignalClass::Instance().toProtocol(QString("СООБЩЕНИЕ ОПЕРАТОРА ВКЛЮЧИТЬ_ИМИТ_СП. %1").arg(e.what()));
		};
		cycleCount++;
		SSignalClass::Instance().toProtocol(QString("Выполнено циклов имитации: %1").arg(cycleCount));
	};
	stopRequest = false;
}

void BKOI_Sender::resetAndPostData()
{
	int i=0;
	for (; (i<15) && (parent->IsBusy()); ++i) // 15.1
	{
		Sleep(100);
	}
	if (i == 15 && parent->IsBusy())
	{
	 throw MBKOI_Err("Контроллер БКОИ не освобождается за ожидаемое время", 0); // 15.2
	}
	parent->stop();
	//parent->start();

	parent->reset(); //	NB!	 //15.3 !!пока не надо
	parent->TransmitCycle();
}

void BKOI_Sender::stop()
{
	BKOI_Sender::stopRequest = true;
};

void BKOI_Sender::toLog(const QString& str)
{
	SSignalClass::Instance().toLog(str,
		ClientMessage::msgDebugLogging);
}

//////////////////////////////////////////////////////////////////////////////////
// TODO: FIXME: Artem: move out of here to a separate file/class
//OSC stuff
////////////////////////////////////////////////////////////////////////////////

OSC5Options MBKOIModuleDevice::getOSC5OptionsByFile(QString fname, QString signal_type, QString osc_mode)
{
	QString group_name = "BKOI";
	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);
	osc_settings.beginGroup(group_name);
	OSC5Options ret_opt(osc_settings.value("DT", def_osc5_opt.dt).toDouble(), 
						osc_settings.value("DELAY", def_osc5_opt.delay).toDouble(), 
						osc_settings.value("EVALUATE_LEVEL", def_osc5_opt.ev_lvl).toDouble(),
						osc_settings.value("TIME", def_osc5_opt.time).toDouble(),
						osc_settings.value("INPUT_RANGE", def_osc5_opt.input_range).toDouble(),
						osc_settings.value("DIVERGENCE/" + osc_mode, def_osc5_opt.div).toDouble(),
						osc_settings.value(QString("MIN_VAL/%1/%2").arg(signal_type).arg(osc_mode), def_osc5_opt.min_time).toDouble(),
						osc_settings.value(QString("MAX_VAL/%1/%2").arg(signal_type).arg(osc_mode), def_osc5_opt.max_time).toDouble());
	osc_settings.endGroup();
	return ret_opt;
};


void MBKOIModuleDevice::defaultOSCOptionsToFile(QString fname)
{
	if(!fname.contains(':'))
		fname = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(fname); 
	QSettings osc_settings(fname, QSettings::IniFormat);

	osc_settings.beginGroup("BKOI");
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

	if(!osc_settings.contains("DIVERGENCE/PI8"))
		osc_settings.setValue("DIVERGENCE/PI8", 5e-7);
	if(!osc_settings.contains("DIVERGENCE/PI15"))
		osc_settings.setValue("DIVERGENCE/PI15", 30e-9);

	/*if(!osc_settings.contains("FIXLEVEL/MIDDLE"))
		osc_settings.setValue("FIXLEVEL/MIDDLE", 1.5);
	if(!osc_settings.contains("FIXLEVEL/LOW"))
		osc_settings.setValue("FIXLEVEL/LOW", 0.7);
	if(!osc_settings.contains("FIXLEVEL/HIGH"))
		osc_settings.setValue("FIXLEVEL/HIGH", 2.2);*/

	QStringList st_list = QStringList() << "TI" << "SI" << "KI" << "SR";
	foreach(QString signal_type, st_list)
	{
		if(!osc_settings.contains(QString("MIN_VAL/%1/PI8").arg(signal_type)))
			osc_settings.setValue(QString("MIN_VAL/%1/PI8").arg(signal_type), 450e-9);

		if(!osc_settings.contains(QString("MAX_VAL/%1/PI8").arg(signal_type)))
			osc_settings.setValue(QString("MAX_VAL/%1/PI8").arg(signal_type), 600e-9);

		if(!osc_settings.contains(QString("MIN_VAL/%1/PI15").arg(signal_type)))
			osc_settings.setValue(QString("MIN_VAL/%1/PI15").arg(signal_type), 236e-9);

		if(!osc_settings.contains(QString("MAX_VAL/%1/PI15").arg(signal_type)))
			osc_settings.setValue(QString("MAX_VAL/%1/PI15").arg(signal_type), 350e-9);
	}
	osc_settings.endGroup();
	osc_settings.sync();
}
