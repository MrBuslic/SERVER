#pragma once

#include "hwmodule.h"
#include "RS422Module.h"
#include "MDSModule.h"
#include "MFSKModule.h"

#include "CBK_Tests.h"

#pragma warning (push, 0) 
#include <QApplication>
#include <QVariant>
#include <QList>
#include "Rom.h"
#pragma warning (pop) 
///////////////////////////////////////////////////////////////////////////////////

#define CHECK(_f, i) if (!_f) { throw i; };

/*!
 * \brief
 * Класс исключения, генерируемого при ошибках взаимодействия с ТПО ЦБК
 * 
 */
class CBK_Err : public std::exception
{
public:
	CBK_Err(const char* msg, int err_code) 
		: std::exception(msg), code(err_code) { }
	int code;
};

QString GetAbsPath(const QString& shortName);

enum romFlag
{
	romInvalid = 0x10,
	romBOS = 0x1,
	romSPO = 0x2,
	romBCU = 0x4,
	romNotInit = 0x8
};

class CBKModuleDevice : public HWDevice
{
	friend class CBKModule;

	class ChannelResolver;

	enum eraseFlags
	{
		rfEraseBusy   = (1<<1),
		rfEraseAll    = (1<<2),
		rfCheckFast   = (1<<3),
		rfAllVMs      = (1<<4),

		rfNoHold      = (1<<5)
	};

	enum runType
	{
		runHelp		= 0,
		runErase	= (1<<1),
		runWrite	= (1<<2),
		runCompare	= (1<<3)
	};
protected:
	MemShareClass mem_server;
	typedef boost::shared_ptr<RomInteractionInterface> RomInteractionInterfacePtr;

private:
	bool RomOp(RomInteractionInterface*  pRomIf, unsigned short runMode, 
		unsigned short runFlags, QString romname);

public:
	enum RomInterfaceType
	{
		romInterface_PKO,
		romInterface_MKO,
		romInterface_MKO_Restricted,
		romInterface_PKO_Restricted
	};

	RomInteractionInterfacePtr GetPkoRomInterface(int vmnumber, bool restricted);
	virtual bool selfTest(QString& err_msg) = 0;
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	static void newLog(LPCSTR logStr);

	CBKModuleDevice();
	unsigned int get_Chan(const QString& chan) const;

	virtual ~CBKModuleDevice();
	void initPKO();
	void deinitPKO();

	/*Процедура прошивки ТППО*/
	bool WriteTPP(RomInteractionInterface* pRom, QString romname);
	bool WriteTPPNoHold(RomInteractionInterface* pRom, QString romname);
	bool CompareTPP(RomInteractionInterface* pRom, QString romname);
	bool CompareTPPFull(RomInteractionInterface* pRom, QString romname);
	ULONG  CheckErrstate(); 
	void EraseSector(RomInteractionInterface* pRom, unsigned int sector); // vmId in [0,3]
	int CheckImageType(QString romname);
	void ValidateImateTypeWithString(const QString& romname, const QString& romType);

	// Железные методы
	unsigned int getTele();
	void VMMaskOn(UINT mask);
	void VMMaskOff(UINT mask);
	bool VMState(eCBK_VM vm);
	void CBKOn();
	void CBKOff();
	void SetHold(UINT mask);

protected:
	typedef int (*intResolustionFunc)(int);
public:
	boost::shared_ptr<MFSKModuleDevice> power_mfsk();
protected:
	boost::shared_ptr<MFSKModuleDevice> hold_mfsk();
	boost::shared_ptr<MDSModuleDevice> mds();
	void VMMaskSwitch(UINT mask, intResolustionFunc pfn);
	void OpenRom(const QString& romname);

protected:	
	std::string addr, rompath;

	static CPko* pkoIf;
	static CRom* rom;
	static bool was_init;
	static QString pkoIfAddr;
	static const int tele_mask = 0x1FF;
	static const int CBK_VM_COUNT = 4;
	// задержка в мс при замыкании управляющих цепей ЦБК
	static const int ControlDelay = 200; 
};

/* Класс для чтения результатов БТПО после включения ЦБК 
(понадобится включать ЦБК и контролировать телеметрию) */
class BTPOModuleDevice : public CBKModuleDevice
{
public:
	BTPOModuleDevice(const QString& adr){}

	bool selfTest(QString& err_msg);
private:
	static const int NTEST = 6;
};

/* Класс для загрузки и оценки результатов ТПО ВК */
class TPOVKModuleDevice : public CBKModuleDevice
{
public:
	TPOVKModuleDevice(const QString& _addr); 

	bool selfTest(QString& err_msg);
};

class CBKModule : public Dereferencer<CBKModuleDevice>
{
private:
	CBKModule();
public:
	void RenewDevices(){}
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev); 
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "ЦБК";
	}
	void testEmit(const QString& msg);
	static CBKModule& Instance()
	{
		static CBKModule inst;
		return inst;
	}
	CBKModule(CBKModule const&) = delete;
	CBKModule& operator= (CBKModule const&) = delete;
};
