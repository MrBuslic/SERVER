#ifndef SERIAL_H
#define SERIAL_H

extern "C"
{
	#include <vtvm6068.h>
}

#include <windows.h>
#include <fstream>
#include <vector>
#include <string>
#include "assert.h"
#include <boost/format.hpp>


// LKA VM definitions
enum eLKA_VM
{
	VM_Fake = 0, // default value to store interface non-initialized state
	VM0 = 0x1,
	VM1 = 0x2,
	VM2 = 0x4,
	VM3 = 0x8,
	VM_ALL = VM0|VM1|VM2|VM3
};

static const int LKA_VM_COUNT = 4;

static eLKA_VM VMs[] = {VM0, VM1, VM2, VM3};

static int VmToArrayIdx(eLKA_VM vm)		// return index in [0..3]!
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

static int VmToNumber(eLKA_VM vm)		// return index in [1..4]!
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
#define RS422_MIN_LOG_LEVEL logInfo //logDebug logNone logAll   logInfo
#else
#define RS422_MIN_LOG_LEVEL logNone
#endif

#define RX_RETRIES 20 //in ms
#define RX_WAIT	4 //in ms

typedef std::vector<UCHAR> UCharList;

class RS422Exception : public std::exception
{
public:
	RS422Exception(const char* msg) : std::exception(msg) {};
};

class RS422
{
public:
	RS422(const ViPChar comName);
	~RS422();
	bool InitSerialPort();
	bool ChangeSerialSpeed(ViReal64 baud);
	bool DeInitSerialPort();
	void ShowErrorDesc();
	INT ReadData(INT bufLength, UCHAR* buf);
	INT WriteData(INT bufLength, UCHAR* buf);

    bool IsInitialized();
	bool ClearQueue();
	void SetCallback(LogProc pLogProc);
	void SetError(const char* msg);
	char* GetPortName();

	// VM switching for 4-in-1 interface mode
	static const int s_iMaxVMs = 3;
	eLKA_VM GetCurrentVM() const;
	bool SwitchVM(eLKA_VM vm);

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
	eLKA_VM m_eCurVM;
	ViReal64 m_aSpeeds[s_iMaxVMs];
	
	LogProc m_LogProc;

    bool b_FirstRead;
	std::fstream log;
	UCharList m_RxQueue;
};

RS422* GetRS422Instance(const char* portName);
void FreeRS422Instance(RS422* ptr);

#endif