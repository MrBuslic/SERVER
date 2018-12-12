#include "TempControlResistance.h"

void TempControlResThread::run()
{
	bool on = false;
	sem = new QSemaphore(0);
	QSettings settings("Cometa", "СПО МКПА МЦА");
	provod_res = settings.value("provod_res", "0:0:0").toString().split(":");
	while (!on)
	{
		try
		{
			td_data.clear();
			QVariantList tmp_data;
			emit needBSDKData(65, 75, tmp_data);
			if (writeBsdkData(tmp_data))
			{
				emit needUKPData(100, 150, tmp_data);
				if (writeUkpData(tmp_data))
					emit hasNewTdData(td_data);
			}
		}
		catch (std::exception err)
		{
			emit toProtocol(err.what());
		}
		catch (...)
		{
			emit toProtocol("Неизвестное исключение в потоке измерения сопротивления ТД");
		}
		on = sem->tryAcquire(1, 300000);
	}
	delete sem;
}

void TempControlResThread::stop()
{
	sem->release(1);
}

bool TempControlResThread::writeBsdkData(QVariantList& _data)
{
	if (_data.size() != 3)
		return false;
	double tmp_td_res;
	for (int i = 0; i < _data.size(); i++)
	{
		tmp_td_res = (_data[i].toDouble() - 60 - provod_res[i].toDouble()) * 4;
		td_data.push_back(tmp_td_res);
	}
	_data.clear();
	return true;
}

bool TempControlResThread::writeUkpData(QVariantList& _data)
{
	if (_data.size() != 9)
		return false;
	double tmp_td_res;
	for (int i = 0; i < _data.size(); i++)
	{
		tmp_td_res = (_data[i].toDouble() - 100) / 0.405;
		td_data.push_back(tmp_td_res);
	}
	_data.clear();
	return true;
}
