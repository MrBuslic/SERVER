#include "TempControlResistance.h"
#include "rpc_loger.h"
void TempControlResThread::run()
{
	bool on = false;
	sem = new QSemaphore(0);
	QSettings settings(QApplication::applicationDirPath() + "/provod_res.ini", QSettings::IniFormat);
	settings.beginGroup("tech_res");
	tech_res_bsdk.clear();
	tech_res_ukp.clear();
	for (int i = 0; i < 3; i++)
	{
		tech_res_bsdk.push_back(settings.value(QString("tech_res_bsdk%1").arg(i)).toDouble());
		SRPCSignalClass::Instance().toLog(QString("tech_res_bsdk%1 %2").arg(i).arg(tech_res_bsdk.back()));
	}
	for (int i = 0; i < 9; i++)
	{
		tech_res_ukp.push_back(settings.value(QString("tech_res_ukp%1").arg(i)).toDouble());
		SRPCSignalClass::Instance().toLog(QString("tech_res_ukp%1 %2").arg(i).arg(tech_res_ukp.back()));
	}
	settings.endGroup();
	settings.beginGroup("poprav_res");
	poprav_res_bsdk.clear();
	poprav_res_ukp.clear();
	for (int i = 0; i < 3; i++)
	{
		poprav_res_bsdk.push_back(settings.value(QString("poprav_res_bsdk%1").arg(i)).toDouble());
		SRPCSignalClass::Instance().toLog(QString("poprav_res_bsdk%1 %2").arg(i).arg(poprav_res_bsdk.back()));
	}
	for (int i = 0; i < 9; i++)
	{
		poprav_res_ukp.push_back(settings.value(QString("poprav_res_ukp%1").arg(i)).toDouble());
		SRPCSignalClass::Instance().toLog(QString("poprav_res_ukp%1 %2").arg(i).arg(poprav_res_ukp.back()));
	}
	settings.endGroup();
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
		tmp_td_res = (_data[i].toDouble() - 60 - tech_res_bsdk.at(i) - poprav_res_bsdk.at(i) / 2) / 0.25;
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
		tmp_td_res = (_data[i].toDouble() - 100 - tech_res_ukp.at(i) - poprav_res_ukp.at(i) / 2) / 0.405;
		td_data.push_back(tmp_td_res);
	}
	_data.clear();
	return true;
}
