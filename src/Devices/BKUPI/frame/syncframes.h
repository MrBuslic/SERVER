#ifndef SYNCFRAMES_H
#define SYNCFRAMES_H
#include <Windows.h>
#pragma warning (push, 0)
#include <QObject>
#include <qmutex.h>
#include <qvariant.h>
#pragma warning (pop)
/**
*	\class синхронизации кадров
*
*/
class SyncFramesClass : public QObject
{
	Q_OBJECT
public:
	/**
	*	\brief конструктор
	*
	*/
	SyncFramesClass(QObject* parent = 0) 
		: QObject(parent),
		EndSyncEvent(CreateEventA(0, false, false, "")), 
		EndKpiEvent(CreateEventA(0, false, false, "")),
		receive_frame_inf(false)
	{}

	HANDLE EndSyncEvent;
	HANDLE EndKpiEvent;
	enum DATA_TYPE{KVIT_KPI = 0, KVIT_SCHZK = 1, SCHBK = 2, SCHBK_LEN = 3, MAX_IND = 4};
	/**
	*	\brief получить данные
	*
	*/
	QVariant getData(DATA_TYPE type);
	/**
	*	\brief ожидание времени
	*
	*/
	void waitNewFrame(DATA_TYPE type);
	/**
	*	\brief очистка данных
	*
	*/
	void clearData();
	/**
	*	\brief установка времени ожидания
	*
	*/
	void setMaxWaitFrameTime(int max_wait);
	/**
	*	\brief установка результата 
	*
	*/
	void setSyncRes(DWORD res)
	{
		sync_res = res;
	}
	/**
	*	\brief получение результата
	*/
	DWORD getSyncRes()
	{
		return sync_res;
	}
	/**
	*	\brief запуск приёма кадров
	*
	*/
	void startReceiveFrame()
	{
			receive_frame_inf = true;
	}
public slots:
/**
*	\brief  прием нового кадра
*
*/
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