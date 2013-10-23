#include "KPIKController.h"
#include <qcoreapplication.h>
#include <QTime>
#include <fstream>
#include <iterator>
#include <qdir.h>

KPIKController::KPIKController() 
	: frame_max_wait_time(4000), frames_path(QCoreApplication::applicationDirPath() + "/frames"), 
	frame_name("frame")
{

}

KPIKController::~KPIKController()
{
	Finish();
}

bool KPIKController::SetConnection()
{
	last_err.clear();
	new_frame_event = OpenEvent(EVENT_ALL_ACCESS, FALSE, L"new_kadr");
	new_str_event = OpenEvent(EVENT_ALL_ACCESS, FALSE, L"has_string");

	hEvents[0] = new_frame_event;
	hEvents[1] = new_str_event;

	QString test_shm = "test_shm";

	if(!shm_controller.SetConnection(test_shm))
	{
		last_err = shm_controller.getLastError();
		return false;
	}
	
	return true;
}

bool KPIKController::SetMode(QString mode)
{
	last_err.clear();
	if(!shm_controller.SetMode(mode))
	{
		last_err = shm_controller.getLastError();
		return false;
	}
	return true;
}

bool KPIKController::CloseConnection()
{
	working = false;
	if(!shm_controller.CloseConnection())
	{
		last_err = shm_controller.getLastError();
		return false;
	}
	return true;
}

bool KPIKController::Finish()
{
	last_err.clear();
	if(!shm_controller.Finish())
	{
		last_err = shm_controller.getLastError();
		return false;
	}
	return true;
}

void KPIKController::run()
{
	QStringList f_files;
	QFile file;
	try
	{
		clearOldFrames();//Чистим директорию со старыми кадрами

		QTime frame_counter, receive_counter;//таймер ожидания кадра, таймер ожидания строк
		
		working = true;
		last_err.clear();

		QString fname = QString("%1%2.frame").arg(frame_name).arg(shm_controller.getCurFrameNum());

		frame_counter.start();
		receive_counter.start();
		while(working)
		{
			DWORD res = MsgWaitForMultipleObjects(2, hEvents, FALSE, INFINITE, QS_ALLEVENTS);
			
			Sleep(1);
			QCoreApplication::processEvents();
			if(receive_counter.elapsed() >= max_receive_wait)
				std::exception("Превышен интервал ожидания");

			if(WAIT_OBJECT_0 + 1)//ожидание события готовности строк
			{
				std::vector<BYTE> receive_data;
				if(!shm_controller.readNextReadyStrs(&file))
					std::exception(shm_controller.getLastError().toLocal8Bit().data());
			}
			else if(res ==  WAIT_OBJECT_0 + 0)//ожидание события начала нового кадра
			{
				if(file.isOpen())//Сохраняем предыдущий кадр
					file.close();

				if(frame_counter.elapsed() >= frame_max_wait_time)
					std::exception("Превышен интервал ожидания кадра");

				if(shm_controller.getCurStrNum() != need_frame_rows)
					std::exception(QString("Принято неверное количество строк в кадре %1: текущее %2 ожидалось %3").arg(shm_controller.getCurFrameNum()).arg(need_frame_rows).arg(shm_controller.getCurStrNum()).toLocal8Bit().data());

				//имя файла для следующего кадра
				fname = QString("%1%2.frame").arg(frame_name).arg(shm_controller.getCurFrameNum());

				file.setFileName(fname);
				file.open(QIODevice::WriteOnly);
				f_files.push_back(fname);
				shm_controller.newFrame();

				frame_counter.restart();
			}
		}
		if(file.isOpen())//Сохраняем то что собрали для текущего кадра, если пришел сигнал завершения приема
			file.close();

		emit finishReceiveFrames(f_files, true);
		return;
	}
	catch(std::exception& e)
	{
		last_err = e.what();
	}
	catch (...)
	{
		last_err = "Неизвестная ошибка";
	}

	if(file.isOpen())//Сохраняем то что собрали для текущего, если пришел сигнал завершения приема
		file.close();

	emit finishReceiveFrames(f_files, false);
}

void KPIKController::clearOldFrames()
{
	QDir dir(frames_path);
	if(!dir.exists())
		dir.mkpath(frames_path);
	else
	{
		QFileInfoList list = dir.entryInfoList(QStringList() << "*.frame", QDir::NoDotAndDotDot | QDir::Files, QDir::DirsFirst);
		foreach(QFileInfo fi, list)
			dir.remove(fi.fileName());
	}
}