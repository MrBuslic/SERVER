#pragma once
#include "MBK02ModuleDevice.h"


class MBK02Module : public Dereferencer<MBK02ModuleDevice>
{
private:
	MBK02Module()
	{
		AddDevice<MBK02ModuleDevice>("МБК02", "0");
	}
	friend struct Loki::CreateUsingNew<MBK02Module>;

public:
	///Заглушка обновления списка устройств
	void RenewDevices(){}
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "МБК02";
	}
};
SINGLETON_DEF(MBK02Module);