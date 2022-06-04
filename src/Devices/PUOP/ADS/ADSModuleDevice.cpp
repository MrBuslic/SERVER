#pragma warning (push, 0)
extern "C"
{
	#include <unads128.h>
}

#include "ADSModule.h"
#include <QTextCodec>
#include <bitset>
#include <QTimer>
#include <qdebug.h>
#pragma warning (pop)


boost::shared_ptr<ADSModuleDevice> ADSModule::switch_to_device(int num)
{
	QMap<int,boost::shared_ptr<ADSModuleDevice> >::iterator itr = dev_map.find(num);
	if (itr == dev_map.end())
		throw ADS_Err(QString("Устройство %1 не назначено").arg(num).toStdString().c_str(), 1);
	return itr.value();
}


ViStatus _VI_FUNCH MyHandler(ViSession vi)
{
	ADSModule::Instance().emitAIchanged();
	return 1;
}

void ADSModuleDevice::init()
{
	int err = unads128_init(get_rsrc_addr(), 1, 1, &handler);
	if(err)
		throw ADS_Err("модуль АДС-128: Ошибка инициализации", err);
	ads_data = ADS_SHORT_FRAME(new BYTE[word_count]);

	err = unads128_install_handler(handler, &MyHandler);

}
void ADSModuleDevice::deinit()
{
	unads128_close(handler);
}

ADSModuleDevice::~ADSModuleDevice()
{
	deinit();
}

void ADSModuleDevice::get_data()
{
	ads_reader->stop();
	ads_reader->wait();
	if (ads_reader->get_err_flag())
		throw ADS_Err(ads_reader->get_err_msg().toLocal8Bit(), 1);
	if (NPKflag)
		startNPKControl();
}

void ADSModuleDevice::startNPKControl()
{
	int err = unads128_stop(handler);
	if(err)
		throw ADS_Err("модуль АДС-128: Ошибка остановки устройства", err);

	err = unads128_start_check(handler);
	if(err)
		throw ADS_Err("модуль АДС-128: Ошибка запуска процесса контроля смены состояний", err);


	NPKflag = true;
}

void ADSModuleDevice::stopNPKControl()
{
	int err = unads128_stop(handler);
	if(err)
		throw ADS_Err("модуль АДС-128: Ошибка остановки устройства", err);
	
	NPKflag = false;
}

void ADSModuleDevice::start_measuring()
{
	if (NPKflag)
	{
		int err = unads128_stop(handler);
		if(err)
			throw ADS_Err("модуль АДС-128: Ошибка остановки устройства", err);
	}
	if (ads_reader)
	{
		if (ads_reader->isRunning())
			throw ADS_Err("модуль АДС-128: Ошибка запуска измерений. Поток уже запущен.", 1);
		delete ads_reader;
	}
	ads_vect.clear();
	ads_reader = new ADSReader(&ads_vect, handler);
	ads_reader->start();
}

bool ADSModuleDevice::check_vect_imm(INT_VECT chans)
{
	ads_vect.clear();
	ADS_FRAME tmp_data(new WORD[16]);
	int err = unads128_input(handler, tmp_data.get());
	if(err)
		throw ADS_Err("модуль АДС-128: Ошибка чтения зарегистрированных данных", err);
	ads_vect << tmp_data;
	return check_data(chans);
}
bool ADSModuleDevice::equal(WORD chan, int j)
{
	bool flag = ((chan & (1 << (2*j))) == 0);
	return ( ((chan & (1 << (2*j+1))) == 0) == flag);
}
bool ADSModuleDevice::equal(WORD chan1, WORD chan2, int j)
{
	return ( (chan1 & (1 << (2*j)) ) == (chan2 & (1 << (2*j)) ) );
}
bool ADSModuleDevice::get_data_changed()
{
	std::fill(ads_data.get(), ads_data.get()+word_count, 0);
	if (ads_vect.isEmpty())
		throw ADS_Err("модуль АДС-128: Нет зарегистрированных данных", 1);
	ADS_FRAME init_frame = ads_vect[0];
	
	ErrorLog::Instance().writeln("////////////////////////////////////");
	bool data_changed = false;
	int mm = 0;
	int temp = 0;
	for (ADS_VECT::Iterator itr=(ads_vect.begin()+1); itr!=ads_vect.end();itr++)
	{
		++mm;
		ErrorLog::Instance().writeln(QString("/////////////ads_frame%1//////////////").arg(mm));
		for (int i=0; i<word_count; i++)
		{
			ErrorLog::Instance().writeln(QString::number((*itr)[i]));
			for (int j=0; j<8; j++)//размер DWORD / 2
				if ( equal((*itr)[i], j) && !equal((*itr)[i], init_frame[i], j) )
				{
					temp = i * 8 + j + 1;
					if ((temp != 111) && (temp != 112) && (temp != 127) && (temp != 128))
					{
						data_changed = true;
						ads_data[i] |= (1 << j);					
					}

					/*data_changed = true;
					ads_data[i] |= (1 << j);*/
					
				}
		}
	}
	ErrorLog::Instance().writeln("////////////////////////////////////");

	return data_changed;
}

void ADSModuleDevice::print_channels()
{
	err_list.clear();
	for (int i = 0; i < word_count; i++)
	{
		for (int j = 0; j < 8; j++)//размер DWORD / 2
		{
			if ((ads_data[i] & (1 << j)) != 0)
				err_list << QString("Есть лишний сигнал %1").arg(8 * i + j + 1);
		}

	}
}

bool ADSModuleDevice::check_data(INT_VECT chans)
{
	bool compare_flag = true;
	err_list.clear();
	for (int i=0; i<word_count; i++)
	{
		ErrorLog::Instance().writeln(QString::number(ads_data[i]));
		for (int j=0; j<8; j++)//размер DWORD / 2
		{
			bool need_flag;
			bool found_flag;
			if (found_flag = ((ads_data[i] & (1<<j) ) != 0))
				ErrorLog::Instance().writeln(QString("Есть сигнал в i=%1 j=%2.").arg(i).arg(j));
			if (need_flag = (std::find(chans.begin(), chans.end(), 8*i+j+1)!= chans.end()))
				ErrorLog::Instance().writeln(QString("Хотим сигнал в i=%1 j=%2.").arg(i).arg(j));

			if (found_flag && (!need_flag))
			{
				err_list << QString("Есть лишний сигнал %1").arg(8*i+j+1);
				compare_flag = false;
			}

			if (need_flag && (!found_flag))
			{
				err_list << QString("Отсутствует сигнал %1").arg(8*i+j+1);
				compare_flag = false;
			}

		}
	}
	return compare_flag;
}

bool ADSModuleDevice::check_data_pyro(INT_VECT chans)
{
	bool res = true;

	for (int i=pyro_ads_start_chan; i<( word_count* 8); i++)
	{
		if((i == (pyro_ads_start_chan+14)) || 
			(i ==(pyro_ads_start_chan+15)) ||
			(i == (pyro_ads_start_chan+30)) ||
			(i == (pyro_ads_start_chan+31)))
			continue;

		if (std::find(chans.begin(), chans.end(), i+1)!= chans.end())
		{
			//найдено
			if ( (pyro_channels[i].pyro_impulses[BELOW].count() == 1) && (pyro_channels[i].pyro_impulses[ABOVE].count() == 2) )
			{
				int tmp_len = pyro_channels[i].pyro_impulses[BELOW][0].end_ind - pyro_channels[i].pyro_impulses[BELOW][0].begin_ind;
				if ( (tmp_len < 1) || (tmp_len > 20) )
				{
					res = false;
					err_list << QString("Длительность импульса не норма на канале %1 (%2 импульсов)").arg(i+1).arg(tmp_len);
					err_list << "Импульсы ниже:";
					for (int j = 0; j < pyro_channels[i].pyro_impulses[BELOW].count(); j++)
						err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[BELOW][j].begin_ind).arg(pyro_channels[i].pyro_impulses[BELOW][j].end_ind);
					err_list << "Импульсы между:";
					for (int j = 0; j < pyro_channels[i].pyro_impulses[BETWEEN].count(); j++)
						err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[BETWEEN][j].begin_ind).arg(pyro_channels[i].pyro_impulses[BETWEEN][j].end_ind);
					err_list << "Импульсы над:";
					for (int j = 0; j < pyro_channels[i].pyro_impulses[ABOVE].count(); j++)
						err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[ABOVE][j].begin_ind).arg(pyro_channels[i].pyro_impulses[ABOVE][j].end_ind);

				}
			}
			else
			{
				res = false;
				err_list << QString("Не норма на ожидаемом канале %1").arg(i+pyro_ads_start_chan+1);

				err_list << "Импульсы ниже:";
				for (int j = 0; j < pyro_channels[i].pyro_impulses[BELOW].count(); j++)
					err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[BELOW][j].begin_ind).arg(pyro_channels[i].pyro_impulses[BELOW][j].end_ind);
				err_list << "Импульсы между:";
				for (int j = 0; j < pyro_channels[i].pyro_impulses[BETWEEN].count(); j++)
					err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[BETWEEN][j].begin_ind).arg(pyro_channels[i].pyro_impulses[BETWEEN][j].end_ind);
				err_list << "Импульсы над:";
				for (int j = 0; j < pyro_channels[i].pyro_impulses[ABOVE].count(); j++)
					err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[ABOVE][j].begin_ind).arg(pyro_channels[i].pyro_impulses[ABOVE][j].end_ind);

			}
		}
		else
		{
			if ( (pyro_channels[i].pyro_impulses[BETWEEN].count() != 0) || (pyro_channels[i].pyro_impulses[BELOW].count() != 0) )
			{
				res = false;
				err_list << QString("Не норма на неожидаемом канале %1").arg(i+1);
				err_list << "Импульсы ниже:";
				for (int j =0; j < pyro_channels[i].pyro_impulses[BELOW].count(); j++)
					err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[BELOW][j].begin_ind).arg(pyro_channels[i].pyro_impulses[BELOW][j].end_ind);
				err_list << "Импульсы между:";
				for (int j =0; j < pyro_channels[i].pyro_impulses[BETWEEN].count(); j++)
					err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[BETWEEN][j].begin_ind).arg(pyro_channels[i].pyro_impulses[BETWEEN][j].end_ind);
				err_list << "Импульсы над:";
				for (int j =0; j < pyro_channels[i].pyro_impulses[ABOVE].count(); j++)
					err_list << QString(" Начало импульса %1 конец импульса %2").arg(pyro_channels[i].pyro_impulses[ABOVE][j].begin_ind).arg(pyro_channels[i].pyro_impulses[ABOVE][j].end_ind);
			}

		}

	}
	return res;
}

bool ADSModuleDevice::check_shortcuts()
{
	bool res = true;
	for (int i=pyro_ads_start_chan; i< (word_count * 8); i++)
	{
		if((i == (pyro_ads_start_chan+14)) ||
			(i == (pyro_ads_start_chan+15)) ||
			(i == (pyro_ads_start_chan+30)) ||
			(i == (pyro_ads_start_chan+31)))
			continue;
		if (pyro_channels[i].pyro_impulses[BELOW].count() != 0)
		{
			err_list << QString("КЗ на 0 на канале %1").arg(i+1);
			res = false;
		}
		if (pyro_channels[i].pyro_impulses[ABOVE].count() != 0)
		{
			err_list << QString("КЗ на 27 на канале %1").arg(i+1);
			res = false;
		}
	}
	return res;
}

void ADSModuleDevice::read_data_pyro()
{
	err_list.clear();
	pyro_channels.clear();
	if (ads_vect.isEmpty())
		throw ADS_Err("модуль АДС-128: Нет зарегистрированных данных", 1);

	for (int i = 0; i< (word_count * 8); i++)
		pyro_channels << PyroChannel();

	QFile tmp_out_file("d:/pyro/pyro_" + QDateTime::currentDateTime().toString("ddMMyy_hhmmsszzz") + ".log");
	tmp_out_file.open(QIODevice::WriteOnly);
	QTextStream tmp_out_stream(&tmp_out_file);
	SSignalClass::Instance().toLog(QString("АДС-128: сэмплов для контроля подрыва - %1").arg(ads_vect.count()));
	tmp_out_stream << QString("all samples %1\n").arg(ads_vect.count());
	//ErrorLog::Instance().writeln("////////////////////////////////////");
	int mm = 0;
	for (ADS_VECT::Iterator itr = (ads_vect.begin() + 1); itr != ads_vect.end(); itr++)
	{
		++mm;
		//ErrorLog::Instance().writeln(QString("/////////////ads_frame%1//////////////").arg(mm));
		tmp_out_stream << QString("/////////////ads_frame %1//////////////\n").arg(mm);
		for (int i = 0; i<word_count; i++)
		{
			//ErrorLog::Instance().writeln(QString::number((*itr)[i]));
			tmp_out_stream << QString::number((*itr)[i]);
			tmp_out_stream << "\t";
			for (int j = 0; j<8; j++)//размер DWORD / 2
			{
				PyroChannel& tmp_channel = pyro_channels[i * 8 + j];

				int tmp_data;
				if (!equal((*itr)[i], j))
					tmp_data = BETWEEN;
				else
					tmp_data = ((*itr)[i] & (3 << (2 * j))) >> (2 * j);

				if (tmp_channel.cur_state == STUB)
				{
					tmp_channel.cur_state = MEAS_TYPE(tmp_data);
					tmp_channel.pyro_impulses[tmp_channel.cur_state] << Meas(mm, -1);
				}
				else
				{
					if (tmp_channel.cur_state != tmp_data)
					{
						tmp_channel.pyro_impulses[tmp_channel.cur_state].last().end_ind = mm;
						tmp_channel.cur_state = MEAS_TYPE(tmp_data);
						tmp_channel.pyro_impulses[tmp_channel.cur_state] << Meas(mm, -1);
					}
				}
			}
		}
		tmp_out_stream << "\n";
	}
	//ErrorLog::Instance().writeln("////////////////////////////////////");
	tmp_out_file.close();
}


ADSModuleDevice::ADSModuleDevice(ViRsrc _addr) : HWDevice(_addr), ads_reader(NULL), NPKflag(false)
{
	init();
	connect(&timeout_timer, SIGNAL(timeout()), this, SLOT(timer_timeout()));
}

void ADSModuleDevice::timer_timeout()
{
	time_ended = true;
	stop_measuring();
}


void ADSModuleDevice::stop_measuring()
{
	timeout_timer.stop();
	ads_reader->stop();
}

bool ADSModuleDevice::selfTest(QString& err_msg)
{
	char tmp_str[max_buf_size];

	ViInt16 test_res;

	if(unads128_self_test(handler, &test_res, tmp_str))
	{

		QTextCodec* codec = QTextCodec::codecForName("CP1251");
		err_msg += codec->toUnicode(tmp_str);
		return false;
	}

	err_msg += "протестирован успешно";
	tested = true;
	return true;
}

void ADSModuleDevice::conf_analog(int group, double u_0, double u_1)
{
	stat = unads128_conf_analog(handler, group, u_0, u_1);
	if (stat)
		throw ADS_Err("АДС-128: ошибка при установке логических уровней", stat);
}

void ADSModuleDevice::conf_analog_mask(unsigned int mask, double u_0, double u_1)
{
	std::bitset<8> tmp_set ((int)mask);
	for (int i=0; i<8; i++)
		if (tmp_set.test(i))
			conf_analog(i+1, u_0, u_1);
}

void ADSReader::run()
{
	try
	{
		int err;
		ViReal64 u0[8];
		ViReal64 u1[8];
		
		for (int i =0; i<8;i++)
		{
			err = unads128_analog_q (handler, i+1, u0+i, u1+i);
			if(err)
			{
				char tmp[256];
				unads128_error_message (handler, err, tmp);
				throw ADS_Err((boost::format("модуль АДС-128: Ошибка чтения уровней (контроль АИ) 0x%X (%s)") % err % tmp).str().c_str(), err);
			}
		}
		err = unads128_reset(handler);
		if(err)
		{
			char tmp[256];
			unads128_error_message (handler, err, tmp);
			throw ADS_Err((boost::format("модуль АДС-128: Ошибка сброса (контроль АИ) 0x%X (%s)") % err % tmp).str().c_str(), err);
		}
		for (int i =0; i<8;i++)
		{
			if ( ( (u0[i] < (0 - 1e-9)) || (u0[i] > (0 + 1e-9)))&&( (u1[i] < (0 - 1e-9)) || (u1[i] > (0 + 1e-9))) )
			{
				err = unads128_conf_analog(handler, i+1, u0[i], u1[i]);
				if(err)
				{
					char tmp[256];
					unads128_error_message (handler, err, tmp);
					throw ADS_Err((boost::format("модуль АДС-128: Ошибка установки уровней (контроль АИ) 0x%X (%s)") % err % tmp).str().c_str(), err);
				}
			}
		}

		QFile tmp_out_file("d:/pyro/ads_reader_" + QDateTime::currentDateTime().toString("ddMMyy_hhmmsszzz") + ".log");
		tmp_out_file.open(QIODevice::WriteOnly);
		QTextStream tmp_out_stream(&tmp_out_file);

		double proctime;
		double inpttime;
		double pushtime;
		err = unads128_start(handler);
		if (err)
		{
			char tmp[256];
			unads128_error_message(handler, err, tmp);
			throw ADS_Err((boost::format("модуль АДС-128: Ошибка запуска измерений (контроль АИ) 0x%X (%s)") % err % tmp).str().c_str(), err);
		}
		while(1)
		{
			QTime time;
			time.start();
			
			QApplication::processEvents();
			
			proctime = time.elapsed(); //proc
			QThread::msleep(20);
			if(user_halted)
				break;
			ADS_FRAME tmp_data(new WORD[16]);
			err = unads128_read_data(handler, tmp_data.get(), 0);
			
			inpttime = time.elapsed() - proctime;// input
			if(err)
			{
				char tmp[256];
				unads128_error_message (handler, err, tmp);
				throw ADS_Err((boost::format("модуль АДС-128: Ошибка чтения зарегистрированных данных (контроль АИ) 0x%X (%s)") % err % tmp).str().c_str(), err);
			}
			ads_vect->push_back(tmp_data);
			pushtime = time.elapsed() - proctime - inpttime; //push
			tmp_out_stream << proctime << "\t" << inpttime << "\t" << pushtime << "\n";
		}
		err = unads128_stop(handler);
		if (err)
		{
			char tmp[256];
			unads128_error_message(handler, err, tmp);
			throw ADS_Err((boost::format("модуль АДС-128: Ошибка остановки измерений (контроль АИ) 0x%X (%s)") % err % tmp).str().c_str(), err);
		}
		tmp_out_file.close();
	}
	catch(std::exception& err)
	{
		error_flag = true;
		err_msg = err.what();
	}
}
void ADSReader::stop()
{
	user_halted = true;
}