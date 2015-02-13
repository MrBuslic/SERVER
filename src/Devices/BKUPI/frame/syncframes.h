#ifndef SYNCFRAMES_H
#define SYNCFRAMES_H

#include "cbkinf_descriptor.h"
#include <QObject>
class SyncFramesClass : public QObject
{
	Q_OBJECT
public:
	SyncFramesClass(QObject* parent = 0) 
		: QObject(parent),
		ReceiveFrameDataEvent(CreateEventA(0, false, false, "")),
		EndSyncEvent(CreateEventA(0, false, false, "")), 
		EndKpiEvent(CreateEventA(0, false, false, "")),
		receive_frame_inf(false)
	{}
	HANDLE ReceiveFrameDataEvent;
	HANDLE EndSyncEvent;
	HANDLE EndKpiEvent;
	enum DATA_TYPE{KVIT_KPI = 0, KVIT_SCHZK = 1, SCHBK = 2, SCHBK_LEN = 3, MAX_IND = 4};
	QVariant getData(DATA_TYPE type);
	void waitNewFrame(DATA_TYPE type);
	void clearData();
	void setMaxWaitFrameTime(int max_wait);
	void setSyncRes(DWORD res)
	{
		sync_res = res;
	}
	DWORD getSyncRes()
	{
		return sync_res;
	}
public slots:
	void receiveNewInf(QVariantList inf);
private:
	QMutex mutex;
	bool receive_frame_inf;
	DWORD sync_res;
	int wait_time;
	bool checkData(DATA_TYPE type);
	QVariantList frames_inf;
signals:
	void stopSendFrameInf();
	void toProtocol(QString str);
};


#endif