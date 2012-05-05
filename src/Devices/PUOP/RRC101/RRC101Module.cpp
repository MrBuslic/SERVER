#define __WIN32__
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

RRC101ModuleDevice::RRC101ModuleDevice(char* addr) : m_pPort(CSerialPortPtr(new CSerialPort())), HWDevice()
{
	//m_pPort->SetPortName(const_cast<char*>(addr.toStdString().c_str()));
	m_pPort->SetPortName(addr);
};

bool RRC101ModuleDevice::_ReadFromPort()
{
	return (m_pPort->SyncReadFromPort((u_int8_t*)m_RxBuf, RRC001Result::RAWSTRING_LENGTH) == RRC001Result::RAWSTRING_LENGTH);
};

RRC001Result RRC101ModuleDevice::GetMeasure()
{
	if (!m_pPort->IsOpen())
		//return false; 
		throw RRC101_Err("Не установлена связь с компаратором", 0);
	
	m_pPort->ClearInputBuffer();
	int failcount = 0;
	for (; !_ReadFromPort() && (failcount < 15); ++failcount)
		Sleep(100);
	if (failcount == 15)
		//return false; //
		throw RRC101_Err("Ошибка снятия измерения", 0);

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
	RRC001Result value;
	try
	{
		Initialize();
		try
		{
			value = GetMeasure();
		}
		catch (const RRC101_Err& err)
		{
			SetAccumMode(RRC101_AccumOff);
			Sleep(1000);

			value = GetMeasure();
		};

		//timeGetTime()
		// TODO: -	проверить интервал между пакетами информации ?

		if (value.m_iFreqMode != Freq_5MHz)
		{
			// TODO: вывести "Неверный код частоты с Ч7-1014. Установка кода частоты"
			SetFreqMode(Freq_5MHz);
			Sleep(1500);
			value = GetMeasure();
			if (value.m_iFreqMode != Freq_5MHz)
				throw RRC101_Err("Код частоты в Ч7-1014 не устанавливается", 0);
		};

		return true;
	}
	catch(const std::exception& e)
	{
		err_msg = QString("Тестирование частотного компаратора: %s").arg(e.what());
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