#include "KPIKController.h"
#include <qcoreapplication.h>
#include <QTime>
#include <fstream>
#include <iterator>
#include <qdir.h>

void FrameReceiver::clearOldFrames()
{
	QString tmp_str = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(in_path);
	QDir dir(tmp_str);
	if(!dir.exists())
		dir.mkpath(tmp_str);
	else
	{
		QFileInfoList list = dir.entryInfoList(QStringList() << "*.bin", QDir::NoDotAndDotDot | QDir::Files, QDir::DirsFirst);
		foreach(QFileInfo fi, list)
			dir.remove(fi.fileName());
	}
}

void FrameReceiver::setInternalPath(QString internalPath)
{
	in_path = QString("frames\\%1").arg(internalPath);
}

KPIKController::KPIKController() 
	: frame_max_wait_time(4000), frame_name("frame")
{
	net_path = curIP();
}

KPIKController::~KPIKController()
{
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

bool KPIKController::FinishWork()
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
	QFile* file = NULL;
	QTime receive_counter;//таймер ожидания
	int receive_frames = 0;
	try
	{
		clearOldFrames();//Чистим директорию со старыми кадрами

		QTime frame_counter;//, receive_counter;//таймер ожидания кадра, таймер ожидания строк
		
		working = true;
		last_err.clear();

		QString fname = "";

		frame_counter.start();
		receive_counter.start();
		while(working)
		{
			DWORD res = MsgWaitForMultipleObjects(2, hEvents, FALSE, INFINITE, QS_ALLEVENTS);
			
			QCoreApplication::processEvents();
			if(receive_counter.elapsed() >= max_receive_wait)
				throw std::exception("Превышен интервал ожидания");
			if(res == WAIT_OBJECT_0 + 1)//ожидание события готовности строк
			{
				ResetEvent(new_str_event);
				if(receive_frames)
				{
					QString msg = "";
					bool tmp_res = shm_controller.readNextReadyStrs(file, msg);
					if(!msg.isEmpty())
						emit error(msg);
					if(!tmp_res)
						throw std::exception(shm_controller.getLastError().toLocal8Bit().data());
				}
			}
			if(res ==  WAIT_OBJECT_0 + 0)//ожидание события начала нового кадра
			{
				ResetEvent(new_frame_event);
				frame_counter.restart();
				if(file && file->isOpen())//Сохраняем предыдущий кадр
				{
					file->close();
					delete file;
					file = NULL;
				}
				if(++receive_frames > max_frames)
					break;

				if(frame_counter.elapsed() >= frame_max_wait_time)
					throw std::exception("Превышен интервал ожидания кадра");

				/*if(shm_controller.getCurStrNum() != need_frame_rows)
					throw std::exception(QString("Принято неверное количество строк в кадре %1: текущее %2 ожидалось %3").arg(shm_controller.getCurFrameNum()).arg(need_frame_rows).arg(shm_controller.getCurStrNum()).toLocal8Bit().data());*/

				//имя файла для следующего кадра
				fname = QString("%1%2.bin").arg(frame_name).arg(shm_controller.getCurFrameNum());
				QString full_path = QString("%1/%2/%3").arg(QCoreApplication::applicationDirPath()).arg(in_path).arg(fname);
				file = new QFile(full_path);
				file->open(QIODevice::WriteOnly);
				f_files.push_back(QDir::toNativeSeparators(QString("\\\\%1\\%2\\%3").arg(net_path).arg(in_path).arg(fname)));
				shm_controller.newFrame();
				emit error(QString("Начало приема кадра №%1").arg(receive_frames));
			}
		}
		emit error(QString("НОРМА Принято %1 достоверных кадров").arg(receive_frames ?  receive_frames - 1 : 0));
		emit finishReceiveFrames(f_files);
		int real_receive_time = receive_counter.elapsed();
		CloseConnection();
		return;
	}
	catch(std::exception& e)
	{
		last_err = e.what();
		emit error(last_err);
	}
	catch (...)
	{
		last_err = "Неизвестная ошибка";
		emit error(last_err);
	}
	CloseConnection();
	if(file && file->isOpen())//Сохраняем то что собрали для текущего, если пришел сигнал завершения приема или прием прерван в следствии ошибки
	{
		file->close();
		delete file;
		file = NULL;
	}
	emit error(QString("НЕ НОРМА Принято %1 достоверных кадров").arg(receive_frames ?  receive_frames - 1 : 0));
}

void KPIKController::clearOldFrames()
{
	QString tmp_str = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg(in_path);
	QDir dir(tmp_str);
	if(!dir.exists())
		dir.mkpath(tmp_str);
	else
	{
		QFileInfoList list = dir.entryInfoList(QStringList() << "*.bin", QDir::NoDotAndDotDot | QDir::Files, QDir::DirsFirst);
		foreach(QFileInfo fi, list)
			dir.remove(fi.fileName());
	}
}

void KPIKController::setInternalPath(QString internalPath)
{
	in_path = QString("frames\\%1").arg(internalPath);
}

QString KPIKController::curIP()
{	
	boost::system::error_code ec;
	std::string name = boost::asio::ip::host_name(ec);
	if(ec)
		throw std::exception("ip:host_name завершилось с ошибкой");
	boost::asio::io_service io;
	boost::asio::ip::tcp::resolver r(io);
	boost::asio::ip::tcp::endpoint ep=*r.resolve(boost::asio::ip::tcp::resolver::query(boost::asio::ip::tcp::v4(),name, "http"), ec);
	if(ec)
		throw std::exception("resolve завершилось с ошибкой");

	return QString(ep.address().to_string().c_str());
}

QString KPIKController::getLastError()
{
	return last_err;
}

