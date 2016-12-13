#pragma once
#include <QThread>
#include <QMutex>
#include <frameReceiver.h>
#include "BKOIOLSModule.h"
#include "frameSettings.hpp"
#include <QVector>
typedef QList<int> CHAN_LIST;



class BKOIReceiver : public QThread
{
	Q_OBJECT
public:
	BKOIReceiver(QObject* parent = 0);
	int receiveFramesCount()
	{
		int val = pfi.receiveFramesCount();
		return (val < MAX_FRAMES_IN_MEMORY) ? val : frame_num;
	}
	QString getMode() const;
	bool setMode(const QString& mode);
	void setMaxReceiveFrames(const int& N)
	{
		need_frames = (N == 0) ? INFINITE : N;
	}
	void kpiSend();
	void stopSendFrameInf();
	//void receiveFrame(QByteArray& ba);
	void stopReceiveFrames();
	bool setFramesPath(const QString& new_path);
	QString getFrameStrs(int frameNum, int startStrNum, int endStrNum,
		QList<QByteArray> & ret_list);
	ProcessFrameInf& getCBKInfDescriptor()
	{
		return pfi;
	}
	bool setDefaultPath(const QString& path)
	{
		if (!checkPath(path))
			return false;

		default_frames_path = path;
		return true;
	}
	void startReadFrames(int count);
	void stopReadFrames();
protected:
	void run();
private:
	QMutex mtx;
	FrameParams::frameParmsMap fpm;
	bool checkPath(QString path);
	quint32 need_frames;
	QString default_frames_path;
	QString frame_name_templ;
	QString frames_path;
	ProcessFrameInf pfi;
	quint32 frame_num;
	quint32 frame_for_sync_num;
	QString cur_mode;
	bool imit_inf;
	bool working;
	int need_read_frames;
public slots:
	void processFrame(QString frame_name);
signals:
	void toFramesLog(QString msg);
	void toProtocol(QString msg);
	void finishReceive(int frames_count);
	void frameInfToFile(QString str);
};

