#pragma once

#include "MFSKModule.h"
#include "MDSModule.h"
#include "MT8K4LModule.h"
#include "OSC5Module.h"

class STUFF_Err : public std::exception
{
public:
	STUFF_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

enum stuffChannels
{
	RBSH_CHAN = 1
};

enum NagrChannels
{
	U_MSHMO =1,
	R_MSHMO =2,
	U_MSHMR =3,
	R_MSHMR =4,

	U_PSHMO =5,
	R_PSHMO =6,
	U_PSHMR =7,
	R_PSHMR =8,

	U_KUO =9,
	R_KUO =10,
	U_KUR =11,
	R_KUR =12

};

class STUFFModuleDevice : public HWDevice
{
public:
	STUFFModuleDevice(char* addr)
	{
		wanted_list.insert("МФСК24", boost::shared_ptr<HWDevice>());
	}
	static const int MVKU_Group = (1<<17) | (1<<18) | (1<<19) | (1<<20);
	static const int work_mask    = 0xAAA;
	static const int control_mask = 0x555;
	boost::shared_ptr<MFSKModuleDevice> mfsk()
	{
		return wanted_device<MFSKModuleDevice>("МФСК24");
	}
};

class ADSSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	ADSSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("АДС128", boost::shared_ptr<HWDevice>());
	}
};

class MT8K4LSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	MT8K4LSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("МТ8-4Л", boost::shared_ptr<HWDevice>());
	}
};

class MDSSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	MDSSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("МДС32", boost::shared_ptr<HWDevice>());
	}
};


class OSCSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	OSCSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("ОСЦ5", boost::shared_ptr<HWDevice>());
	}
};

class GSCHSTUFFModuleDevice : public STUFFModuleDevice
{
public:
	GSCHSTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr)
	{
		wanted_list.clear();
		wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
	}
};

class LKASTUFFModuleDevice : public STUFFModuleDevice
{
public:
	LKASTUFFModuleDevice(char* addr) : STUFFModuleDevice(addr) {}
};

class STUFFModule : public Dereferencer<STUFFModuleDevice>
{
private:
	STUFFModule();
	friend struct Loki::CreateUsingNew<STUFFModule>;
public:
	void RenewDevices(){}
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev); 
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "прочее";
	}
	bool rbsh_on();
	bool rbsh_off();

	bool MVKU_UKP_On(int mask);
	bool MVKU_UKP_Off();
	bool MVKU_Poll();
	OSC5ModuleDevice* getOSC(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<OSC5ModuleDevice>("ОСЦ5").get();
	}
	MT8K4LModuleDevice* getMT8K4L(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MT8K4LModuleDevice>("МТ8-4Л").get();
	}
	MDSModuleDevice* getMDS(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MDSModuleDevice>("МДС32").get();
	}
	MFSKModuleDevice* getMFSK(const QString& dev_name)
	{
		switchDevice(dev_name);
		return (**this)->wanted_device<MFSKModuleDevice>("МФСК24").get();
	}
};

SINGLETON_DEF(STUFFModule);