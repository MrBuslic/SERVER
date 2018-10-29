#ifndef FRAME_READ_THREAD_H
#define FRAME_READ_THREAD_H

#include "cbk_inf_descriptor.h"
#include "FrameDBThread.h"

/**
*	\class поток чтения кадров
*
*/
class ReadFramesThread : public QThread
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	ReadFramesThread(QObject* parent = 0)
		: QThread(parent), wait_time(0), working(true), pfi(0)
	{
		frame_db_thread = new FrameDBThread();
		connect(this, &ReadFramesThread::frameToDb, frame_db_thread, &FrameDBThread::newFrameSignal);
		frame_db_thread->start();
	}
	/**
	*	\brief старт чтения
	*
	*/
	void startRead(QStringList files)
	{
		QMutexLocker lock(&mtx);
		working = true;
		this->files = files;
		start();
	}
	/**
	*	\brief установка ПФИ
	*
	*/
	void setPfi(ProcessFrameInf* pfi)
	{
		this->pfi = pfi;
	}
	/**
	*	\brief установка пути
	*
	*/
	void setDirPath(QString path)
	{
		QMutexLocker lock(&mtx);
		dir_path = path;
	}
	/**
	*	\brief установка времени ожидания
	*
	*/
	void setWaitTime(int time)
	{
		wait_time = time;
	}
	/**
	*	\brief установка режима
	*
	*/
	void setMode(QString mode)
	{
		QMutexLocker lock(&mtx);
		this->mode = mode;
		if (mode == "ВТФ")
			wait_time = 11000;
		else
			wait_time = 4000;
	}
	/**
	*	\brief остановка потока
	*
	*/
	void stopThread()
	{
		working = false;
		wait(30000);
	}
	/**
	*	\brief запуск
	*
	*/
	void run();
private:
	QString mode;
	QString dir_path;
	bool working;
	int wait_time;
	QMutex mtx;
	QStringList files;
	ProcessFrameInf* pfi;
	FrameDBThread* frame_db_thread;
signals:
	/**
	*	\brief занесение в протокол
	*
	*/
	void toProtocol(QString str);
	/**
	*	\brief сохранение в файл
	*
	*/
	void infToFile(QString str);
	void frameToDb(QVariant msg);
};

#endif