#pragma warning (push, 0)
#include "BKOIReceiver.h"
#include <QCoreApplication>
#include <QDir>
#pragma warning (pop)

QString BKOIReceiver::ols_frames_path = "OLS_FRAMES";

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

	QList<int> mode_params = fpm.value(mode, QList<int>());

	QString err_str = pfi.setModeParams(mode, fpm.value(mode, QList<int>()));
	if (!err_str.isEmpty())
	{
		toProtocol(err_str);
		return false;
	}
	bytes_in_str = mode_params[1];
	str_count = mode_params[0];
	psp_size = mode_params[26];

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
		if (cur_frame <= SBKOIOLSModule::Instance().getFrame())
		{
			processFrame(cur_frame);
			++cur_frame;
		}
		msleep(250);
	}
	toFramesLog("Обработка кадров закончена");
}

bool BKOIReceiver::setFramesPath(const QString& new_path)
{
	frames_path = new_path;

	frames_path = frames_path.trimmed();
	if (frames_path.isEmpty())
		frames_path = default_frames_path;
	else
	{
		if (!frames_path.contains(QRegExp("^\\w\\:.*")))
			frames_path = QCoreApplication::applicationDirPath() + ((frames_path.at(0) != '/') ? "/" : "") + frames_path;
	}
	if (!checkPath(getFramesPathWithPSP()) || !checkPath(QString("%1\\%2").arg(frames_path).arg(ols_frames_path)))
		return false;

	return true;
}

QString BKOIReceiver::getFramesPathWithPSP() const
{
	QString tmp_path = QString("%1/PSP").arg(frames_path);
	tmp_path = tmp_path.replace("//", "/");
	return tmp_path;
}

QString BKOIReceiver::pspFramesCommonName()
{
	return "with_psp_frame";
}

void BKOIReceiver::processFrame(int cur_frame)
{
	QString inf_str = QString("\nОбработка информации принятого кадра %3 №%1 %2")
		.arg(cur_frame)
		.arg(QDateTime::currentDateTime().toString("HH.mm.ss_dd.MM.yyyy"))
		.arg(cur_mode);
	emit toFramesLog(inf_str);
	QString ols_filename = QString("%1/%2/%3")
		.arg(frames_path)
		.arg(ols_frames_path)
		.arg(BKOIOLSModule::frametmpl.arg(cur_frame-1, 4, 10, QChar('0'))
		.arg(cur_mode == "ПИ15" ? 15 : 8));
	QFile ols_file(ols_filename);
	emit toFramesLog(QString("Файл из ОЛС: %1").arg(ols_filename));
	if (!ols_file.open(QIODevice::ReadOnly))
	{
		emit toFramesLog(QString("Ошибка: невозможно открыть файл записанный ОЛС %1").arg(ols_filename));
		return;
	}
	QByteArray receive_inf = ols_file.readAll();
	ols_file.close();

	QString with_psp_f_name = QString("%1/%2%3.bin").arg(getFramesPathWithPSP())
		.arg(pspFramesCommonName())
		.arg(cur_frame, 5, 10, QChar('0'));
	emit toFramesLog(QString("Файл с ПСП: %1").arg(with_psp_f_name));
	QFile frame_file3(with_psp_f_name);
	if (!frame_file3.open(QIODevice::WriteOnly))
	{
		emit toFramesLog(QString("Ошибка: невозможно создать файл %1").arg(with_psp_f_name));
		//return false;
	}
	else
	{
		frame_file3.write(receive_inf, receive_inf.count());
		frame_file3.close();
	}

	//Удаляем ПСП
	removePSP(receive_inf);

	QString f_name = QString("%1/%2").arg(frames_path)
		.arg(frame_name_templ.arg(cur_frame, 5, 10, QChar('0')));
	emit toFramesLog(QString("Файл без ПСП: %1").arg(f_name));
	if (receive_inf.count() != (bytes_in_str * str_count))
	{
		emit toFramesLog(QString("Размер кадра %1 %2 не соотвествует требуемому кадр %3")
			.arg(f_name)
			.arg(receive_inf.count())
			.arg(bytes_in_str * str_count));
		return;
	}

	QString fetch_inf_str = pfi.fetchInf(receive_inf, false, false, with_psp_f_name);
	
	emit toFramesLog(fetch_inf_str);


	QFile frame_file2(f_name);
	if (!frame_file2.open(QIODevice::WriteOnly))
	{
		emit toFramesLog(QString("Ошибка: невозможно создать файл %1").arg(f_name));
		return;
	}
	frame_file2.write(receive_inf, receive_inf.count());
	frame_file2.close();

	emit toFramesLog(QString("Обработан кадр %2 №%1").arg(frame_num).arg(cur_mode));
	
}


void BKOIReceiver::removePSP(QByteArray& frame_data)
{
	try
	{
		const int spec_inf = 8;
		int cur_err_count = 0;
		for (int cur_ind = 0, str_num = 0, count = frame_data.count(); cur_ind < count; cur_ind += bytes_in_str, ++str_num)
		{
			frame_data.remove(cur_ind, psp_size);
			int end = cur_ind + bytes_in_str;
			if ((cur_ind + bytes_in_str) >= count)
				end = count;
		}
	}
	catch (std::exception& e)
	{
		emit toProtocol("Отладочная информация: исключение в FrameTcpReceiver::removePSP " + QString(e.what()));
	}
	catch (...)
	{
		emit toProtocol("Отладочная информация: неизвестное исключение в FrameTcpReceiver::removePSP");
	}
}
