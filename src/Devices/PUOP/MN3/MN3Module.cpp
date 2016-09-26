#include "MBASEModule.h"
#include "MN3Module.h"

#pragma warning (push, 0) 
#include <QTextCodec>
#include "MBASEModule.h"

#include <unmn3i.h>
//#if defined(__cplusplus) || defined(__cplusplus__)  //информтест
//}													//не закрыл
//#endif												//extern С
#pragma warning (pop)


MN3Module::MN3Module()
{
	RenewDevices();
}

void MN3Module::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MN3Module, MN3ModuleDevice>(*this);
}


int MN3Module::getModelCode()
{
	return UNMN3I_MODEL_CODE;
}

ViBoolean _VI_FUNCH MyHandlerMN3(ViSession mvi,
       ViInt32 reason, ViInt32 details, void* userdata)
{
	int a = *static_cast<int*>(userdata);
	SErrorLog::Instance().writeln("handler");
	if (reason == UNMN3I_EVENT_PACKET_READY)
	{
		(*SMN3Module::Instance())->set_received_flag(true);
		(*SMN3Module::Instance())->stop_measuring();
	}
	else
		SErrorLog::Instance().writeln("wrong reason");
	return true;
}

void MN3ModuleDevice::init()
{
	int stat = unmn3i_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МН3И 0x%X (%s)", stat);
	connect(&timeout_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
}

void MN3ModuleDevice::deinit()
{
	int stat = unmn3i_input_trigger(handler, 0/*все каналы*/, false);
	if(stat)
		format_message("Мезонин МН3И: Ошибка отключения входных реле 0x%X (%s)", stat);
	stat = unmn3i_close(handler);
	if(stat)
		format_message("Мезонин МН3И: Ошибка закрытия сеанса 0x%X (%s)", stat);
}

void MN3ModuleDevice::reset()
{
	int stat = unmn3i_reset(handler);
	if(stat)
		format_message("Мезонин МН3И: Ошибка сброса  0x%X (%s)", stat);

	stat = unmn3i_sample_period(handler, 0.6/sample_count);
	if(stat)
		format_message("Мезонин МН3И: Ошибка задания периода  0x%X (%s)", stat);

	stat = unmn3i_mode_cycle(handler, sample_count);//дискретизация - 1мс,  а нам нужна 1секунда
	if(stat)
		format_message("Мезонин МН3И: Ошибка установки непрерывного режима 0x%X (%s)", stat);
	int* bg = new int;
	*bg = 7;
	stat = unmn3i_installHandler(handler, &MyHandlerMN3, bg);
	if(stat)
		format_message("Мезонин МН3И: Ошибка присоединения обработчика 0x%X (%s)", stat);
	stat = unmn3i_sample_width_q(handler, 3, &frame_width, NULL);
	if(stat)
		format_message("Мезонин МН3И: Ошибка получения размера кадра 0x%X (%s)", stat);
	SErrorLog::Instance().writeln(QString("frame_width= %1").arg(frame_width));
	//stat = unmn3i_alloc(handler, 3*sample_count*frame_width*sizeof(ViReal64));
	//if(stat)
	//	format_message("Мезонин МН3И: Ошибка выделения памяти 0x%X (%s)", stat);

	stat = unmn3i_config_chans(handler, 7/*все каналы*/);
	if(stat)
		format_message("Мезонин МН3И: Ошибка конфигурации каналов 0x%X (%s)", stat);

	stat = unmn3i_config_events(handler, true, true);
	if(stat)
		format_message("Мезонин МН3И: Ошибка конфигурации прерываний 0x%X (%s)", stat);

	stat = unmn3i_input_trigger(handler, 0/*все каналы*/, true);
	if(stat)
		format_message("Мезонин МН3И: Ошибка подключения входных реле 0x%X (%s)", stat);
}

bool MN3Module::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MN3ModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmn3i_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МН3И %1 (%s)", self_status);
		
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

void MN3ModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmn3i_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МН3И: Ошибка соединения с носителем 0x%X (%s)", stat);

	reset();
	received_data = boost::shared_array<ViReal64>(new ViReal64[sample_count*frame_width]);
}
void MN3ModuleDevice::start_measuring()
{
	received_flag = false;
	time_ended = false;
	reset();
	std::fill(received_data.get(), received_data.get() + sample_count*frame_width, 0);
	int stat = unmn3i_start(handler);
	if(stat)
		format_message("Мезонин МН3И: Ошибка запуска измерений 0x%X (%s)", stat);
	SErrorLog::Instance().writeln("start");
	timeout_timer.start(1000);
	
}
void MN3ModuleDevice::stop_measuring()
{
	timeout_timer.stop();
	int stat = unmn3i_stop(handler);
	if(stat)
		format_message("Мезонин МН3И: Ошибка остановки измерений 0x%X (%s)", stat);
}

void MN3ModuleDevice::get_currents(QVariantList& currents)
{
	ViUInt32 frames_read;
	int stat = unmn3i_read_packet(handler, 1, sample_count, received_data.get(), &frames_read);
	if (frames_read < sample_count)
		throw MN3_Err(QString("Мезонин МН3И: Реальное число кадров в пакете не совпадает с требуемым. %1 %2").arg(sample_count).arg(frames_read).toLocal8Bit(),1);
	if (frame_width > 3)
		throw MN3_Err("Мезонин МН3И: Неверная ширина кадра.",1);

	QFile nk_file("c:\\nk.txt");
	QTextStream nk_out(&nk_file);
	nk_file.open(QIODevice::WriteOnly | QIODevice::Text);
	nk_out.setCodec("UTF-8");

	QFile k1_file("c:\\k1.txt");
	QTextStream k1_out(&k1_file);
	k1_file.open(QIODevice::WriteOnly | QIODevice::Text);
	k1_out.setCodec("UTF-8");

	QFile k2_file("c:\\k2.txt");
	QTextStream k2_out(&k2_file);
	k2_file.open(QIODevice::WriteOnly | QIODevice::Text);
	k2_out.setCodec("UTF-8");


	for (int i=0; i< sample_count; i++)
	{
		for (int j = 0; j<frame_width; j++)
		{
			/*
			if ((j == 0))
				nk_out << QString("%1\n").arg(received_data[i*frame_width+j]/0.00375);
			if ((j == 1))
				k1_out << QString("%1\n").arg(received_data[i*frame_width+j]/0.00375);
			if ((j == 2))
				k2_out << QString("%1\n").arg(received_data[i*frame_width+j]/0.00375);
			*/
			if ( (received_data[i*frame_width+j]/0.00375) > currents.at(j).toDouble())
				currents[j] = received_data[i*frame_width+j]/0.00375;
		}
		
	}	
	nk_file.close();
	k1_file.close();
	k2_file.close();
	SErrorLog::Instance().write("///////////////////Toki/////////////////\n");
	SErrorLog::Instance().write(QString("%1 %2 %3\n").arg(currents[0].toDouble()).arg(currents[1].toDouble()).arg(currents[2].toDouble()));
}

void MN3ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unmn3i_error_message (handler, err_code, tmp);
	static QTextCodec* codec = QTextCodec::codecForName("CP1251");
	throw MN3_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MN3ModuleDevice::timer_timeout()
{
	timeout_timer.stop();
	time_ended = true;
}