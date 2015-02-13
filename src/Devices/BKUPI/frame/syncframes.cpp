#include "syncframes.h"
#include <qcoreapplication.h>

bool SyncFramesClass::checkData(DATA_TYPE type)
{
	if(!frames_inf.isEmpty()) 
		return false;
	bool res = false;
	mutex.lock();
	switch(type)
	{
		case KVIT_KPI : res = (frames_inf.at(KVIT_KPI).toUInt() > 0); break;
		case KVIT_SCHZK: res = (frames_inf.at(KVIT_SCHZK).toUInt() > 0); break;
		case SCHBK: res = (frames_inf.at(SCHBK).toUInt() == 31); break;
		default:
			res = false;
	};
	mutex.unlock();
	return res;
}

void SyncFramesClass::receiveNewInf(QVariantList inf)
{
	if(!receive_frame_inf)
		return;

	while(inf.count() != MAX_IND)
		inf << QVariant();

	mutex.lock();
	if(frames_inf.isEmpty())
		frames_inf = inf;
	else
	{
		while(frames_inf.count() != MAX_IND)
			frames_inf << QVariant();

		frames_inf[KVIT_KPI] = frames_inf[KVIT_KPI].toUInt() + inf[KVIT_KPI].toUInt();
		frames_inf[KVIT_SCHZK] = frames_inf[KVIT_SCHZK].toUInt() + inf[KVIT_SCHZK].toUInt();
		frames_inf[SCHBK] = (frames_inf[SCHBK].toULongLong()  << inf[SCHBK_LEN].toUInt()) | inf[SCHBK].toULongLong();
		frames_inf[SCHBK_LEN] = frames_inf[SCHBK_LEN].toUInt() + inf[SCHBK_LEN].toUInt();
	}
	mutex.unlock();
	SetEvent(ReceiveFrameDataEvent);
}

QVariant SyncFramesClass::getData(DATA_TYPE type)
{
	receive_frame_inf = true;
	waitNewFrame(type);
	
	mutex.lock();
	QVariant ret_val;
	if(!frames_inf.isEmpty())
		return ret_val;

	if(frames_inf.count() > type)
	{
		if(type == SCHBK)
			ret_val = frames_inf[type].toULongLong();
		else
		{
			quint32 tmp = frames_inf[type].toUInt();
			if(tmp > 0)
			{
				frames_inf[type] = --tmp;
				ret_val = true;
			}
			else
				ret_val = false;
		}
	}
	mutex.unlock();
	return ret_val;
}

void SyncFramesClass::clearData()
{
	receive_frame_inf = false;
	emit stopSendFrameInf();
	frames_inf.clear();
}

void SyncFramesClass::setMaxWaitFrameTime(int max_wait)
{
	wait_time = max_wait;
}

void SyncFramesClass::waitNewFrame(DATA_TYPE type)
{
	for(int i = 0; i < 2; ++i)
	{
		if(checkData(type))
			break;

		QTime time;
		time.start();
		while(MsgWaitForMultipleObjects(1, &ReceiveFrameDataEvent, FALSE, wait_time, QS_ALLEVENTS) != 0)
		{
			QCoreApplication::processEvents();
			if(time.elapsed() >= wait_time)
			{
				toProtocol("Ошибка получения данных: превышен заданный временной интервал исполнения");
				break;
			}
		}
		ResetEvent(ReceiveFrameDataEvent);
	}
}