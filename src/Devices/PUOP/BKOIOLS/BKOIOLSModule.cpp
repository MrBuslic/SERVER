#pragma warning (push, 0)
#include "OLSModule.h"
#include "BKOIOLSModule.h"
#include <bitset>
#include <QCoreApplication>
#include <QTime>
#include <QFileInfo>
#include <QDir>
//#include "frameReceiver.h"
#pragma warning (pop)
QString BKOIOLSModule::frametmpl = "%1mbk.ik%2";

void BKOIOLSModule::set_dev_num_shpk(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map_shpk[i] = boost::dynamic_pointer_cast<OLSModuleDevice, HWDevice>(_dev);
	dev_map_shpk[i]->bkoi_init(SHPK_REZH);
}

void BKOIOLSModule::set_dev_num_upk(int i, boost::shared_ptr<HWDevice> _dev)
{
	dev_map_upk[i] = boost::dynamic_pointer_cast<OLSModuleDevice, HWDevice>(_dev);
	dev_map_upk[i]->bkoi_init(UPK_REZH);
}

bool BKOIOLSModule::load_frame_shpk(QString filename, bool _r)
{
	int ind = shpk_frames_count / FRAMES_BY_OLS;

	if (!dev_map_shpk.contains(ind))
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

bool BKOIOLSModule::load_frame_upk(QString filename, bool _r)
{
	int ind = upk_frames_count / FRAMES_BY_OLS;

	if (!dev_map_upk.contains(ind))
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
	return true;
}

void BKOIOLSLoadThread::run()
{
	for (QStringList::iterator itr = filelist.begin(); itr != filelist.end(); itr++)
		load_dev->load_frame(*itr, false);
}

void BKOIOLSModule::load_frames_shpk(QStringList filelist)
{
	shpk_thread.reset();
	shpk_thread = boost::shared_ptr<BKOIOLSLoadThread>(new BKOIOLSLoadThread(filelist, dev_map_shpk[0]));
	shpk_thread->start();
}

void BKOIOLSModule::load_frames_upk(QStringList filelist)
{
	upk_thread.reset();
	upk_thread = boost::shared_ptr<BKOIOLSLoadThread>(new BKOIOLSLoadThread(filelist, dev_map_upk[0]));
	upk_thread->start();
}

void BKOIOLSModule::set_upk_mode(int _rezh)
{
	for (DEV_MAP::iterator itr = dev_map_upk.begin(); itr != dev_map_upk.end(); ++itr)
	{
		(*itr)->reset_ols();
		(*itr)->bkoi_init(_rezh);
	}
}

void BKOIOLSModule::wait_threads()
{
	shpk_thread->wait();
	upk_thread->wait();
}

void BKOIOLSModule::set_cycle(bool _cycle)
{
	cycle = _cycle;
}

void BKOIOLSModule::start_imit()
{
	if ((shpk_frames_count == 0) && (upk_frames_count == 0))
		throw std::exception("Кадры имитации не загружены");
	if ((shpk_frames_count>0) && (upk_frames_count>0) && (shpk_frames_count != upk_frames_count))
		throw std::exception("Число кадров в режимах ШПК и УПК не совпадает");
	if ((((shpk_frames_count<FRAMES_BY_OLS) && (shpk_frames_count != 0)) || ((upk_frames_count<FRAMES_BY_OLS) && (upk_frames_count != 0))) && (cycle))
		throw std::exception("Выбран циклический режим при только одном загруженном ОЛС. Загрузите больше кадров для циклического режима.");
	bkoi_thr->dev_map_shpk = dev_map_shpk;
	bkoi_thr->dev_map_upk = dev_map_upk;
	bkoi_thr->shpk_frames_count = shpk_frames_count;
	bkoi_thr->upk_frames_count = upk_frames_count;
	bkoi_thr->cycle = cycle;
	bkoi_thr->start();
}

void BKOIOLSModule::stop_imit()
{
	if (bkoi_thr != boost::shared_ptr<BKOI_Frame_Thread>())
	{
		bkoi_thr->work = false;
	}
	for (DEV_MAP::iterator itr = dev_map_shpk.begin(); itr != dev_map_shpk.end(); ++itr)
	{
		(*itr)->stop_frames();
	}
	for (DEV_MAP::iterator itr = dev_map_upk.begin(); itr != dev_map_upk.end(); ++itr)
	{
		(*itr)->stop_frames();
	}

}

void BKOIOLSModule::reset_imitator(bool shpk)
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
bool BKOIOLSModule::set_frames_count(int _count, bool shpk)
{
	int full_ols_count = _count / FRAMES_BY_OLS;
	int last_ols_count = _count % FRAMES_BY_OLS;
	for (int i = 0; i < full_ols_count; i++)
	{
		if (shpk ? !dev_map_shpk.contains(i) : !dev_map_upk.contains(i))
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

	if (last_ols_count > 0)// проверка на остаток кадров
	{
		if (shpk)
			dev_map_shpk[full_ols_count]->set_frames_count(last_ols_count);
		else
			dev_map_upk[full_ols_count]->set_frames_count(last_ols_count);
	}
	return true;
}

void BKOIOLSModule::BKOI_Frame_Thread::run()
{
	try
	{
		int all_frames;
		all_frames = (shpk_frames_count == 0) ? upk_frames_count : shpk_frames_count;
		int ols_to_write = all_frames / FRAMES_BY_OLS + (((all_frames%FRAMES_BY_OLS) == 0) ? 0 : 1);
		work = true;
		while (work)
		{
			SSignalClass::Instance().toProtocol("Начало цикла выдачи");
			for (int i = 0; i < ols_to_write; i++)
			{
				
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
					if (OLSModuleDevice::m_sent)
					{
						Sleep(3000);
						break;
					}
					if (work == false)
						break;
				}
				if (j >= (current_frames * 4 * 11))
				{
					SSignalClass::Instance().toProtocol("Время ожидания события выдачи кадров имитации БКОИ превышено. Прерывание выдачи.");
					if (shpk_frames_count)
						dev_map_shpk[i]->stop_frames();
					if (upk_frames_count)
						dev_map_upk[i]->stop_frames();
					return;
				}
				if (!work)
					break;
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

void BKOIOLSModule::setUout(double Uout, QString _rezh)
{
	if (_rezh == "ШПК")
		for (DEV_MAP::iterator itr = dev_map_shpk.begin(); itr != dev_map_shpk.end(); ++itr)
			(*itr)->set_ols_Uout(Uout);

	if (_rezh == "УПК")
		for (DEV_MAP::iterator itr = dev_map_upk.begin(); itr != dev_map_upk.end(); ++itr)
			(*itr)->set_ols_Uout(Uout);
}

int BKOIOLSModule::opr_sost()
{

	if ((bkoi_thr != boost::shared_ptr<BKOI_Frame_Thread>()) && bkoi_thr->isRunning())
		return 2;
	else
	{
		if ((shpk_frames_count == 0) && (upk_frames_count == 0))
			return 0;
		else
			return 1;
	}
}

void BKOIOLSModule::set_read_params(int _count, bool pi15)
{
	read_dev->config_ols_recieve(pi15 ? 1 : 0, _count);
}

void BKOIOLSModule::wait_frames_read()
{
	while (!OLSModuleDevice::m_read)
	{
		Sleep(100);
		QCoreApplication::processEvents();
	}
}

void BKOIOLSModule::set_read_dev(boost::shared_ptr<HWDevice> _dev)
{
	read_dev = boost::dynamic_pointer_cast<OLSModuleDevice, HWDevice>(_dev);
	read_dev->bkoi_init_read();

}

void BKOIOLSModule::save_bkoi_from_ols(QString pathname)
{

	read_dev->save_from_ols(pathname);

}


int BKOIOLSModule::getFrame()
{
	return read_dev->getFrameInfo();

}
//ProcessFrameInf& BKOIOLSModule::getCBKInfDescriptor()
//{
//	return reciev.getCBKInfDescriptor();
//}
