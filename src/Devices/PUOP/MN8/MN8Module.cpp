#include "MN8Module.h"
#include "MBASEModule.h"

#pragma warning (push, 0) 
#include <QTextCodec>
#include <QDate>
#include <QTime>

#include <unmn8i.h>
#if defined(__cplusplus) || defined(__cplusplus__)  //информтест
}													//не закрыл
#endif												//extern С
#pragma warning (pop)

#include <boost/format.hpp>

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
		(*SMN8Module::Instance())->set_received_flag(true);
		(*SMN8Module::Instance())->stop_measuring();
	}
	else
		SSignalClass::Instance().toProtocol(QString("Получено прерывание от МН8И с кодом %1").arg(reason));
	return 1;
}

void MN8ModuleDevice::reset(int seconds)
{
	int stat = unmn8i_reset(handler);
	if(stat)
		format_message("Мезонин МН8И: Ошибка сброса 0x%X (%s)", stat);
	stat = unmn8i_sample_period(handler, 0.005);
	if(stat)
		format_message("Мезонин МН8И: Ошибка задания периода 0x%X (%s)", stat);

	sample_count = ((double)seconds)/0.0005;
	stat = unmn8i_mode_cycle(handler, (seconds == 0) ? 1 : sample_count);//дискретизация - 5мс,  получится 10 секунд
	if(stat)
		format_message("Мезонин МН8И: Ошибка установки непрерывного режима 0x%X (%s)", stat);

	stat = unmn8i_installHandler(handler, &MyHandler, NULL);
	if(stat)
		format_message("Мезонин МН8И: Ошибка установки обработчика прерываний 0x%X (%s)", stat);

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
	reset(seconds);
	received_flag = false;
	time_ended = false;
	int stat = unmn8i_input_trigger(handler, true);
	if(stat)
		format_message("Мезонин МН8И: Ошибка подключения входных реле 0x%X (%s)", stat);
	Sleep(100);
	stat = unmn8i_stop(handler);
	if(stat)
		format_message("Мезонин МН8И: Ошибка остановки измерений перед запуском 0x%X (%s)", stat);
	stat = unmn8i_start(handler);
	if(stat)
		format_message("Мезонин МН8И: Ошибка запуска измерений 0x%X (%s)", stat);
	timeout_timer.start(10000);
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
	if (frames_read != 1)
		throw MN8_Err("Мезонин МН8И: Реальное число кадров в пакете не совпадает с требуемым.",1);
	return received_data[ch_num];
}

bool MN8ModuleDevice::check_data(QList<int>& plus_chan, QList<int>& minus_chan)
{
	ViUInt32 frames_read;
	int stat = unmn8i_read_packet(handler, 1, sample_count, received_data.get(), &frames_read);
	if (frames_read < sample_count)
		throw MN8_Err("Мезонин МН8И: Реальное число кадров в пакете не совпадает с требуемым.",1);
	int plus_begin = -1;
	int plus_end = -1;
	int minus_begin = -1;
	int minus_end = -1;
	bool success_flag = true;
	err_list.clear();
	QStringList tmp_mn_list;
	for (int i=0; i< sample_count; i++)
	{
		QString tmp_mn;
		for (int j = 0; j<frame_width; j++)
		{
			tmp_mn += QString::number(received_data[i*frame_width+j])+" ";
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

				if ( plus_chan.contains(j+1) )
				{
					if (plus_end != -1)
					{
						err_list << QString("Повторный импульс на плюсовом канале %1 кадр %2.").arg(j+1).arg(i);
						success_flag = false;
					}
					if (plus_begin == -1)//фиксация начала импульса
						plus_begin = i;
				}
				if ( minus_chan.contains(j+1) )
				{
					if (minus_end != -1)
					{
						err_list << QString("Повторный импульс на минусовом канале %1 кадр %2.").arg(j+1).arg(i);
						success_flag = false;
					}
					if (minus_begin == -1)//фиксация начала импульса
						minus_begin = i;
				}
			}
			else
			{
				if ((plus_chan.contains(j+1))&&(plus_begin != -1)&&(plus_end == -1))//канал совпал и начало импульса зафиксировано
					plus_end = i;

				if ((minus_chan.contains(j+1))&&(minus_begin != -1)&&(minus_end == -1))//канал совпал и начало импульса зафиксировано
					minus_end = i;
			}
		}
		tmp_mn_list << tmp_mn;
	}	
	if ((!plus_chan.isEmpty())&&((plus_begin == -1) || (plus_end == -1)))
	{
		err_list << ("Импульс на плюсовом канале не зафиксирован.");
		success_flag = false;
	}

	if ((!minus_chan.isEmpty())&&((minus_begin == -1) || (minus_end == -1)))
	{
		err_list << ("Импульс на минусовом канале не зафиксирован.");
		success_flag = false;
	}

	if  ((minus_begin!=-1) && ( ( (minus_end - minus_begin) < interval_min )||((minus_end - minus_begin) > interval_max)))
	{
		err_list << QString("Длительность АИ на минусовой шине не соответствует норме. (c %1 кадра по %2)").arg(minus_begin).arg(minus_end);
		success_flag = false;
	}

	if (!plus_chan.isEmpty())
	{

		if ((plus_begin!=-1)&&(((plus_end - plus_begin) < interval_min)||((plus_end - plus_begin) > interval_max)))
		{
			err_list << QString("Длительность АИ на плюсовой шине не соответствует норме. (c %1 кадра по %2)").arg(plus_begin).arg(plus_end);
			success_flag = false;
		}

		if ((plus_begin!=-1)&&(( abs(plus_begin - minus_begin) > chan_interval ) || ( abs(plus_end - minus_end) > chan_interval )))
		{
			err_list << QString("Несовпадение выдачи по плюсовым и минусовым шинам превышает 10 мс.");
			success_flag = false;
		}
	}

	if (!success_flag)
	{
		QFile mn_file(QString("c:\\mn8frames\\%1_%2.txt").arg(QDate::currentDate().toString("dd.MM.yyyy")).arg(QTime::currentTime().toString("hh:mm:ss.zzz")));
		QTextStream mn_out(&mn_file);
		mn_file.open(QIODevice::WriteOnly | QIODevice::Text);
		mn_out.setCodec("UTF-8");

		for (int j = 0; j< tmp_mn_list.count(); j++)
			mn_out << tmp_mn_list[j] << "\n";

		for (int j = 0; j< err_list.count(); j++)
			mn_out << err_list[j] << "\n";

		mn_file.close();
	}
	else
	{
		last_t = (minus_end - minus_begin)*5;
		average_u_minus = 0;
		for (int i = minus_begin+2; i < minus_end - 1; ++i)
			average_u_minus += received_data[i*frame_width + minus_chan.at(0)];
		average_u_minus /= (minus_end - 1 - (minus_begin+2));

		average_u_plus = 0;
		for (int i = plus_begin+2; i < plus_end - 1; ++i)
			average_u_plus += received_data[i*frame_width + plus_chan.at(0)];
		average_u_plus /= (plus_end - 1 - (plus_begin+2));
	}

	SErrorLog::Instance().write("\n");
	for (int j = 0; j< err_list.count(); j++)
		SErrorLog::Instance().writeln(err_list[j]);
	
	return success_flag;
}

void MN8ModuleDevice::format_message(const char* msg, int err_code)
{
	char tmp[max_buf_size];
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