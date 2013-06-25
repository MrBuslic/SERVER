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

class MkoRomInterface : public RomInteractionInterface
{
	static const int MKO_BLOCK_SIZE_BYTES = 64;
	static const int MKO_BLOCK_SIZE_DWORDS = MKO_BLOCK_SIZE_BYTES / 4;
	static const int KPA_MKO_ADDR = 1;

	enum Command_Timeout
	{
		Timeout_DataRd = 4000,
		Timeout_Command = 4000,
		Timeout_RomOp = 30000,
	};

	enum Client_Subaddr
	{
		SAddr_BufferIndex = 0x2,
		SAddr_Data = 0x5
	};

	enum TPO_CommandWord
	{
		CMD_EraseSector = 0x1,
		CMD_IsClear = 0x2,
		CMD_ResetBufferIndex = 0x3,
		CMD_GetBufferIndex = 0x4,
		CMD_AppendDataBuffer = 0x5,
		CMD_SetFlashOpAddr = 0x6,
		CMD_GetFlashOpAddr = 0x7,
		CMD_WriteFlashData = 0x8,
		CMD_ReadFlashData = 0x9
	};

	typedef QVector<byte> DATABUF;
	DATABUF ReceiveBlock(ULONG romAddress, ULONG sizeBytes);

	OMNIBUSModule* pOmniModule;
public:
	MkoRomInterface(OMNIBUSModule* pOmni) : pOmniModule(pOmni)
	{ };
	//MkoRomInterface(MApplication* parent)
	//{
	//	pOmniModule = &(parent->getModuleReference<OMNIBUSModule>());
	//};
 
	void PlainMessageOut(char* pMessage) override;
	bool ClearOsBuf()	override;
	bool CleanChip() override;
	bool CleanSector(ULONG index) override;
	bool BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
};

class RestrictedMkoRomInterface : public MkoRomInterface
{
public:
	RestrictedMkoRomInterface(OMNIBUSModule* pOmni) : MkoRomInterface(pOmni)
	{ };
	bool CleanSector(ULONG index) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
};

class RestrictedPkoRomInterface : public PkoRomInterface
{
public:
	RestrictedPkoRomInterface(CPko* p_Pko, int vmNumber, bool doSpeedSwitch, LogProc p_LogProc)
		: PkoRomInterface(p_Pko, vmNumber, doSpeedSwitch, p_LogProc) {};
	bool CleanSector(ULONG index) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
};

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
	QMap<QString, eTelemetryChan> tele_chan_map;

	typedef boost::shared_ptr<RomInteractionInterface> RomInteractionInterfacePtr;

private:
	bool RomOp(RomInteractionInterface*  pRomIf, unsigned short runMode, unsigned short runFlags, QString romname);
	//int usePKO(unsigned short runMode, unsigned short runFlags, int vmnumber, QString romname);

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

	// Железные методы
	unsigned int getTele();
	bool VMMaskOn(UINT mask);
	bool VMMaskOff(UINT mask);
	bool VMState(eCBK_VM vm);
	bool VMMaskSwitch(UINT mask, eControlChan (*func)(eCBK_VM));
	bool CBKOn();
	bool CBKOff();
	bool SetHold(UINT mask);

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
