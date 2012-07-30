#ifndef __WIN32__
#define __WIN32__
#endif

#include "RRC101Module.h"
#include "Settings.h"
#include "serial_port/sport.h"

static SettingsManager config("Cometa", "СПО МКПА для БКУПИ");

const QString rrc_port = config.GetString("rrc_port", "COM3");

bool RRC101ModuleDevice::Initialize()
{
	if (!m_pPort->OpenPort())
		throw RRC101_Err("Ошибка открытия порта", 1);
	if (!m_pPort->SetPortSettings(BR_9600, b8, NO, ONE, FC_NO, 0xFFFFFFFF, 0, 0))
		throw RRC101_Err("Ошибка инициализации порта", 1);	
	return true;
};

bool RRC101ModuleDevice::Deinitialize()
{
	if (!m_pPort->IsOpen())
		return false;
	if (!m_pPort->ClosePort())
		throw RRC101_Err("Ошибка закрытия порта", 1);	
	return true;
};

RRC101ModuleDevice::RRC101ModuleDevice(char* addr) : m_pPort(CSerialPortPtr(new CSerialPort())), HWDevice(), m_iLastPartialRead(0)
{
	//m_pPort->SetPortName(const_cast<char*>(addr.toStdString().c_str()));
	memset(m_RxBuf, 0, 255);
	m_pPort->SetPortName(addr);
};

void DbgLog(const wchar_t* fmt, ...)
{
		va_list pArg;
		static const int FMT_SZ = 255;
		wchar_t fmtbuffer[FMT_SZ];
		memset(fmtbuffer, 0, sizeof(wchar_t)*FMT_SZ);

		va_start(pArg, fmt);
		swprintf_s(fmtbuffer, FMT_SZ, fmt, pArg);
		va_end(pArg);

		OutputDebugString(fmtbuffer);
};

bool RRC101ModuleDevice::_ReadFromPort()
{
	int rxSz = m_pPort->SyncReadFromPort((u_int8_t*)(m_RxBuf) + m_iLastPartialRead, RRC001Result::RAWSTRING_LENGTH);
	//OutputDebugString((boost::wformat(L"Got %x bytes\n") % rxSz).str().c_str());
	if (rxSz == 0) 
		return false;

	if (rxSz < RRC001Result::RAWSTRING_LENGTH)
	{
		if (m_iLastPartialRead == 0)
		{
			m_iLastPartialRead = rxSz;
			//OutputDebugString(L"Concatting buffer...\n");
			return false;
		}
		else if ((m_iLastPartialRead + rxSz) == RRC001Result::RAWSTRING_LENGTH)
		{
			m_iLastPartialRead = 0;
			//OutputDebugString(L"Buffer reconstructed!\n");
			return true;
		}
		else if ((m_iLastPartialRead + rxSz) < RRC001Result::RAWSTRING_LENGTH)
		{
			//OutputDebugString(L"!!! Re-concatting buffer...\n");
			m_iLastPartialRead += rxSz;
			return false;
		}
		else // if ((m_iLastPartialRead + rxSz) > RRC001Result::RAWSTRING_LENGTH)
		{
			throw RRC101_Err("Ошибка снятия измерения - неверный размер данных при чтении", 0);
		}
	}
	else if (rxSz == RRC001Result::RAWSTRING_LENGTH)
		return true;
};

RRC001Result RRC101ModuleDevice::GetMeasure()
{
	if (!m_pPort->IsOpen())
		//return false; 
		throw RRC101_Err("Не установлена связь с компаратором", 0);
	
	m_pPort->ClearInputBuffer();

	static const int READ_MAXWAIT = 2000;
	static const int READ_TIMESTEP = 50;
	static const int _READ_ATTEMPTS = READ_MAXWAIT / READ_TIMESTEP;

	int failcount = 0;
	for (; !_ReadFromPort() && (failcount < _READ_ATTEMPTS); ++failcount)
		Sleep(READ_TIMESTEP);
	//DbgLog(L"Read: %x fails\n", failcount);
	//OutputDebugString((boost::wformat(L"Read: %x fails\n") % failcount).str().c_str());

	if (failcount == _READ_ATTEMPTS)
		//return false; //
		throw RRC101_Err("Ошибка снятия измерения - нет данных", 0);

	return RRC001Result(m_RxBuf);
};

void RRC101ModuleDevice::SetFreqMode(RRC001_Freq mode)
{
	if (!m_pPort->IsOpen())
		//return false; 
		throw RRC101_Err("Не установлена связь с компаратором", 0);

	char cMode = char(mode);
	u_int8_t* pMode = (u_int8_t*)&cMode;
	if (m_pPort->SyncSendToPort(pMode, 1) != 1)
		throw RRC101_Err("Ошибка установки частотного режима компаратора", 0);

};

void RRC101ModuleDevice::SetAccumMode(AccumMode_t mode)
{
	if (!m_pPort->IsOpen())
		//return false; 
		throw RRC101_Err("Не установлена связь с компаратором", 0);

	u_int8_t* pMode = (u_int8_t*)&mode;
	if (m_pPort->SyncSendToPort(pMode, 1) != 1)
		throw RRC101_Err("Ошибка установки режима компаратора", 0);
};

bool RRC101ModuleDevice::SelfTest(QString& err_msg)
{
	try
	{
		if (m_pPort->IsOpen())
			return true;
		
		return Initialize();
	}
	catch(const std::exception& e)
	{
		err_msg = QString("Тестирование частотного компаратора: %1").arg(e.what());
		return false;
	};
};

bool RRC101Module::selfTest(const QString& device)
{

	if(!switchDevice(device))
		return false;

	err_msg = device;

	if (!(**this)->SelfTest(err_msg))
		return false;

	err_msg +=": протестирован успешно";

	return true;
}

RRC101Module::RRC101Module()
{
#ifdef SECOND_SERVER
	AddDevice<RRC101ModuleDevice>("Компаратор Ч7-1014", rrc_port.toLocal8Bit());
#endif
}