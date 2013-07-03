#pragma once

#undef UNICODE
#undef _UNICODE

#include <windows.h>
#include <stdio.h>
#include <conio.h>
#include <tchar.h>
#include <assert.h>
#pragma comment(lib, "user32.lib")

#include <exception>

static const int BUF_SIZE = 4096;
typedef unsigned int BITFIELD;

static const TCHAR szName[]		= TEXT("Local\\MyFileMappingObject");
static const TCHAR szRxEventName[] = TEXT("Local\\DbgRx");
static const TCHAR szTxEventName[] = TEXT("Local\\DbgTx");

enum eRunResult
{
	DBG_CLEANRUN = 0,   // нормальное завершение работы интерпретатора, но не обязательно успешное прохождение теста - см. флаг bSuccess в сообщении 
						// TODO: перенести флаг сюда?
	DBG_TERM,			// закрытие отладчика
	DBG_HUP,			// для отправки при "зависании" - бесконечный цикл, отсутствие ответа за определённый интервал 
	DBG_KEEPALIVE,

	DBG_USERCODE = 0xF	
};

typedef struct MemMessage
{
	//const DWORD m_magic;
	int			m_code;
	DWORD		m_dataLen;
	
	BITFIELD	bSuccess : 1;
	BITFIELD	bFinal	 : 1;
	BITFIELD	bStart	 : 1;
	BITFIELD	bRead	 : 1;
	BITFIELD	bTermReq : 1;

	char data[BUF_SIZE];

	MemMessage() : m_code(0), m_dataLen(0) // msgtype(pipeNop), datatype(msgNone) m_magic(MEM_MAGIC), 
	{
		ZeroMemory(&data, sizeof(char)*BUF_SIZE);
		ZeroMemory(&m_dataLen+4, 4); //hackerish way to reset all flags
	}
	void SetMessage(char* msg)
	{
		assert(_tcslen(msg)<BUF_SIZE);
		memcpy(&data, msg, strlen(msg)*sizeof(char));
	}
	void Clear()
	{
		ZeroMemory(this, sizeof(MemMessage));
	}
} MEMMSG, *PMEMMSG;					 

class MemMapBase
{
public:
	MemMapBase() : m_hMapFile(NULL), m_hRxEvent(NULL), m_hTxEvent(NULL), m_pMsg(NULL) {};
	~MemMapBase() {};
	virtual bool Init() = 0;
	virtual bool IsValid() = 0;
	virtual PMEMMSG RxMsg() = 0;
	virtual PMEMMSG TxMsg() = 0;
	bool GetData(DWORD timeout=INFINITE)
	{
		switch (WaitForSingleObject(m_hRxEvent, timeout))
		{
		case WAIT_OBJECT_0:
			ResetEvent(m_hRxEvent);
			return true;
		default:
			//throw std::exception("Wait failed");
			return false;
		};
	}
	bool PostData()
	{
		SetEvent(m_hTxEvent);
		return true;
	}
protected:
	HANDLE m_hMapFile, m_hRxEvent, m_hTxEvent;
	PMEMMSG m_pMsg;

	PMEMMSG GetMsg1() 
	{
		return &m_pMsg[0];
	}
	PMEMMSG GetMsg2() 
	{
		return &m_pMsg[1];
	}
	//...
};

class MemMapServer : public MemMapBase
{
public:
	MemMapServer() : MemMapBase()
	{

	}
	~MemMapServer()
	{
		TxMsg()->Clear();
		TxMsg()->bTermReq = true;
		PostData();

		if (m_pMsg)
			UnmapViewOfFile(m_pMsg);
		if (m_hMapFile)
			CloseHandle(m_hMapFile);
		if (m_hRxEvent)
			CloseHandle(m_hRxEvent);
		if (m_hTxEvent)
			CloseHandle(m_hTxEvent);
	}
	bool Init()
	{
		m_hTxEvent = CreateEvent(NULL, TRUE, FALSE, szTxEventName); 
		m_hRxEvent = CreateEvent(NULL, TRUE, FALSE, szRxEventName); 
		if ((m_hRxEvent == NULL) || (m_hTxEvent == NULL))
		{
			throw std::exception("Could not create Tx/Rx event object.",GetLastError());
		}

		m_hMapFile = CreateFileMapping(
			INVALID_HANDLE_VALUE,    // use paging file
			NULL,                    // default security
			PAGE_READWRITE,          // read/write access
			0,                       // maximum object size (high-order DWORD)
			sizeof(MEMMSG)*2,                // maximum object size (low-order DWORD)
			szName);                 // name of mapping object

		if (m_hMapFile == NULL)
		{
			throw std::exception("Could not create file mapping object.",GetLastError());
		}
		m_pMsg = (PMEMMSG) MapViewOfFile(m_hMapFile,   // handle to map object
			FILE_MAP_ALL_ACCESS, // read/write permission
			0,
			0,
			sizeof(MEMMSG)*2);

		if (m_pMsg == NULL)
		{
			CloseHandle(m_hMapFile);
			throw std::exception("Could not map view of file.", GetLastError());
		}

		ZeroMemory(m_pMsg, sizeof(MEMMSG)*2);
	
		return true;
	}
	bool IsValid()
	{
		return (m_pMsg != NULL);
	}
	PMEMMSG TxMsg()
	{
		return GetMsg1();	
	}
	PMEMMSG RxMsg()
	{
		return GetMsg2();	
	}				  
};

class MemMapClient : public MemMapBase
{
public:
	MemMapClient() : MemMapBase()
	{

	}
	~MemMapClient()
	{
		if (m_pMsg)
			UnmapViewOfFile(m_pMsg);
		if (m_hMapFile)
			CloseHandle(m_hMapFile);
		if (m_hRxEvent)
			CloseHandle(m_hRxEvent);
		if (m_hTxEvent)
			CloseHandle(m_hTxEvent);
	}

	bool Init()
	{
		m_hTxEvent = OpenEvent(EVENT_ALL_ACCESS, TRUE, szRxEventName);	 // NB: swapped names!
		m_hRxEvent = OpenEvent(EVENT_ALL_ACCESS, TRUE, szTxEventName);  
		if ((m_hRxEvent == NULL) || (m_hTxEvent == NULL))
		{
			throw std::exception("Could not open Tx/Rx event object.",GetLastError());
		}											  

		m_hMapFile = OpenFileMapping(
			FILE_MAP_ALL_ACCESS,   // read/write access
			FALSE,                 // do not inherit the name
			szName);               // name of mapping object

		if (m_hMapFile == NULL)
		{
			throw std::exception("Could not open mapping object.",GetLastError());
		}

		m_pMsg = (PMEMMSG) MapViewOfFile(m_hMapFile, // handle to map object
			FILE_MAP_ALL_ACCESS,  // read/write permission
			0,
			0,
			sizeof(MEMMSG)*2);

		if (m_pMsg == NULL)
		{
			CloseHandle(m_hMapFile);				   
			throw std::exception("Could not map view of file.", GetLastError());				   
		}

		ZeroMemory(m_pMsg, sizeof(MEMMSG)*2);
		return true;
	}

	bool IsValid()
	{
		return (m_pMsg != NULL);
	}
	void Msg()
	{
		//MessageBox(NULL, m_pMsg->data, TEXT("Process2"), MB_OK);
	}
	PMEMMSG TxMsg()
	{
		return GetMsg2();	
	}
	PMEMMSG RxMsg()
	{
		return GetMsg1();	
	}				  
};

