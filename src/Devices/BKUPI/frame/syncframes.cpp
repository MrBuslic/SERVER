#include "syncframes.h"
#include <qcoreapplication.h>
#include <qdatetime.h>

bool SyncFramesClass::checkData(DATA_TYPE type)
{
	QMutexLocker locker(&mutex);

	bool res = false;
	if(frames_inf.count() <= type)
		return false;

	switch(type)
	{
		case KVIT_KPI : res = (frames_inf.at(KVIT_KPI).toUInt() > 0); break;
		case KVIT_SCHZK: res = (frames_inf.at(KVIT_SCHZK).toUInt() > 0); break;
		case SCHBK: res = (frames_inf.at(SCHBK_LEN).toUInt() == 32); break;
		default:
			res = false;
	};

	return res;
}

void SyncFramesClass::receiveNewInf(QVariantList inf)
{
	if(!receive_frame_inf)
		return;

	while(inf.count() < MAX_IND)
		inf << QVariant();

	QMutexLocker locker(&mutex);

	if(frames_inf.isEmpty())
		frames_inf = inf;
	else
	{
		while(frames_inf.count() <= MAX_IND)
			frames_inf << QVariant();

		frames_inf[KVIT_KPI] = frames_inf[KVIT_KPI].toUInt() + inf[KVIT_KPI].toUInt();
		frames_inf[KVIT_SCHZK] = frames_inf[KVIT_SCHZK].toUInt() + inf[KVIT_SCHZK].toUInt();
		if(frames_inf[SCHBK_LEN].toUInt() >= 32)
		{
			frames_inf[SCHBK] = inf[SCHBK].toULongLong();
			frames_inf[SCHBK_LEN] = frames_inf[SCHBK_LEN].toUInt();
		}
		else
		{
			frames_inf[SCHBK] = (frames_inf[SCHBK].toULongLong()  << inf[SCHBK_LEN].toUInt()) | inf[SCHBK].toULongLong();
			frames_inf[SCHBK_LEN] = frames_inf[SCHBK_LEN].toUInt() + inf[SCHBK_LEN].toUInt();
		}
	}
}

QVariant SyncFramesClass::getData(DATA_TYPE type)
{
	waitNewFrame(type);
	
	QMutexLocker locker(&mutex);

	QVariant ret_val = 0;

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
	QTime time;
	time.start();
	int tmp_time = wait_time  * 2.5;
	while(!checkData(type) && (time.elapsed() <= tmp_time))
	{
		Sleep(500);
		QCoreApplication::processEvents();
	}
}