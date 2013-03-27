#include "stdafx.h"
#include "serial.h"

#define SLOWINIT

#ifdef SLOWINIT
#define _Init_Delay(x) Sleep(x)
#else
#define _Init_Delay(x)
#endif

std::string HexForBuffer(INT bufLength, UCHAR* buf)
{
	std::string ret;
	for (INT i=0; i<bufLength; i++)
	{
		ret += (boost::format("0x%X ") % int(buf[i])).str(); 
	}
	return ret;
}

std::string HexForBuffer(UCharList arr)
{
	std::string ret;
	for (UCharList::size_type i=0; i<arr.size(); ++i)
	{
		ret += (boost::format("0x%X ") % int(arr.at(i))).str(); 
	}
	return ret;
}

////////////////////////////// Constructor, destructor and VM switching

void RS422::DbgLog(std::string what, eLogLevel loglevel)
{
	if (loglevel>=m_MinLogLevel)
		log << what << std::endl;
}

#ifndef _DEBUG
#define DbgLog(...) 
#endif

RS422::RS422(const ViPChar comName) : 
	b_FirstRead(true), m_iHandle(0), m_iStatus(0), m_sComName(comName), m_LogProc(NULL),
	m_MinLogLevel(RS422_MIN_LOG_LEVEL), m_eCurVM(VM_Fake)
{ 
	if (RS422_MIN_LOG_LEVEL != logNone)
	{
		std::string portId, fixedName(comName);
		size_t start(fixedName.find("::")), end(fixedName.rfind("::"));
		portId.assign(fixedName, start+2, end-start-2);
		log.open(str(boost::format("rs422.%s.log") % portId).c_str(), std::ios_base::out | std::ios_base::trunc);
	}
	for (int i=0; i<s_iMaxVMs; i++)
		m_aSpeeds[i] = 9600;
}

RS422::~RS422()
{
	if (IsInitialized())	
		DeInitSerialPort();		//safely closing port
}

bool RS422::IsInitialized()
{
	return (m_iHandle!=0);
}

eCBK_VM RS422::GetCurrentVM()  const
{
	return m_eCurVM;
}

bool RS422::SwitchVM(eCBK_VM vm) 
{
	//ReadDataToQueue();
	DbgLog((boost::format("VM switch request: %i->%i") % m_eCurVM % vm).str(), logInfo);
	// sanity checks
	if ((VmToNumber(vm) > s_iMaxVMs))
		return false;
	if (m_eCurVM == vm)
	{
		Sleep(1000);
		ReadDataToQueue();
		ClearQueue();
		return true;
	}

	// disconnecting FIFO from current channel
	if (m_eCurVM != VM_Fake)
	{
		ClearQueue();
		m_iStatus = vtvm6068_connectDisconnectHWFIFO(m_iHandle, vtvm6068_DISCONNECT_HWFIFO, vtvm6068_TX_CHANNEL, VmToNumber(m_eCurVM)); //
		if (m_iStatus)
			return false; 
		DbgLog((boost::format(" - TX FIFO Disconnect  from ch#%i OK") % VmToNumber(m_eCurVM)).str());

		m_iStatus = vtvm6068_connectDisconnectHWFIFO(m_iHandle, vtvm6068_DISCONNECT_HWFIFO, vtvm6068_RX_CHANNEL, VmToNumber(m_eCurVM));
		if (m_iStatus)
			return false; 
		DbgLog((boost::format(" - RX FIFO Disconnect  from ch#%i OK") % VmToNumber(m_eCurVM)).str());
	}


	// connecting FIFO to a new current channel
	//ClearQueue();
	m_iStatus = vtvm6068_connectDisconnectHWFIFO(m_iHandle, vtvm6068_CONNECT_HWFIFO, vtvm6068_TX_CHANNEL, VmToNumber(vm)); //
	if (m_iStatus)
		return false;
	DbgLog((boost::format(" - TX FIFO Connect to ch#%i OK") % VmToNumber(vm)).str());

	m_iStatus = vtvm6068_connectDisconnectHWFIFO(m_iHandle, vtvm6068_CONNECT_HWFIFO, vtvm6068_RX_CHANNEL, VmToNumber(vm));
	if (m_iStatus)
		return false; 
	DbgLog((boost::format(" - RX FIFO Connect to ch#%i OK") % VmToNumber(vm)).str());
	
	//for (int i=0; i<5; i++)
	//{
	//	Sleep(200);
	//	ReadDataToQueue();
	//}


	// remeber the new VM as current
	m_eCurVM = vm;

	if (!ChangeSerialSpeed(m_aSpeeds[VmToArrayIdx(vm)]))
		return false;
	DbgLog(" - VM switch done!", logInfo);
	//ClearQueue(); // FIXME: is that ok?
	return true;
}

////////////////////////////// Logging and error handling 

void RS422::SetCallback(LogProc pLogProc)
{
	m_LogProc = pLogProc;
}

void RS422::SetError(const char* msg)
{
 if (m_LogProc)
	 m_LogProc(msg);
}

void RS422::ShowErrorDesc()
{
	static char err_msg[256];
	if (m_iStatus)//если ошибка
	{
		vtvm6068_error_message(	m_iHandle, m_iStatus, err_msg);
		SetError((boost::format("RS422: VISA error: %s") % err_msg).str().c_str());
		DbgLog((boost::format(" = Error message: %s") % err_msg).str(), logError);
		vtvm6068_error_query(m_iHandle, (ViPInt32)&m_iStatus, err_msg);
		SetError((boost::format("RS422: VISA error: %s") % err_msg).str().c_str());
		DbgLog((boost::format(" = Error query: %s") % err_msg).str(), logError);
		//throw RS422Exception(std::string(tmpStr));//my_exception: public std::exception
	}
}

////////////////////////////// Init and deinit

bool RS422::InitSerialPort()
{
	DbgLog("Initializing port", logDebug);
	DbgLog((boost::format("Init: device ID = %s") % m_sComName).str(), logInfo);
	_Init_Delay(100);
	m_iStatus = vtvm6068_init(m_sComName, 1, 1, &m_iHandle);
	if (m_iStatus)
		return false;
	DbgLog(" - Open");
	_Init_Delay(100);
	m_iStatus = vtvm6068_reset(m_iHandle);
	if (m_iStatus)
		return false;
	DbgLog(" - Reset");

	for (int chanNum=1; chanNum<=s_iMaxVMs; chanNum++) // config all channels
	{
		_Init_Delay(100);
		m_iStatus = vtvm6068_setupTxRxChannel(m_iHandle,	chanNum, 
			vtvm6068_CONFIGURE_AS_TX, 
			vtvm6068_PARITY_ODD,
			vtvm6068_NUM_BITS_8, 
			vtvm6068_STOP_BITS_2,
			vtvm6068_INTERFACE_422, 
			vtvm6068_PROT_UART, 
			vtvm6068_ENC_NRZ);
		if (m_iStatus)
			return false;
		DbgLog((boost::format(" - CH#%i: Mode & TX Cfg OK") % chanNum).str());

		_Init_Delay(100);
		m_iStatus = vtvm6068_setupTxRxChannel(m_iHandle,	chanNum, 
			vtvm6068_CONFIGURE_AS_RX, 
			vtvm6068_PARITY_ODD,
			vtvm6068_NUM_BITS_8, 
			vtvm6068_STOP_BITS_2,
			vtvm6068_INTERFACE_422, 
			vtvm6068_PROT_UART, 
			vtvm6068_ENC_NRZ);
		if (m_iStatus)
			return false; 
		DbgLog((boost::format(" - CH#%i: Mode & RX Cfg OK") % chanNum).str());
	}

	//SwitchVM(VM0);			// default VM = 0
	return true;
}

bool RS422::DeInitSerialPort()
{
	m_iStatus = vtvm6068_close(m_iHandle);
	if (m_iStatus)
		return false;
	m_iHandle = 0;
	return true;
}

bool RS422::ChangeSerialSpeed(ViReal64 baud)
{
	DbgLog((boost::format("Change speed request to %i, cur VM=%i") % baud % m_eCurVM).str(), logInfo);
	m_iStatus = vtvm6068_setupBaudRate(m_iHandle, VmToNumber(m_eCurVM), baud, vtvm6068_DIVISOR_16); //
	if (m_iStatus)
		return false;
	m_aSpeeds[VmToArrayIdx(m_eCurVM)] = baud;			// save speed
	DbgLog(" - VM6068 Speed set to 9600");
	return true;
}

////////////////////////////// Misc utils

char* RS422::GetPortName()
{
	return m_sComName;
}

bool RS422::LoopbackTest()
{
	DbgLog("Starting loopback self-tests...", logInfo);
	UCHAR rx[255], tx[255];
	for (int i=0; i<255; i++)
		tx[i] = i;
	ZeroMemory(&rx, 255);

	try
	{
		if (!InitSerialPort())
			throw(RS422Exception("Failed port init"));
		//iof.ChangeSerialSpeed(115200);
		if (!(WriteData(5, &tx[0]) == 5))
			throw(RS422Exception("Failed 5 byte write"));
		Sleep(30);
		if (!(ReadData(4, &rx[0]) == 4)) //TODO: check read data for validity?
			throw(RS422Exception("Failed 4 byte read"));
		Sleep(30);
		if (!(WriteData(2, &tx[5]) == 2))
			throw(RS422Exception("Failed 2 byte write"));
		Sleep(30);
		if (!(ReadData(3, &rx[0]) == 3))
			throw(RS422Exception("Failed 1 byte read"));
		Sleep(30);
		if (!ChangeSerialSpeed(9600))
			throw(RS422Exception("Failed @ setting speed = 9600"));
		Sleep(30);
		if (!(WriteData(5, &tx[0]) == 5))
			throw(RS422Exception("Failed 5 byte write"));
		Sleep(30);
		if (!(ReadData(5, &rx[0]) == 5)) //TODO: check read data for validity?
			throw(RS422Exception("Failed 5 byte read"));
		Sleep(30);

		if (!ChangeSerialSpeed(115200))
			throw(RS422Exception("Failed @ setting speed = 115200"));
		Sleep(30);
		if (!(WriteData(5, &tx[0]) == 5))
			throw(RS422Exception("Failed 5 byte write"));
		Sleep(30);
		if (!(ReadData(5, &rx[0]) == 5)) //TODO: check read data for validity?
			throw(RS422Exception("Failed 5 byte read"));
		Sleep(30);

		if (!ChangeSerialSpeed(9600))
			throw(RS422Exception("Failed @ setting speed = 9600"));
		Sleep(30);
		if (!(WriteData(5, &tx[0]) == 5))
			throw(RS422Exception("Failed 5 byte write"));
		Sleep(30);
		if (!(ReadData(5, &rx[0]) == 5)) //TODO: check read data for validity?
			throw(RS422Exception("Failed 5 byte read"));
		Sleep(30);

		if (!DeInitSerialPort())
			throw(RS422Exception("Failed port deinit"));
	}
	catch (RS422Exception e)
	{
		DbgLog("Loopback self-tests failed!", logError);
		DbgLog(e.what(), logError);
		return false;
	}
	DbgLog("Loopback self-tests completed successfully!", logInfo);		
	return true;
}

////////////////////////////// Data Tx/Rx handling 

bool RS422::ClearQueue()
{
	DbgLog("Clear queue request", logInfo);
	if (m_RxQueue.size())
		DbgLog((boost::format("Queue clear: driver queue wasn't empty (had %i bytes = %s)") % m_RxQueue.size() % HexForBuffer(m_RxQueue)).str(), logWarning);
	m_RxQueue.clear(); //purge data from local Rx buffer
	//ViInt16 arr16[vtvm6068_READ_BUFF_SIZE];
	//ViInt32 num = 0;
	//m_iStatus = vtvm6068_readDataViaFIFO(m_iHandle, arr16, m_aViAcks, &num);
	ReadDataToQueue();
	if (m_RxQueue.size())
		DbgLog((boost::format("Queue clear: VISA queue wasn't empty (had %i bytes = %s)") % m_RxQueue.size() % HexForBuffer(m_RxQueue)).str(), logWarning);
	if (m_iStatus)
		return false;
	DbgLog("Clear queue OK", logDebug);
	return true;
}

INT RS422::ReadDataToQueue()
{
	DbgLog("Read data to queue request", logDebug);

	ViInt32 num = 0; //, num2 = 0;
	
	ZeroMemory(m_aRxViBuffer, sizeof(ViInt16) * vtvm6068_READ_BUFF_SIZE);
	ZeroMemory(m_aViAcks, sizeof(ViInt16) * vtvm6068_READ_BUFF_SIZE);
	
	START_TIME(1)
	m_iStatus = vtvm6068_readDataViaFIFO(m_iHandle, m_aRxViBuffer, m_aViAcks, &num);
	// TODO: check acks?
	END_TIME(1)
#ifdef _DEBUG
	DbgLog((boost::format(" - Read from driver = %i words, %i s ") % num % t_d1).str(), logDebugVerbose);
#endif
	if (m_iStatus)
	{
		if (m_iStatus & vtvm6068_RECEIVE_QUEUE_EMPTY)
			DbgLog("No data from interface on read request!", logWarning);
		else
			ShowErrorDesc();
	}

	for (int i=0; i<num; i++)
		m_RxQueue.push_back((UCHAR)m_aRxViBuffer[i]);

	DbgLog((boost::format(" - Buffer of %i words released") % num).str());

	DbgLog((boost::format(" - Got %i new bytes, Rx Queue size: %i") % num % m_RxQueue.size()).str(), logDebug);
	return num;
}

INT RS422::ReadData(INT bufLength, UCHAR* buf)
{
	DbgLog((boost::format("Read data request (%i bytes)") % bufLength).str(), logDebug);
	//if (b_FirstRead)
	//{
	//	ReadDataToQueue();
	//	ClearQueue();
	//	b_FirstRead = false;
	//}
	ZeroMemory(buf, bufLength); // is it really needed?

	INT avaliableBytes = 0; 
	MSG msg;
	//checking that we have enogh data in local Rx queue

	//ResetEvent(RxEvent);
	ReadDataToQueue(); // Пробуем вынуть из очереди драйвера все данные, что у него есть

	// Если у нас накоплено данных меньше, чем запрошено, ещё полсекунды (10 раз по 50 мс) пробуем читать
	int cycle=1;
	while ((avaliableBytes = (bufLength <= m_RxQueue.size()) ? bufLength : m_RxQueue.size()) < bufLength) 
	{
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) //Цикл чтения оконных сообщений
        { 
            if (msg.message == WM_CLOSE||msg.message == WM_DESTROY||msg.message==0)//Если сообщения на закрытие формы
			{
				SendMessage(NULL ,msg.message,msg.wParam,msg.lParam); //Транслируем форме, hWnd = ???
				//throw er = 14; 
			}

			TranslateMessage(&msg);
            DispatchMessage(&msg); 
        } // End while 

		DWORD result = MsgWaitForMultipleObjectsEx(0, NULL, 
			     RX_WAIT, QS_ALLINPUT,0); //Ждем ответа

        if (result == WAIT_OBJECT_0 ) //Если пришло оконное сообщение проваливаемся на его обработку ^
            continue;
        else if (result == WAIT_TIMEOUT)  // если таймаут, пробуем прочитать ещё раз
		{
			ReadDataToQueue();
		}
		if (cycle == RX_RETRIES)
			break;
		cycle++;
	}

	if (avaliableBytes < bufLength)
		DbgLog((boost::format("WARNING: %i bytes requested, only %i avaliable in Rx queue") % bufLength % avaliableBytes).str(), logWarning);

	std::copy(m_RxQueue.begin(), m_RxQueue.begin() + avaliableBytes, buf);
	m_RxQueue.erase(m_RxQueue.begin(), m_RxQueue.begin() + avaliableBytes);

	if (m_RxQueue.size())
		DbgLog((boost::format("RX>> %s (%i left = %s)") % HexForBuffer(bufLength, buf) % m_RxQueue.size() % HexForBuffer(m_RxQueue)).str(), logInfo);
	else
		DbgLog((boost::format("RX>> %s") % HexForBuffer(bufLength, buf)).str(), logInfo);

	return avaliableBytes;
}

INT RS422::WriteData(INT bufLength, UCHAR* buf)
{
	DbgLog((boost::format("Write data request (%i bytes)") % bufLength).str(), logDebug);
	DbgLog((boost::format("TX<< %s") % HexForBuffer(bufLength, buf)).str(), logInfo);

	if (bufLength > vtvm6068_SEND_BUFF_SIZE)
		return -1; //buffer overrun?
	ZeroMemory(m_aTxViBuffer, sizeof(ViInt16)*vtvm6068_SEND_BUFF_SIZE);
	for (int i=0; i<bufLength; i++)
		m_aTxViBuffer[i] = ViInt16(buf[i]);

	DbgLog(" - Write word buffer prepared");
	START_TIME(1)
	m_iStatus = vtvm6068_loadDataViaFIFO(m_iHandle, m_aTxViBuffer, bufLength);
	END_TIME(1)
#ifdef _DEBUG
	DbgLog((boost::format(" - Write to driver = %i s") % t_d1).str(), logDebugVerbose);
#endif
	if (m_iStatus)
	{
		ShowErrorDesc();
		return 0;
	}
	DbgLog(" - Write succeeded");
	return bufLength; //FIXME: return actual size of data written?
}

////////////////////////////// Exports for internal object creation and destruction

CBKPKO_API RS422* GetRS422Instance(const char* portName)
{
	return (new RS422((const ViPChar)(portName)));
};

CBKPKO_API void FreeRS422Instance(RS422* ptr)
{
	delete ptr;
	ptr = NULL;
};
