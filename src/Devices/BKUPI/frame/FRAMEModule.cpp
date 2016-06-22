#pragma warning (push, 0)
#include "FRAMEModule.h"
#include "frameSettings.hpp"
#include "OLSModule.h"
#include <bitset>
#include <QCoreApplication>
#include <QTime>
#include <QFileInfo>
#include <QDir>
#pragma warning (pop)

FRAMEModule::FRAMEModule() : data_includer(), running(false), add_psp_flag(true)
{
	AddDevice<FRAMEModuleDevice>("кадр", "0");
	frame_thread = boost::shared_ptr<FrameThread>(new FrameThread);
	setMode("ПИ8");
	setModeParams(FrameParams().getParams().value("ПИ8") );
}

bool FRAMEModule::selfTest(const QString& device)
{
	return true;
}

HWModule& FRAMEModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	(**this)->init();
	return *this;
}

void FRAMEModule::set_dev_num(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map[i] = boost::shared_dynamic_cast<OLSModuleDevice, HWDevice>(_dev);
	dev_map[i]->frame_init();
}

FRAMEModuleDevice::FRAMEModuleDevice(ViRsrc _addr): HWDevice()
{
	//inf 35 36 | 1 2   ti  37 38 | 3 4
	int err = 0;
	if(err)
		throw FRAME_Err("модуль имитации кадра: Ошибка инициализации", err);
}

void FRAMEModuleDevice::init()
{
	ols()->frame_init();
}

void FRAMEModuleDevice::deinit()
{

}

void FRAMEModule::set_schbk(int SCHBK)
{
	SSignalClass::Instance().toLog(QString("СЧБК %1").arg(SCHBK), ClientMessage::msgDebugLogging);
	std::bitset<32> schbk_set(SCHBK);
	BYTE_ARRAY schbk_arr = BYTE_ARRAY(new BYTE[32]);
	for (int i = 0; i < 32; i++)
	{
		int tmp_i = 31-i;
		if ((tmp_i % 2) == 0)
			tmp_i++;
		else
			tmp_i--;
		if (schbk_set.test(tmp_i))
			schbk_arr[i] = 0xF0;
		else
			schbk_arr[i] = 0x0F;
	}
	frame_thread->frame_mutex.lock();
	data_includer.includeSCHBK(frame.get(), schbk_arr.get(), 32);
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::clear_schbk()
{
	frame_thread->frame_mutex.lock();
	data_includer.clearSCHBK(frame.get());
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::set_schbi(QVariantList SCHBI)
{
	BYTE_ARRAY schbi_arr = BYTE_ARRAY(new BYTE[128]);
	for (int ii = 0; ii< 8; ii++)
	{
		std::bitset<16> schbi_set(SCHBI[ii].toInt());
		for (int i = 0; i < 16; i++)
			if (schbi_set.test(15-i))
				schbi_arr[ii*16+i] = 0xF0;
			else
				schbi_arr[ii*16+i] = 0x0F;
	}
	frame_thread->frame_mutex.lock();
	data_includer.includeSCHBI(frame.get(), schbi_arr.get(), 128);
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::set_kvit(int _kvit, int line_num)
{
	frame_thread->frame_mutex.lock();
	data_includer.includeKVIT(frame.get(), _kvit, line_num);
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::clear_kvit(int line_num)
{
	frame_thread->frame_mutex.lock();
	data_includer.clearKVIT(frame.get(), line_num);
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::set_inf(BYTE_ARRAY inf_cbk, int _len)
{
	frame_thread->frame_mutex.lock();
	data_includer.includeCBK(frame.get(), inf_cbk.get(), _len);
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::set_sp(BYTE_ARRAY sp, int _len)
{
	frame_thread->frame_mutex.lock();
	data_includer.includeSP(frame.get(), sp.get(), _len);
	add_psp();
	frame_thread->modify_frame(out_frame);
	frame_thread->frame_mutex.unlock();
}

void FRAMEModule::init_frame(BYTE_ARRAY _frame)
{
	frame = _frame;
	add_psp();
	if (is_running())
		frame_thread->modify_frame(out_frame);
}

void FRAMEModule::set_psp(BYTE_ARRAY _psp)
{
	psp = _psp;
}

void FRAMEModule::add_psp()
{
	//QFile frame_file(QString("%1/imit_frames/frame_%2.csv").arg(QCoreApplication::applicationDirPath()).arg(QTime::currentTime().toString("hh_mm_ss")));
	//frame_file.open(QIODevice::WriteOnly | QIODevice::Text);
	//QTextStream frame_stream(&frame_file);

	if (!add_psp_flag)
		return;

	int string_size = params[1]+params[26];
	for (int i = 0; i < params[0]; i++)
	{
		for (int j = 0; j < string_size; j++)
		{
			out_frame[i*string_size+j] = (frame[i*string_size+j] ^ psp[j]);
			//out_frame[i*FRAMEModuleDevice::STRING_SIZE+j] = frame[i*FRAMEModuleDevice::STRING_SIZE+j];
			//frame_stream << out_frame[i*FRAMEModuleDevice::STRING_SIZE+j] << ";";
		}
		//frame_stream << "\n";
	}
	//frame_file.close();
}

void FRAMEModule::setMode(QString _mode)
{
	rezh = _mode;
	data_includer.setMode(_mode);
	frame_thread->setMode(_mode);
}

void FRAMEModule::setModeParams(QList<int> _params)
{
	params = _params;
	data_includer.setModeParams(_params);
	frame_thread->setModeParams(_params);
	out_frame = BYTE_ARRAY(new BYTE[(params[1]+params[26])*params[0]]);
}

void FRAMEModule::start_imit()
{
	DEV_MAP::iterator itr0 = dev_map.find(0);
	DEV_MAP::iterator itr1 = dev_map.find(1);
	if ((itr0 == dev_map.end()) || (itr1 == dev_map.end()))
		throw std::exception("ОЛСы для имитации кадра не указаны");

	frame_thread->set_ols(0, dev_map[0]);
	frame_thread->set_ols(1, dev_map[1]);
	frame_thread->modify_frame(out_frame);
	OLSModuleDevice::string_end = false;
	frame_thread->start();
	frame_thread->turn_on();
	running = true;
}
void FRAMEModule::stop_imit()
{
  frame_thread->turn_off();
  frame_thread->wait();
 	running = false;
	//dev_map[0]->stop_ols(GENERATOR);
	//dev_map[1]->stop_ols(GENERATOR);
}

bool FRAMEModule::is_running()
{
	return running;
}


//pi15_str_indent - для режима ПИ15 количество строк до начала информации. По умолчанию 1;
//В ПИ15 информация СЧБК лежит столбцом из 32 байт окруженных нулями
void FrameDataIncluder::includeSCHBK(BYTE* frame_data, BYTE* SCHBK, int len, int pi15_str_indent) const 
{
	int bytes_in_str = params[1] + params[26];
	
	if(mode == "ПИ15")
	{
		int j = 0;

		for(int i = params[20] - 1, end = params[21]; i < end; ++i)//заполняем нулями всю полочу СЧБК
			frame_data[i * bytes_in_str + params[22] - 1] = 0;
			
		int start_str = params[20] - 1 + pi15_str_indent; //делаем отступ нулевой информацией
		int stop_str = ((start_str + len) > params[21]) ? params[21] : start_str + len;
		int ind_in_str = params[22] - 1;
		for(int i = start_str; i < stop_str; ++i)
		{
			if(len <= j)
				j = 0;

			frame_data[i * bytes_in_str + ind_in_str] = SCHBK[j++];
		}
	}
	else
	{
		int j = 0;
		int cur_ind = (params[20] - 1) * bytes_in_str + (params[22]+params[26]) - 1;
		for(int i = 0; i < params[23]; ++i)
		{
			if(len <= j)
				j = 0;

			frame_data[cur_ind++] = SCHBK[j++];
		}
	}
}

void FrameDataIncluder::clearSCHBK(BYTE* frame_data, int pi15_str_indent) const 
{
	int bytes_in_str = params[1] + params[26];

	if(mode == "ПИ15")
	{
		int j = 0;

		for(int i = params[20] - 1, end = params[21]; i < end; ++i)//заполняем нулями всю полочу СЧБК
			frame_data[i * bytes_in_str + params[22] - 1] = 0;

	}
	else
	{
		int j = 0;
		int cur_ind = (params[20] - 1) * bytes_in_str + (params[22]+params[26]) - 1;
		for(int i = 0; i < params[23]; ++i)
		{
			frame_data[cur_ind++] = 0;
		}
	}
}

void FrameDataIncluder::includeSCHBI(BYTE* frame_data, BYTE* SCHBI, int len) const
{
	int bytes_in_str = params[1] + params[26], j = 0;
	int cur_ind = (params[17] - 1) * bytes_in_str + (params[18]+params[26]) - 1; 
	for(int i = 0; i < params[19]; ++i)
	{
		if(len <= j)
			j = 0;

		frame_data[cur_ind++] = SCHBI[j++];
	}
}

void FrameDataIncluder::includeKVIT(BYTE* frame_data, int kvit_num, int line_num) const
{

	int bytes_in_str = params[1] + params[26];
	int par_num = ((kvit_num == DA_KPI) || (kvit_num == NET_KPI)) ? 13 : 12;
	BYTE kvit = ((kvit_num == NET_SCHZK) || (kvit_num == NET_KPI)) ? 0x0f : 0xf0;
		
	frame_data[(line_num - 1)* bytes_in_str + (params[par_num]-1+params[26])] = kvit;
}

void FrameDataIncluder::clearKVIT(BYTE* frame_data, int line_num) const
{

	int bytes_in_str = params[1] + params[26];
	frame_data[(line_num - 1)* bytes_in_str + (params[12]-1+params[26])] = 0;
	frame_data[(line_num - 1)* bytes_in_str + (params[13]-1+params[26])] = 0;
}

void FrameDataIncluder::includeCBK(BYTE* frame_data, BYTE* CBK, int cbk_count)
{
	int bytes_in_str = params[1] + params[26];
	int i = 0;
	if((mode == "ПИ8") || (mode == "ПИ8_БРТК"))
	{
		unsigned int CHBNT = 0, cbk_msg_count = 0, cur_buf_mbk04 = 0, mbk04_msg_count = 0;
		bool stop_cycles = false, is_null = false;
				
		for(int j = params[6] - 1, end_j = params[6] + params[7] - 1; (j < end_j); ++j)
		{
			int start = params[8] - 1 + params[26];
			int ind = (j * (bytes_in_str)) + start;

			for(int k = ind, end_k = ind + 64; k < end_k; ++k)
			{
				frame_data[k] = CBK[i];
				if(++i >= cbk_count)
					i = 0;
			}
		}
	}
}
void FrameDataIncluder::includeSP(BYTE* frame_data, BYTE* SP, int len) const
{
	int bytes_in_str = params[1] + params[26] , k = 0;
	int must_miss = (mode == "ПИ15") ? 800 : 1;//для ПИ15 минус 800 строк
	for(int i = params[2] - 1; i < params[2] + params[3] - must_miss; ++i)
		for(int j = (params[4]+params[26]) - 1; j < (params[4]+params[26]) + params[5] - 1; ++j)
		{
			if(len <= k)
				k = 0;
		
			frame_data[i * bytes_in_str + j] = SP[k++];
		}
}



FrameThread::FrameThread() : QThread(), new_frame(false), on(true), mode("ПИ8"),
			trig_group		 (FRAME_TRIG_1,	    FRAME_D_4,		3,											true)
{

}

FrameThread::~FrameThread()
{
	SSignalClass::Instance().toLog("thread destructor");
}

void FrameThread::run()
{
	try
	{
		int j = -1;
		int string_count;
		while(on)
		{
			frame_mutex.lock();
			if (!loop_frames.isEmpty())
			{
				j++;
				j = j%loop_frames.count();
				frame = loop_frames.at(j);
			}
			else
				j = -1;

			string_count = params[0];
			frame_mutex.unlock();

			for (int i = 0; i < string_count; i++)
			{
				while (1)
				{
					SErrorLog::Instance().writeln("waiting for string end");
					// TODO: QMutexLocker
					OLSModuleDevice::string_end_mutex.lock();
					SErrorLog::Instance().writeln("string end mutex locked from thr");
					bool tmp_bool = OLSModuleDevice::string_end;
					SErrorLog::Instance().writeln("string end mutex copyed from thr");
					OLSModuleDevice::string_end_mutex.unlock();
					SErrorLog::Instance().writeln("string end mutex unlocked from thr");
					if (!on)
					{
						SErrorLog::Instance().writeln("thread ended");
						return;
					}
					if (tmp_bool)
					{
						SErrorLog::Instance().writeln("string end found");
						break;
					}

					Sleep(10);
				}
				if ( (i%2) == 0)
				{
					SErrorLog::Instance().writeln("working group 0");
					modify_string(i, *frame_group0);
					set_channels(0, *frame_group0); 
				}
				else
				{
					SErrorLog::Instance().writeln("working group 1");
					modify_string(i, *frame_group1);
					set_channels(1, *frame_group1); 
				}
				// TODO: QMutexLocker
				SErrorLog::Instance().writeln("before string end cancel");
				OLSModuleDevice::string_end_mutex.lock();
				OLSModuleDevice::string_end = false;
				OLSModuleDevice::string_end_mutex.unlock();
				SErrorLog::Instance().writeln("after string end cancel");
			}
		}
	}
	catch (std::exception &err)
	{
		SErrorLog::Instance().writeln(QString("ошибка в имитаторе кадра %1").arg(err.what()));
	}
	catch (...)
	{
		SErrorLog::Instance().writeln("неизвестная ошибка в имитаторе кадра");
	}
	// TODO: QMutexLocker
	OLSModuleDevice::string_end_mutex.lock();
	OLSModuleDevice::string_end = false;
	OLSModuleDevice::string_end_mutex.unlock();
}

void FrameThread::first_trig()
{
	trig_group.clear_channels();
	trig_group.set_channels(CHAN_LIST() << FRAME_TRIG_1 << FRAME_TRIG_2, 1);
	ols_map[1]->set_channels(trig_group, false);
}

void FrameThread::turn_on()
{
	ols_map[0]->set_mask(frame_group0->get_mask()[0]);
	ols_map[1]->set_mask(frame_group1->get_mask()[0]);
	on = true;
	OLSModuleDevice::string_end = true;
	// TODO: использовать QWaitCondition 
	while (OLSModuleDevice::string_end)
		Sleep(10);
	Sleep(100);
	first_trig();
}

void FrameThread::turn_off()
{
  on = false;
}

void FrameThread::set_channels(int i, const Chan_group& chan_group)
{
	SErrorLog::Instance().writeln("set_channels begin");
	ols_map[i]->set_channels(chan_group, false, -1, true);
	SErrorLog::Instance().writeln("set_channels end");
}

void FrameThread::modify_frame(BYTE_ARRAY _frame)
{
	// TODO: QMutexLocker
	//frame_mutex.lock();
	// TODO: frame.swap() ?
	frame = _frame;
	loop_frames.clear();
	//frame_mutex.unlock();
}

void FrameThread::modify_string(int str_num, Chan_group& chan_group)
{
	// TODO: QMutexLocker
	try
	{
		SErrorLog::Instance().writeln("modify_string begin");
		frame_mutex.lock();
		chan_group.clear_channels();
		int bytes_in_str = params[1] + params[26];
		for (int i = (str_num*bytes_in_str); i < ((str_num+params[27])*bytes_in_str); i++)
		{
			for (int j = 0; j < 8; j++)
			{
				if (frame[i] & (1 << j))
					chan_group.set_channels(CHAN_LIST() << FRAME_D_1 << FRAME_D_2 << FRAME_D_3 << FRAME_D_4, (i*8 - (str_num*bytes_in_str)*8 + j));
			}
		}
		SErrorLog::Instance().writeln("modify_string before add_channels");
		chan_group.add_channels(CHAN_LIST() << FRAME_TRIG_1 << FRAME_TRIG_2, bytes_in_str*8-2);
		frame_mutex.unlock();
		SErrorLog::Instance().writeln("modify_string end");
	}
	catch (std::exception &err)
	{
		SErrorLog::Instance().writeln(QString("ошибка в modify_string %1").arg(err.what()));
		frame_mutex.unlock();
		throw err;
	}
	catch (...)
	{
		SErrorLog::Instance().writeln("неизвестная ошибка в modify_string");
		frame_mutex.unlock();
		throw;
	}
	
}

BYTE_ARRAY FRAMEModule::read_frame(QString filename)
{
	QFile frame_file(filename);
	if (!frame_file.open(QIODevice::ReadOnly))
		throw std::exception("Ошибка открытия файла");
	int tmp_size = frame_file.size();
	bool with_psp = false;
	int tmp_string_size = params[1] + params[26];
	if ( tmp_size == (tmp_string_size*params[0]))
		with_psp = true;
	else
		if (tmp_size == (params[1]*params[0]))
			tmp_string_size = params[1];
		else
			throw std::exception("Размер файла не соответствует выбранному режиму");
	QByteArray psp_arr;
	psp_arr.fill(0, params[26]);
	QByteArray tmp_frame;
	for (int i = 0; i< params[0]; i++)
	{
		if (!with_psp)
			tmp_frame.append(psp_arr);
		tmp_frame.append(frame_file.read(tmp_string_size));
	}
	frame_file.close();
	frame = BYTE_ARRAY(reinterpret_cast<BYTE*>(tmp_frame.data()));
	add_psp();
	return out_frame;
}

void FRAMEModule::set_frame(QString filename)
{
	QFileInfo f_info(filename);
	if (f_info.isDir())
	{
		QList<BYTE_ARRAY> tmp_frame_list;
		QFileInfoList tmp_file_list = f_info.dir().entryInfoList(QStringList() << "*.bin", QDir::NoDotAndDotDot|QDir::Files);
		for (QFileInfoList::iterator itr = tmp_file_list.begin(); itr != tmp_file_list.end(); ++itr)
			tmp_frame_list << read_frame(itr->absoluteFilePath());
		frame_thread->set_loop_frames(tmp_frame_list);
	}
	else
	{
		frame_thread->modify_frame(read_frame(filename));
	}
}

void BKOI_FrameModule::set_dev_num_shpk(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map_shpk[i] = boost::shared_dynamic_cast<OLSModuleDevice, HWDevice>(_dev);
	dev_map_shpk[i]->bkoi_init(SHPK_REZH);
}

void BKOI_FrameModule::set_dev_num_upk(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map_upk[i] = boost::shared_dynamic_cast<OLSModuleDevice, HWDevice>(_dev);
	dev_map_upk[i]->bkoi_init(UPK_REZH);
}

bool BKOI_FrameModule::load_frame_shpk(QString filename, bool _r)
{
	int ind = shpk_frames_count / FRAMES_BY_OLS;
	
	if(!dev_map_shpk.contains(ind))
	{
		SSignalClass::Instance().toProtocol(QString("Ошибка загрузки кадра %1. "\
					"Недостаточно памяти ОЛС.(макс. кол-во кадров для каждого ОЛС %2)"\
					"\nУстановите зависимости для большего количества ОЛС(ШПК1-...)")
					.arg(filename).arg(FRAMES_BY_OLS));
		return false;
	}
	dev_map_shpk[ind]->load_frame(filename, _r);
	shpk_frames_count++;
	SSignalClass::Instance().toProtocol(QString("Записан кадр %1 в ОЛС ШПК%2. Всего кадров записано %3").arg(filename).arg(ind + 1).arg(shpk_frames_count));
	return true;
}

bool BKOI_FrameModule::load_frame_upk(QString filename, bool _r)
{
	int ind = upk_frames_count / FRAMES_BY_OLS;

	if(!dev_map_upk.contains(ind))
	{
		SSignalClass::Instance().toProtocol(QString("Ошибка загрузки кадра %1. "\
					"Недостаточно памяти ОЛС.(макс. кол-во кадров для каждого ОЛС %2)"\
					"\nУстановите зависимости для большего количества ОЛС(УПК1-...)")
					.arg(filename).arg(FRAMES_BY_OLS));
		return false;
	}
	dev_map_upk[ind]->load_frame(filename, _r);
	upk_frames_count++;
	SSignalClass::Instance().toProtocol(QString("Записан кадр %1 в ОЛС УПК%2. Всего кадров записано %3").arg(filename).arg(ind + 1).arg(upk_frames_count));
}

void BKOI_FrameModule::set_cycle(bool _cycle)
{
	cycle = _cycle;
}

void BKOI_FrameModule::start_imit()
{
	if ((shpk_frames_count==0) && (upk_frames_count==0))
		throw std::exception("Кадры имитации не загружены");
	if ( (shpk_frames_count>0) && (upk_frames_count>0) && (shpk_frames_count!=upk_frames_count) )
		throw std::exception("Число кадров в режимах ШПК и УПК не совпадает");
	if (((shpk_frames_count<FRAMES_BY_OLS) && (shpk_frames_count != 0)) || ((upk_frames_count<FRAMES_BY_OLS) && (upk_frames_count != 0)) && (cycle))
		throw std::exception("Выбран циклический режим при только одном загруженном ОЛС. Загрузите больше кадров для циклического режима.");
	bkoi_thr->dev_map_shpk = dev_map_shpk;
	bkoi_thr->dev_map_upk = dev_map_upk;
	bkoi_thr->shpk_frames_count = shpk_frames_count;
	bkoi_thr->upk_frames_count = upk_frames_count;
	bkoi_thr->cycle = cycle;
	bkoi_thr->start();
}

void BKOI_FrameModule::stop_imit()
{
	if ((bkoi_thr != boost::shared_ptr<BKOI_Frame_Thread>()) && bkoi_thr->isRunning())
	{
		bkoi_thr->work = false;
		for (DEV_MAP::iterator itr = dev_map_shpk.begin(); itr != dev_map_shpk.end(); ++itr)
		{
			(*itr)->stop_frames();
		}
		for (DEV_MAP::iterator itr = dev_map_upk.begin(); itr != dev_map_upk.end(); ++itr)
		{
			(*itr)->stop_frames();
		}
	}
}

void BKOI_FrameModule::reset_imitator(bool shpk)
{
	bool thr_running = (bkoi_thr != boost::shared_ptr<BKOI_Frame_Thread>()) && bkoi_thr->isRunning();
	if (thr_running)
	{
		bkoi_thr->work = false;
	}
	if (shpk)
	{
		for (DEV_MAP::iterator itr = dev_map_shpk.begin(); itr != dev_map_shpk.end(); ++itr)
		{
			if (thr_running)
			{
				(*itr)->stop_frames();
			}
			(*itr)->reset_frames();
			(*itr)->set_frame_mode("ШПК");
		}
		shpk_frames_count = 0;
	}
	else
	{
		for (DEV_MAP::iterator itr = dev_map_upk.begin(); itr != dev_map_upk.end(); ++itr)
		{
			if ((bkoi_thr != boost::shared_ptr<BKOI_Frame_Thread>()) && bkoi_thr->isRunning())
			{
				(*itr)->stop_frames();
			}
			(*itr)->reset_frames();
			(*itr)->set_frame_mode("УПК");
		}
		upk_frames_count = 0;
	}
}
bool BKOI_FrameModule::set_frames_count(int _count, bool shpk)
{
	int full_ols_count = _count / FRAMES_BY_OLS;
	int last_ols_count = _count % FRAMES_BY_OLS;
	for (int i = 0; i < full_ols_count; i++)
	{
		if(shpk ? !dev_map_shpk.contains(i) : !dev_map_upk.contains(i))
		{
			SSignalClass::Instance().toProtocol(QString("Ошибка установки количества кадров ОЛС №%1. "\
							"Недостаточно памяти ОЛС.(макс. кол-во кадров для каждого ОЛС %2)"\
							"\nУстановите зависимости для большего количества ОЛС(%3-...)")
							.arg(i).arg(FRAMES_BY_OLS).arg(shpk ? "ШПК1" : "УПК1"));
			return false;
		}

		if (shpk)
			dev_map_shpk[i]->set_frames_count(FRAMES_BY_OLS);
		else
			dev_map_upk[i]->set_frames_count(FRAMES_BY_OLS);
	}

	if(last_ols_count > 0)// проверка на остаток кадров
	{
		if (shpk)
			dev_map_shpk[full_ols_count]->set_frames_count(last_ols_count);
		else
			dev_map_upk[full_ols_count]->set_frames_count(last_ols_count);
	}
	return true;
}

void BKOI_FrameModule::BKOI_Frame_Thread::run()
{
	try
	{
		int all_frames;
		all_frames = (shpk_frames_count==0)?upk_frames_count:shpk_frames_count;
		int ols_to_write = all_frames/FRAMES_BY_OLS+(((all_frames%FRAMES_BY_OLS)==0)?0:1);
		work = true;
		while (work)
		{
			SSignalClass::Instance().toProtocol("Начало цикла выдачи");
			for (int i = 0; i < ols_to_write; i++)
			{
				SSignalClass::Instance().toProtocol(QString("Запущен ОЛС %1").arg(i));
				int current_frames = (i == (ols_to_write - 1) ? (all_frames - i*FRAMES_BY_OLS) : FRAMES_BY_OLS);
				if (shpk_frames_count)
					dev_map_shpk[i]->start_frames(current_frames);
				if (upk_frames_count)
					dev_map_upk[i]->start_frames(current_frames);
				OLSModuleDevice::m_sent = false;
				int j = 0;
				for (; j <= (current_frames * 4 * 11); j++)
				{
					Sleep(100);
					QCoreApplication::processEvents();
					if (OLSModuleDevice::m_sent || (work != false))
						break;
				}
				if (j == (current_frames * 4 * 11))
				{
					SSignalClass::Instance().toProtocol("Время ожидания события выдачи кадров имитации БКОИ превышено. Прерывание выдачи.");
					if (shpk_frames_count)
						dev_map_shpk[i]->stop_frames();
					if (upk_frames_count)
						dev_map_upk[i]->stop_frames();
					return;
				}
			}
			if (!cycle)
				work = false;
		}
		SSignalClass::Instance().toProtocol("Все кадры выданы.");
	}
	catch (std::exception &err)
	{
		SSignalClass::Instance().toProtocol(QString("Ошибка в имитаторе кадров для БКОИ %1").arg(err.what()));
	}
}

void BKOI_FrameModule::setUout(double Uout)
{
	for (DEV_MAP::iterator itr = dev_map_shpk.begin(); itr != dev_map_shpk.end(); ++itr)
		(*itr)->set_ols_Uout(Uout);

	for (DEV_MAP::iterator itr = dev_map_upk.begin(); itr != dev_map_upk.end(); ++itr)
		(*itr)->set_ols_Uout(Uout);
}

int BKOI_FrameModule::opr_sost()
{

	if ((bkoi_thr != boost::shared_ptr<BKOI_Frame_Thread>()) && bkoi_thr->isRunning())
			return 2;
	else
	{
		if ((shpk_frames_count==0) && (upk_frames_count==0))
			return 0;
		else
			return 1;
	}
}