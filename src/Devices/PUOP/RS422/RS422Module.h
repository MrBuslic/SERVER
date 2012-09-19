#pragma once
#include "hwmodule.h"

class RS422ModuleDevice : public HWDevice
{
public:
	RS422ModuleDevice(ViRsrc _addr);
	~RS422ModuleDevice();
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
	ViRsrc addr;
	friend class RS422Module;
	static const int max_buf_size = 256;
};

class RS422Module : public Dereferencer<RS422ModuleDevice>
{
private:
	RS422Module();
	friend struct Loki::CreateUsingNew<RS422Module>;
public:
	void RenewDevices();
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "RS-422";
	}

};

SINGLETON_DEF(RS422Module);