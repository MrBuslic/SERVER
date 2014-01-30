#ifndef KPIKCONTROLLER_H
#define KPIKCONTROLLER_H

#include <boost/asio.hpp>
#include <qvector.h>
#include <qthread.h>
#include <qobject.h>
#include "shm.h"

class FrameReceiver : public QThread
{
	Q_OBJECT
public:
	FrameReceiver();
	bool setMode();
	void startReceive();
	void stopReceive();
	void setInternalPath(QString internalPath);
private:
	int max_frames;
	QString in_path;
private:
	void clearOldFrames();
};

class KPIKController : public QThread
{
	Q_OBJECT
public:
	KPIKController();
	~KPIKController();
	bool SetConnection();//Установить сетевое соединение
	bool SetMode(QString mode);//Установить режим приема кадра(mode: 1-ВТФ,2-ПИ15,3-ПИ8)
	bool CloseConnection();//Разорвать сетевое соединение
	bool FinishWork();//Завершить работу
	QString getLastError();
	void run();
	void setInternalPath(QString internalPath);
	void setMaxReceiveFrames(int need_frames)
	{
		max_frames = need_frames;
		max_receive_wait = need_frames * 4000;
	}
private:
	int max_frames;
	void clearOldFrames();
	QString frame_name;
	bool working;
	QString last_err;
	HANDLE hEvents[2];
	bool receive;
	SHMController shm_controller;
	HANDLE new_frame_event;
	HANDLE new_str_event;
	const int frame_max_wait_time;
	int max_receive_wait;
	int need_frame_rows;
	QString net_path;
	QString curIP();
	QString in_path;
signals:
	void finishReceiveFrames(QStringList f_files);
	void error(QString err);
};

/*
class KPIKProcess
{
public:
	bool startProcess(QString* err_ms = 0);
	void setAppPath(QString path);
	void closeProcess();
	bool SetConnection();
	bool SetMode(QString mode);
	bool CloseConnection();
	bool Finish();
private:
	QProcess proc;
	QString app_full_path;
};*/



#endif