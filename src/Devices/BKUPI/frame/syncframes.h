#ifndef SYNCFRAMES_H
#define SYNCFRAMES_H

#include "cbkinf_descriptor.h"
#include <QObject>
class SyncFramesClass : public QObject
{
public:
	SyncFramesClass(QObject* parent = 0) 
		: QObject(parent),
		ReceiveFrameDataEvent(CreateEventA(0, false, false, ""))
	{}
	HANDLE ReceiveFrameDataEvent;
	enum DATA_TYPE{KVIT_KPI = 0, KVIT_SCHZK = 1, SCHBK = 2, SCHBK_LEN = 3, MAX_IND = 4};
	QVariant getData(DATA_TYPE type);
	void waitNewFrame(DATA_TYPE type);
	void clearData();
	void setMaxWaitFrameTime(int max_wait);
public slots:
	void receiveNewInf(QVariantList inf);
private:
	int wait_time;
	bool checkData(DATA_TYPE type);
	QVariantList frames_inf;
signals:
	void toProtocol(QString str);
};


#endif