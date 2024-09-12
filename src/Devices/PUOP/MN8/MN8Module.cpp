#include "MN8Module.h"
#include "MBASEModule.h"

#pragma warning (push, 0) 
#include <QTextCodec>
#include <QDate>
#include <QTime>

#include <unmn8i.h>

#include "Settings.h"

#pragma warning (pop)

#include <boost/format.hpp>
#ifndef MBK02_SERVER
void MN8Thread::set_logging(bool _logging)
{
	QMutexLocker lock(&logging_mtx);
	logging = !_logging;
	if (logging)
		ignor_next_pack = 2;
}


void MN8Thread::run()
{
	try
	{
		work = true;
		mn8_dev->reset(0);
		while (work)
		{
			QMutexLocker lock(&mn8_dev->mn8_mutex);
			{
				boost::shared_array<ViReal64> new_data = mn8_dev->get_new_data();
				QMutexLocker lock(&logging_mtx);
				if (logging)
					if (ignor_next_pack > 0)
						ignor_next_pack--;
					else
					{
						std::vector<MsgFromTMDB> tmp_msgs;
						MsgFromTMDB tmp_single_msg;
						for (int i = 0; i < mn8_dev->sample_count; i++)
						{
							tmp_single_msg.dt = (long long)(QDateTime::currentMSecsSinceEpoch());
							tmp_single_msg.tm_code = 1;

							double tmp_volt = new_data[i * 8 + 7];

							tmp_single_msg.value = tmp_volt;
							tmp_msgs.push_back(tmp_single_msg);

							//SRPCSignalClass::Instance().toLog(QString("========================== mn8 voltage %1 =================").arg(tmp_volt));
							if (i == 0)
								emit u_utechki_current(tmp_volt, leak_voltage);
							if (tmp_volt > leak_voltage)
							{
								SSignalClass::Instance().toProtocol(QString("Обнаружена утечка на корпус: %1В").arg(tmp_volt));
								emit u_utechki_current(tmp_volt, leak_voltage);
							}
						}
						emit u_utechki_current_db(tmp_msgs);
					}
			}
			Sleep(1000);
		}
		mn8_dev->stop_measuring();
	}
	catch (std::exception &err)
	{
		SSignalClass::Instance().toProtocol(err.what());
	}
	catch (...)
	{
		SSignalClass::Instance().toProtocol("Обнаружена неизвестная ошибка в потоке измерения симметричности утечки");
	}

}
#endif
MN8Module::MN8Module()
{
	RenewDevices();
}

void MN8Module::RenewDevices()
{
	SMBASEModule::Instance().SearchMezonines<MN8Module, MN8ModuleDevice>(*this);
}

int MN8Module::getModelCode()
{
	return UNMN8I_MODEL_CODE;
}


void MN8ModuleDevice::init()
{
	int stat = unmn8i_init(get_rsrc_addr(), 1/*производить идентификацию*/, 1/*сбрасывать настройки при инициализации*/, &handler);
	if(stat)
		format_message("Ошибка инициализации МН8И 0x%X (%s)", stat);
}

void MN8ModuleDevice::deinit()
{
	unmn8i_close(handler);
}

bool MN8Module::selfTest(const QString& device)
{
	bool res = false;

	if(!switchDevice(device))
		return res;

	try
	{
		char tmp_str[MN8ModuleDevice::max_buf_size];
		ViInt16 test_res;
		ViStatus self_status = unmn8i_self_test((**this)->handler, &test_res, tmp_str);
		if(self_status)
			(**this)->format_message("Ошибка тестирования МН8И %1 (%s)", self_status);
		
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

ViStatus _VI_FUNCH MyHandler(ViSession mvi,
       ViInt32 reason, ViPBoolean levelUp,
       ViPBoolean levelDown,ViAddr userdata)
{
	if (reason == UNMN8I_IRQ_PACKET_READY)
	{
		SSignalClass::Instance().toProtocol(("Прерывание готовности пакетов"));
		(*MN8Module::Instance())->set_received_flag(true);
		SSignalClass::Instance().toProtocol(("Остановка измерения"));
		(*MN8Module::Instance())->stop_measuring();
	}
	else
		SSignalClass::Instance().toProtocol(QString("Получено прерывание от МН8И с кодом %1").arg(reason));
	return 1;
}

void MN8ModuleDevice::reset(int seconds)
{
	running = false;
	int stat = unmn8i_reset(handler);
	//SSignalClass::Instance().toProtocol(("Рестарт мн8и"));
	if(stat)
		format_message("Мезонин МН8И: Ошибка сброса 0x%X (%s)", stat);
	stat = unmn8i_sample_period(handler, (seconds == 0) ? 0.1 : 0.005);
	if(stat)
		format_message("Мезонин МН8И: Ошибка задания периода 0x%X (%s)", stat);

	sample_count = ((double)seconds)/0.005;
	if (seconds == 0)
		stat = unmn8i_mode_cycle(handler, 0);//дискретизация - 5мс,  получится 10 секунд
	else
		if (seconds == -1)
			stat = unmn8i_mode_cycle(handler, 1);//дискретизация - 5мс,  получится 10 секунд
		else
			stat = unmn8i_mode_cycle(handler, sample_count);//дискретизация - 5мс,  получится 10 секунд

	if(stat)
		format_message("Мезонин МН8И: Ошибка установки непрерывного режима 0x%X (%s)", stat);

	if (seconds != 0)
	{
		stat = unmn8i_installHandler(handler, &MyHandler, NULL);
		if (stat)
			format_message("Мезонин МН8И: Ошибка установки обработчика прерываний 0x%X (%s)", stat);
	}

	stat = unmn8i_mask_interrupt(handler, true, false, false, true);
	if(stat)
		format_message("Мезонин МН8И: Ошибка установки маски прерываний 0x%X (%s)", stat);

	stat = unmn8i_sample_width_q(handler, &frame_width, NULL);
	if(stat)
		format_message("Мезонин МН8И: Ошибка получения размера кадра 0x%X (%s)", stat);

	ViUInt32 tmp_mem_size;
	stat = unmn8i_alloc_q(handler, &tmp_mem_size);
	if(stat)
		format_message("Мезонин МН8И: Ошибка получения размера выделенной памяти 0x%X (%s)", stat);

	//SSignalClass::Instance().toProtocol(QString("Мезонину МН8И выделено %1 кадров памяти").arg(tmp_mem_size));
	//if (seconds == 0) исключили потому что есть в старт_межуринг
	//{
	//	stat = unmn8i_input_trigger(handler, true);
	//	if (stat)
	//		format_message("Мезонин МН8И: Ошибка подключения входных реле 0x%X (%s)", stat);
	//	Sleep(100);
	//	stat = unmn8i_stop(handler);
	//	if (stat)
	//		format_message("Мезонин МН8И: Ошибка остановки измерений перед запуском 0x%X (%s)", stat);
	//	stat = unmn8i_start(handler);
	//	if (stat)
	//		format_message("Мезонин МН8И: Ошибка запуска измерений 0x%X (%s)", stat);
	//}
}

void MN8ModuleDevice::set_host(ViSession handle, QString _base_name)
{
	base_handle = handle;
	base_name = _base_name;

	int stat = unmn8i_connect(handler, base_handle, slot, VI_TRUE, VI_TRUE);
	if(stat)
		format_message("Мезонин МН8И: Ошибка соединения с носителем 0x%X (%s)", stat);

	reset(3);
	received_data = boost::shared_array<ViReal64>(new ViReal64[sample_count*frame_width]);
}
void MN8ModuleDevice::start_measuring(int seconds)
{
	mn8_mutex.lock();
	reset(seconds);
	//SSignalClass::Instance().toProtocol(("Рестарт выполнен"));
	received_flag = false;
	time_ended = false;
	int stat = unmn8i_input_trigger(handler, true);
	if(stat)
		format_message("Мезонин МН8И: Ошибка подключения входных реле 0x%X (%s)", stat);
	Sleep(100);
	stat = unmn8i_stop(handler);
	//SSignalClass::Instance().toProtocol(("мн8и остановлен"));
	if(stat)
		format_message("Мезонин МН8И: Ошибка остановки измерений перед запуском 0x%X (%s)", stat);
	stat = unmn8i_start(handler);
	//SSignalClass::Instance().toProtocol(("мн8и запущен"));
	if(stat)
		format_message("Мезонин МН8И: Ошибка запуска измерений 0x%X (%s)", stat);
	running = true;
	//timeout_timer.start(seconds*1000);
}
void MN8ModuleDevice::stop_measuring()
{
	timeout_timer.stop();
	int stat;

	stat = unmn8i_stop(handler);
	if(stat)
		format_message("Мезонин МН8И: Ошибка остановки измерений 0x%X (%s)", stat);
	stat = unmn8i_input_trigger(handler, false);
	if(stat)
		format_message("Мезонин МН8И: Ошибка отключения входных реле 0x%X (%s)", stat);
}

double MN8ModuleDevice::get_chan_val(int ch_num)
{
	ViUInt32 frames_read;
	int stat = unmn8i_read_packet(handler, 1, 1, received_data.get(), &frames_read);
	mn8_mutex.unlock();
	running = false;
	if (frames_read != 1)
		throw MN8_Err("Мезонин МН8И: Реальное число кадров в пакете не совпадает с требуемым.",1);
	return received_data[ch_num];
}


boost::shared_array<ViReal64> MN8ModuleDevice::get_chan_val()
{
	ViUInt32 frames_read;
	int stat = unmn8i_read_packet(handler, 1, 1, received_data.get(), &frames_read);
	mn8_mutex.unlock();
	running = false;
	if (frames_read != 1)
		throw MN8_Err("Мезонин МН8И: Реальное число кадров в пакете не совпадает с требуемым.", 1);
	return received_data;
}

class mn8_chan_indexes
{
public:
	mn8_chan_indexes() : begin_ind(-1), end_ind(-1) {}
	int begin_ind;
	int end_ind;
};

boost::shared_array<ViReal64> MN8ModuleDevice::get_new_data()
{
	ViUInt32 ready_frames;
	int stat = unmn8i_num_ready_data(handler, &ready_frames);
	if (stat)
		format_message("Мезонин МН8И: Ошибка запроса количества готовых данных 0x%X (%s)", stat);

	boost::shared_array<ViReal64> tmp_data = boost::shared_array<ViReal64>(new ViReal64[ready_frames*frame_width]);
	ViUInt32 frames_read;
	stat = unmn8i_read_packet(handler, 0, ready_frames, tmp_data.get(), &frames_read);
	if (stat)
		format_message("Мезонин МН8И: Ошибка запроса готовых данных 0x%X (%s)", stat);
	sample_count = frames_read;
	if (sample_count < ready_frames)
		throw MN8_Err("Мезонин МН8И: Реальное число кадров в пакете не совпадает с требуемым.", 1);

	return tmp_data;
}

bool MN8ModuleDevice::check_data(QList<int>& plus_chan, QList<int>& minus_chan)
{
	ViUInt32 frames_read;
	int stat = unmn8i_read_packet(handler, 1, sample_count, received_data.get(), &frames_read);
	if (frames_read < sample_count)
		throw MN8_Err("Мезонин МН8И: Реальное число кадров в пакете не совпадает с требуемым.",1);
	
	int begin_min = -1;
	int begin_max = -1;
	int end_min = -1;
	int end_max = -1;
	QMap<int, mn8_chan_indexes> mn8_indexes;
	
	bool success_flag = true;
	err_list.clear();
	for (int i=0; i< sample_count; i++)
	{
		for (int j = 0; j<frame_width; j++)
		{
			ViReal64& tmp_val = received_data[i*frame_width+j];
			if ((tmp_val < -100) || (tmp_val > 100))
			{
				err_list << QString("Значение на МН8И превышает разумные пределы (%1) (канал %2 кадр %3)").arg(tmp_val).arg(j+1).arg(i);
				success_flag = false;
			}
			if (tmp_val > voltage_level)
			{
				if ((!plus_chan.contains(j+1))&&(!minus_chan.contains(j+1)))
				{
					err_list << QString("Неожидаемая информация МН8И на канале %1 кадр %2").arg(j+1).arg(i);
					success_flag = false;
				}

				if ( plus_chan.contains(j+1)  || minus_chan.contains(j+1) )
				{
					if (mn8_indexes[j+1].end_ind != -1)
					{
						err_list << QString("Повторный импульс на канале %1 кадр %2.").arg(j+1).arg(i);
						success_flag = false;
					}
					if (mn8_indexes[j+1].begin_ind == -1)//фиксация начала импульса
					{
						mn8_indexes[j+1].begin_ind = i;
						if ( (begin_min == -1) || (i<begin_min) )
							begin_min = i;
						if ( (begin_max == -1) || (i>begin_max) )
							begin_max = i;
					}
				}
			}
			else
			{
				if ((plus_chan.contains(j+1)||minus_chan.contains(j+1))&&(mn8_indexes[j+1].begin_ind != -1)&&(mn8_indexes[j+1].end_ind == -1))//канал совпал и начало импульса зафиксировано
				{
					mn8_indexes[j+1].end_ind = i;
					if ( (end_min == -1) || (i<end_min) )
						end_min = i;
					if ( (end_max == -1) || (i>end_max) )
						end_max = i;
				}
			}
		}
	}	

	for (int i =0; i<plus_chan.count(); ++i)
	{
		int tmp_chan = plus_chan.at(i);
		if ( (mn8_indexes[tmp_chan].begin_ind == -1) || (mn8_indexes[tmp_chan].end_ind == -1) )
		{
			err_list << QString("Импульс на плюсовом канале %1 не зафиксирован.").arg(tmp_chan);
			success_flag = false;
		}
		else
		{
			int tmp_dlit = mn8_indexes[tmp_chan].end_ind - mn8_indexes[tmp_chan].begin_ind;
			if ( (tmp_dlit < interval_min) || (tmp_dlit > interval_max) )
			{
				err_list << QString("Длительность АИ на плюсовом канале не соответствует норме. (c %1 кадра по %2)").arg(mn8_indexes[tmp_chan].begin_ind).arg(mn8_indexes[tmp_chan].end_ind);
				success_flag = false;
			}
		}
	}

	for (int i =0; i<minus_chan.count(); ++i)
	{
		int tmp_chan = minus_chan.at(i);
		if ( (mn8_indexes[tmp_chan].begin_ind == -1) || (mn8_indexes[tmp_chan].end_ind == -1) )
		{
			err_list << QString("Импульс на минусовом канале %1 не зафиксирован.").arg(tmp_chan);
			success_flag = false;
		}
		else
		{
			int tmp_dlit = mn8_indexes[tmp_chan].end_ind - mn8_indexes[tmp_chan].begin_ind;
			if ( (tmp_dlit < interval_min) || (tmp_dlit > interval_max) )
			{
				err_list << QString("Длительность АИ на минусовом канале не соответствует норме. (c %1 кадра по %2)").arg(mn8_indexes[tmp_chan].begin_ind).arg(mn8_indexes[tmp_chan].end_ind);
				success_flag = false;
			}
		}
	}

	if (( (begin_max - begin_min) > chan_interval ) || ( (end_max - end_min) > chan_interval ))
	{
		err_list << QString("Несовпадение выдачи по шинам превышает 10 мс.");
		success_flag = false;
	}


	if (!success_flag)
	{
		QFile mn_file(QString("c:\\mn8frames\\%1_%2.txt").arg(QDate::currentDate().toString("dd.MM.yyyy")).arg(QTime::currentTime().toString("hh:mm:ss.zzz")));
		QTextStream mn_out(&mn_file);
		mn_file.open(QIODevice::WriteOnly | QIODevice::Text);
		mn_out.setCodec("UTF-8");

		for (int i=0; i< sample_count; i++)
		{
			QString tmp_mn;
			for (int j = 0; j<frame_width; j++)
			{
				tmp_mn += QString::number(received_data[i*frame_width+j])+" ";
			}
			mn_out << tmp_mn << "\n";
		}

		for (int j = 0; j< err_list.count(); j++)
			mn_out << err_list[j] << "\n";

		mn_file.close();
	}
	else
	{
		last_t = (end_max - begin_min)*5;
		average_u_minus = 0;
		for (int i = begin_max+2; i < end_min - 1; ++i)
			average_u_minus += received_data[i*frame_width + minus_chan.at(0)];
		average_u_minus /= (end_min - 1 - (begin_max+2));

		average_u_plus = 0;
		if (!plus_chan.isEmpty())
		{
			for (int i = begin_max+2; i < end_min - 1; ++i)
				average_u_plus += received_data[i*frame_width + plus_chan.at(0)];
			average_u_plus /= (end_min - 1 - (begin_max+2));
		}
	}

	mn8_mutex.unlock();
	running = false;
	return success_flag;
}

void MN8ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size] = {0};
	unmn8i_error_message (handler, err_code, tmp);
  static QTextCodec* codec = QTextCodec::codecForName("CP1251");
  throw MN8_Err((boost::format(msg) % err_code % codec->toUnicode(tmp).toLocal8Bit().data()).str().c_str(), err_code);
}

void MN8ModuleDevice::timer_timeout()
{
	if (!received_flag)
	{
		time_ended = true;
		stop_measuring();
	}
}

#ifndef MBK02_SERVER
MN8Thread::MN8Thread(MN8ModuleDevice* _dev) : QThread(), mn8_dev(_dev), logging(true), ignor_next_pack(0)
{
	SettingsManager config("Cometa", "СПО МКПА МЦА");
	leak_voltage = config.GetFloat("leak_voltage", 8.0f);
}
#endif