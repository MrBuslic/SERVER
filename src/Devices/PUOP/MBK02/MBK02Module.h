#pragma once
#include "MBK02ModuleDevice.h"


class MBK02Module : public Dereferencer<MBK02ModuleDevice>
{
private:
	MBK02Module()
	{
		AddDevice<MBK02ModuleDevice>("МБК02", "0");
	}

public:
	///Заглушка обновления списка устройств
	void RenewDevices(){}
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "МБК02";
	}

	static MBK02Module& Instance()
	{
		static MBK02Module inst;
		return inst;
	}
	MBK02Module(MBK02Module const&) = delete;
	MBK02Module& operator= (MBK02Module const&) = delete;
};

typedef MBK02Module SMBK02Module;