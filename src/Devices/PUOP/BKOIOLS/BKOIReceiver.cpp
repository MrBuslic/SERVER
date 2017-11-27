#pragma warning (push, 0)
#include "BKOIReceiver.h"
#include <QCoreApplication>
#include <QDir>
#pragma warning (pop)

BKOIReceiver::BKOIReceiver(QObject* parent)
	: QThread(parent), frame_num(0), frame_name_templ("frame%1.bin"),
	default_frames_path(QCoreApplication::applicationDirPath() + "/Frames"), 
	need_read_frames(0)
{
	frames_path = default_frames_path;
	QDir dir(frames_path);
	if (!dir.exists())
		dir.mkdir(frames_path);
	else
	{
		foreach(QString dirFile, dir.entryList(QDir::NoDotAndDotDot | QDir::Files))
			dir.remove(dirFile);
	}

	fpm = FrameParams().getParams();
}

QString BKOIReceiver::getMode() const
{
	return cur_mode;
}

bool BKOIReceiver::setMode(const QString& mode)
{
	cur_mode = mode;

	QString err_str = pfi.setModeParams(mode, fpm.value(mode, QList<int>()));
	if (!err_str.isEmpty())
	{
		toProtocol(err_str);
		return false;
	}
	return true;
}

bool BKOIReceiver::checkPath(QString path)
{
	QDir dir(path);
	if (!dir.exists())
		return dir.mkpath(path);

	return true;
}


void BKOIReceiver::startReadFrames(int count)
{
	if (isRunning())
		stopReadFrames();

	QMutexLocker lock(&mtx);
	need_read_frames = count;
	working = true;
	start();
}

void BKOIReceiver::stopReadFrames()
{
	working = false;
	if (!wait(10000))
		terminate();
}

void BKOIReceiver::run()
{
	mtx.lock();
	int cur_frame = 1, max_frames = need_read_frames;
	mtx.unlock();
	while (working && (cur_frame <= max_frames))
	{
		if (cur_frame == SBKOIOLSModule::Instance().getFrame())
		{
			processFrame(BKOIOLSModule::frametmpl.arg(cur_frame)
								.arg(cur_mode == "ПИ15" ? 15 : 8));
			++cur_frame;
		}
		msleep(250);
	}
	toFramesLog("Обработка кадров закончена");
}

void BKOIReceiver::processFrame(QString frame_name)
{
	QFile file(frame_name);
	if (!file.open(QIODevice::WriteOnly))
	{
		toProtocol(QString("Ошибка: невозможно открыть файл записанный ОЛС %1").arg(frame_name));
		return;
	}
	QByteArray receive_inf = file.readAll();
	file.close();

	//РЕШИТЬ КАКОЙ СОХРАНЯТЬ НА ДИСК, КОГДА СТАНЕТ ПОНЯТ КАКОЙ ИДЁТ С ОЛС

	//Тут выдать из БКОИ массива байт кадра
	QString with_psp_file_name = "";
	QFile frame_file_with_psp(with_psp_file_name);
	if (!frame_file_with_psp.open(QIODevice::WriteOnly))
		toProtocol(QString("Ошибка: невозможно создать файл %1").arg(with_psp_file_name));
	else
	{
		frame_file_with_psp.write(receive_inf, receive_inf.count());
		frame_file_with_psp.close();
	}
	QList<int> par_rez = fpm[cur_mode];
	//Удаляем ПСП
	const int spec_inf = 8;
	int cur_err_count = 0;
	int psp_size = par_rez[26];
	int bytes_in_str = par_rez[1];
	
	for (int cur_ind = 0, str_num = 0, count = receive_inf.count(); cur_ind < count; cur_ind += bytes_in_str, ++str_num)
	{
		receive_inf.remove(cur_ind, psp_size);
		int end = cur_ind + bytes_in_str;
		if ((cur_ind + bytes_in_str) >= count)
			end = count;
	}


	
	toFramesLog(pfi.fetchInf(receive_inf, false, false, with_psp_file_name));

	QString with_psp_f_name = "";
	QFile frame_file(with_psp_f_name);
	if (!frame_file.open(QIODevice::WriteOnly))
		toProtocol(QString("Ошибка: невозможно создать файл %1").arg(with_psp_f_name));
	else
	{
		frame_file.write(receive_inf, receive_inf.count());
		frame_file.close();
	}
}



