#ifndef KPIKCONTROLLER_H
#define KPIKCONTROLLER_H

#include "shm.h"
#include <qvector.h>
#include <Windows.h>
#include <qthread.h>
#include <qobject.h>

class KPIKController : public QThread
{
	Q_OBJECT
public:
	KPIKController();
	~KPIKController();
	bool SetConnection();//Установить сетевое соединение
	bool SetMode(QString mode);//Установить режим приема кадра(mode: 1-ВТФ,2-ПИ15,3-ПИ8)
	bool CloseConnection();//Разорвать сетевое соединение
	bool Finish();//Завершить работу
	QString getLastError();
	void run();
private:
	void clearOldFrames();
	QString frames_path;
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
signals:
	void finishReceiveFrames(QStringList f_files, bool res);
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