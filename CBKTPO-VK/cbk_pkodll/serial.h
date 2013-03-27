#ifndef SERIAL_H
#define SERIAL_H

#if defined(CBKPKO_DLL) // inside DLL
# define CBKPKO_API   __declspec(dllexport) 
#else // outside DLL
# define CBKPKO_API   __declspec(dllimport)
#endif

extern "C"
{
	#include <vtvm6068.h>
}

#include <fstream>
#include <vector>
#include "assert.h"


// CBK VM definitions
enum eCBK_VM
{
	VM_Fake = 0, // default value to store interface non-initialized state
	VM0 = 0x1,
	VM1 = 0x2,
	VM2 = 0x4,
	VM3 = 0x8,
	VM_ALL = VM0|VM1|VM2|VM3
};

static const int CBK_VM_COUNT = 4;

static eCBK_VM VMs[] = {VM0, VM1, VM2, VM3};

static int VmToArrayIdx(eCBK_VM vm)		// return index in [0..3]!
{
	switch(vm)
	{
		case VM0:
			return 0;
		case VM1:
			return 1;
		case VM2:
			return 2;
		case VM3:
			return 3;
		default:
			assert(false);
	}
	return 0;
}

static int VmToNumber(eCBK_VM vm)		// return index in [1..4]!
{
	return VmToArrayIdx(vm)+1;
}

// RS422 logging levels
enum eLogLevel 
{
	logAll = 0,
	logDebugVerbose,
	logDebug,
	logInfo,
	logWarning,
	logError,
	logNone
};

typedef void (*LogProc)(LPCSTR log);

#define RS422_DEFAULT_LOG_LEVEL logDebug //logDebug

#ifdef _DEBUG
#define RS422_MIN_LOG_LEVEL logInfo //logDebug logNone logAll
#else
#define RS422_MIN_LOG_LEVEL logNone
#endif

#define RX_RETRIES 20 //in ms
#define RX_WAIT	5 //in ms

typedef std::vector<UCHAR> UCharList;

class RS422Exception : public std::exception
{
public:
	RS422Exception(const char* msg) : std::exception(msg) {};
};

class CBKPKO_API RS422
{
public:
	RS422(const ViPChar comName="VXI0::8::INSTR");
	~RS422();
	bool InitSerialPort();
	bool ChangeSerialSpeed(ViReal64 baud);
	bool DeInitSerialPort();
	void ShowErrorDesc();
	INT ReadData(INT bufLength, UCHAR* buf);
	INT WriteData(INT bufLength, UCHAR* buf);
	bool LoopbackTest();
	bool IsInitialized();
	bool ClearQueue();
	void SetCallback(LogProc pLogProc);
	void SetError(const char* msg);
	char* GetPortName();

	// VM switching for 4-in-1 interface mode
	static const int s_iMaxVMs = 4;
	eCBK_VM GetCurrentVM() const;
	bool SwitchVM(eCBK_VM vm);

protected:
	void DbgLog(std::string what, eLogLevel loglevel=RS422_DEFAULT_LOG_LEVEL);
	INT ReadDataToQueue();

public:
	eLogLevel m_MinLogLevel;

protected:
	ViInt16 m_aRxViBuffer[vtvm6068_READ_BUFF_SIZE];
	ViInt16 m_aTxViBuffer[vtvm6068_SEND_BUFF_SIZE];
	ViInt16 m_aViAcks[vtvm6068_READ_BUFF_SIZE];
	ViSession m_iHandle;
	ViStatus m_iStatus;
	ViPChar m_sComName;
	eCBK_VM m_eCurVM;
	ViReal64 m_aSpeeds[s_iMaxVMs];
	
	LogProc m_LogProc;
#if defined(CBKPKO_DLL)
	bool b_FirstRead;
	std::fstream log;
	UCharList m_RxQueue;
#endif
};

CBKPKO_API RS422* GetRS422Instance(const char* portName);
CBKPKO_API void FreeRS422Instance(RS422* ptr);

#endif