#pragma once

#include "FrameDBController.hpp"
#pragma warning (push, 0)
#include <QTcpSocket>
#include <QObject>
#include <QThread>

#pragma warning (pop)

class FrameDBObject : public QObject
{
	Q_OBJECT
public:
	FrameDBObject();
public slots:
	void newFrame(QVariant _msg);
private:
	std::shared_ptr<FrameDBController> frame_db_ctrl;
	bool frame_connected;
};

class FrameDBThread : public QThread
{
	Q_OBJECT
public:
	FrameDBThread(){}
protected:
	void run();
signals:
	void newFrameSignal(QVariant _msg);
};