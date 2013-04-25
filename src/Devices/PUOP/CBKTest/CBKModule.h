#pragma once

#include "hwmodule.h"
#include "RS422Module.h"
#include "MDSModule.h"
#include "MFSKModule.h"
#include "OMNIBUSModule.h"

#pragma warning (push, 0) 
#include <QApplication>
#include <QVariant>
#include <QList>
#include "Rom.h"
#pragma warning (pop) 
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

/*!
 * \brief
 * Каналы МДС для снятия телеметрии
 */
enum eTelemetryChan  // 
{
	teleAll = 1,
	teleVM0 = 2,
	teleVM1 = 3,
	teleVM2 = 4,
	teleVM3 = 5,
	teleGT0 = 6,
	teleGT1 = 7,
	teleGT2 = 8,
	teleGT3 = 9
};

/*!
 * \brief
 * Каналы МФСК для подачи управляющих воздействий на ЦБК.
 * 
*/
enum eControlChan	// 
{
	controlOnCommon = 15,
	controlOnVM0 = 17,
	controlOnVM1 = 18,
	controlOnVM2 = 19,
	controlOnVM3 = 20,

	controlOffCommon = 16,
	controlOffVM0 = 21,
	controlOffVM1 = 22,
	controlOffVM2 = 23,
	controlOffVM3 = 24,

	controlHoldVM0 = 21,
	controlHoldVM1 = 22,
	controlHoldVM2 = 23,
	controlHoldVM3 = 24,
};

static eTelemetryChan TelemetryChans[] = {teleVM0, teleVM1, teleVM2, teleVM3};
static eControlChan ControlOnChans[]   = {controlOnVM0, controlOnVM1, controlOnVM2, controlOnVM3};
static eControlChan ControlOffChans[]  = {controlOffVM0, controlOffVM1, controlOffVM2, controlOffVM3};
static eControlChan ControlHoldChans[] = {controlHoldVM0, controlHoldVM1, controlHoldVM2, controlHoldVM3};		// unused

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

#include "MemMapProto.h"
#include <map>

/*!
 * \brief
 * Класс для связи с отладчиком ЦБК.
 * 
 * Обеспечивает двусторонний обмен информацией через разделяемую память.
 * 
 */
class MemShareClass
{
public:
	MemShareClass();
	enum servstate
	{
		eError,
		eConnecting,
		eHandshake,
		eRead,
		eFin
	};
	typedef servstate (MemShareClass::*statecb)(MemMapServer*);

	void InitStates();
	bool RunTests(const QString& testName);
	unsigned int pko_addr;
	unsigned int foi_addr;
	unsigned int mfsk_addr;
	unsigned int mfsk_z_addr;
	unsigned int mds_addr;

protected:
	bool testSucceeded;
	std::map<servstate, statecb> states;
	servstate cbConnecting(MemMapServer* server) ;
	servstate cbHandshake(MemMapServer* server)	;
	servstate cbRead(MemMapServer* server) ;
};


///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

const QString defaultRomName =  "/ROM/current/SPO.rom";

#define CHECK(_f, i) if (!_f) { throw i; };

/*!
 * \brief
 * Класс исключения, генерируемого при ошибках взаимодействия с ТПО ЦБК
 * 
 */
class CBK_Err : public std::exception
{
public:
	CBK_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

QString GetAbsPath(const QString& shortName);

enum romFlag
{
	romInvalid = 0x10,
	romBOS = 0x1,
	romSPO = 0x2,
	romBCU = 0x4
};

class CBKModuleDevice : public HWDevice
{
	friend class CBKModule;

	class ChannelResolver
	{
	public:
		static eTelemetryChan TelemetryChan(eCBK_VM vm)
		{
			return TelemetryChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlOnChan(eCBK_VM vm)
		{
			if (vm == VM_Fake)
				return controlOnCommon;
			return ControlOnChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlOffChan(eCBK_VM vm)
		{
			if (vm == VM_Fake)
				return controlOffCommon;
			return ControlOffChans[VmToArrayIdx(vm)];
		};
		static eControlChan ControlHoldChan(eCBK_VM vm)
		{
			return ControlHoldChans[VmToArrayIdx(vm)];
		};
	};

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
	QMap<QString, eTelemetryChan> tele_chan_map;

private:
	int usePKO(unsigned short runMode, unsigned short runFlags, int vmnumber, QString romname);

public:
	virtual bool selfTest(QString& err_msg) = 0;
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	static void newLog(LPCSTR logStr);

	CBKModuleDevice() : HWDevice() 
	{
		tele_chan_map["ПП"] = teleAll;
		tele_chan_map["ВП1"] = teleVM0;
		tele_chan_map["ВП2"] = teleVM1;
		tele_chan_map["ВП3"] = teleVM2;
		tele_chan_map["ВП4"] = teleVM3;
		tele_chan_map["ГТ1"] = teleGT0;
		tele_chan_map["ГТ2"] = teleGT1;
		tele_chan_map["ГТ3"] = teleGT2;
		tele_chan_map["ГТ4"] = teleGT3;
	};
	unsigned int get_Chan(const QString& chan) const
	{
		QMap<QString, eTelemetryChan>::const_iterator itr = tele_chan_map.constFind(chan);
		if(itr == tele_chan_map.constEnd())
			throw std::exception(QString("Обращение к неизвестному индексу %1 в массиве tele_chan_map").arg(chan).toLocal8Bit());
		
		return *itr - 1;
	}

	virtual ~CBKModuleDevice();
	void initPKO();
	void deinitPKO();

	/*Процедура прошивки ТППО*/
	int WriteTPP(int vmnumber, QString romname);
	int CompareTPP(int vmnumber, QString romname);
	ULONG  CheckErrstate(); 
	int EraseSector(unsigned int vmId, unsigned int sector); // vmId in [0,3]
	int CheckImageType(QString romname);

	// Железные методы
	unsigned int getTele();
	bool VMState(eCBK_VM vm);
	bool VMMaskOn(UINT mask);
	bool VMMaskOff(UINT mask);
	bool VMMaskSwitch(UINT mask, eControlChan (*func)(eCBK_VM));
	bool CBKOn();
	bool CBKOff();
	bool SetHold(UINT mask);
	bool HoldOn(eCBK_VM vm);
	bool HoldOff(eCBK_VM vm);

protected:
	void OpenRom(const QString& romname);

protected:	
	boost::shared_ptr<MFSKModuleDevice> power_mfsk();
	boost::shared_ptr<MFSKModuleDevice> hold_mfsk();
	boost::shared_ptr<MDSModuleDevice> mds();
	std::string addr, rompath;

	static CPko* pkoIf;
	static CRom* rom;
	static bool was_init;
	static QString pkoIfAddr;
	static const int tele_mask = 0x1FF;
	static const int CBK_VM_COUNT = 4;
	static const int ControlDelay = 2000; // задержка в мс при замыкании управляющих цепей ЦБК
};

/*Класс для чтения результатов БТПО после включения ЦБК (понадобится включать ЦБК и контролировать телеметрию)*/
class BTPOModuleDevice : public CBKModuleDevice
{
public:
	BTPOModuleDevice(const QString& adr){}

	bool selfTest(QString& err_msg);
private:
	static const int NTEST = 6;
};

/*Класс для загрузки и оценки результатов ТПО ВК*/
class TPOVKModuleDevice : public CBKModuleDevice
{
public:
	TPOVKModuleDevice(const QString& _addr); 

	bool selfTest(QString& err_msg);
};

class CBKSignalClass : public QObject
{
	Q_OBJECT
private:
	CBKSignalClass(){}
	friend struct Loki::CreateUsingNew<CBKSignalClass>;
public:
	void emit_signal(const QString& msg)
	{
		emit toLog(msg);
	}
signals:
	void toLog(QString msg);
};

class CBKModule : public Dereferencer<CBKModuleDevice>
{
private:
	CBKModule();
	friend struct Loki::CreateUsingNew<CBKModule>;
public:
	void RenewDevices(){}
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev); 
	bool selfTest(const QString& device);
	static QString getNamePrefix()
	{
		return "ЦБК";
	}
	void testEmit(const QString& msg);

};
SINGLETON_DEF(CBKModule);
SINGLETON_DEF(CBKSignalClass);
