#include "PSModule.h"
#include "Settings.h"

#pragma warning (push, 0)
#include <QTextCodec>
#pragma warning (pop)

QString PSModule::ag_addr = "";
QString PSModule::ps_addr = "";
int PSModule::ps_num = 0;
int PSModule::ag_port = 0;
int PSModule::ps_port = 0;

PSModuleDevice::PSModuleDevice(char * _add_str, QString _addr, int _port) 
	: HWDevice(), addr(_addr), port(_port), add_str(_add_str)
{
	init();
}

void PSModuleDevice::init()
{
	SErrorLog::Instance().writeln(QString("%1:%2").arg(addr).arg(port));
	ps_socket.connectToHost(addr,port);
	if (!ps_socket.waitForConnected(5000))
		throw PS_Err(QString("источник питания: ошибка соединения %1").\
		arg(ps_socket.error()).toUtf8(), ps_socket.error());
}
void PSModuleDevice::deinit()
{
	ps_socket.close();
}


void PSModuleDevice::PS_SLEW(double _slew)
{
	ps_socket.write(QString(":VOLT:SLEW %1%2\r\n").arg(_slew).\
		arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);

}

void PSModuleDevice::PS_SENSE(bool _sense)
{
	ps_socket.write(QString("SENS:FUNC:VOLT %1%2\r\n").arg(_sense ? "ON" : "OFF").\
		arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);

}


void PSModuleDevice::PS_ON()
{
	int a = ps_socket.write(QString("OUTP ON%1\r\n").\
		arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
}

void PSModuleDevice::PS_OFF()
{

	ps_socket.write(QString("OUTP OFF%1\r\n").\
		arg(add_str).toLatin1());
	if(!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
}

void PSModuleDevice::PS_SET_VOLT(double _volt)
{
	ps_socket.write(QString(":VOLT %1%2\r\n").arg(_volt).\
		arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);
}

void PSModuleDevice::PS_SET_CURR(double _curr)
{
	ps_socket.write(QString(":CURR %1%2\r\n").arg(_curr).\
		arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);
}

bool PSModuleDevice::selfTest()
{
	if(ps_socket.bytesAvailable() != 0)
		ps_socket.readAll();
	ps_socket.write("*TST?\r\n");
	ps_socket.waitForBytesWritten(3000);
	//Sleep(100);
	ps_socket.waitForReadyRead(3000);
	QString tmp = ps_socket.readAll();
	bool tmp_ok;
	if ((tmp.toInt(&tmp_ok) != 0)||!tmp_ok)
		throw PS_Err(tmp.toStdString().c_str(), 1);
	return true;
}

bool PSModuleDevice::PS_IS_ON()
{
	return (PS_GET_VOLT()>0.5);
}

// FIXME: Oleg: переделать на один метод с аргументом-запросом 
double PSModuleDevice::PS_GET_VOLT()
{
	if(ps_socket.bytesAvailable() != 0)
		ps_socket.readAll();
	QString tmp_str = add_str;
	if (add_str != "")
		tmp_str.remove(0,1);
	ps_socket.write(QString("MEAS:VOLT?%1\r\n").\
		arg(tmp_str).toLatin1());
	if(!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(500);
	if(!ps_socket.waitForReadyRead(3000))
		throw PS_Err(QString("Ошибка приема данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	return QString(ps_socket.readAll()).toDouble();
}

double PSModuleDevice::PS_GET_CURR()
{
	if(ps_socket.bytesAvailable() != 0)
		ps_socket.readAll();
	QString tmp_str = add_str;
	if (add_str != "")
		tmp_str.remove(0,1);
	ps_socket.write(QString("MEAS:CURR?%1\r\n").\
		arg(tmp_str).toLatin1());
	if(!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	//Sleep(500);
	if(!ps_socket.waitForReadyRead(3000))
		throw PS_Err(QString("Ошибка приема данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	return QString(ps_socket.readAll()).toDouble();
}

void PSModuleDevice::PS_SET_POMEH(double _volt, double topstar, int freq)
{
	ps_socket.write(QString("ARB:FUNC:TYPE VOLT, (@1)\r\n").toLatin1());
	ps_socket.write(QString("ARB:FUNC:SHAP PULS, (@1)\r\n").toLatin1());
	ps_socket.write(QString("ARB:CURR:PULS:STAR 2, (@1)\r\n").toLatin1());
	ps_socket.write(QString("ARB:VOLT:PULS:STAR %1, (@1)\r\n").arg(_volt - topstar).toLatin1());
	ps_socket.write(QString("ARB:CURR:PULS:TOP 2, (@1)\r\n").toLatin1());
	ps_socket.write(QString("ARB:VOLT:PULS:TOP %1, (@1)\r\n").arg(_volt + topstar).toLatin1());
	ps_socket.write(QString("ARB:CURR:PULS:STAR:TIM %1, (@1)\r\n").arg(0.25/freq).toLatin1());
	ps_socket.write(QString("ARB:VOLT:PULS:STAR:TIM %1, (@1)\r\n").arg(0.25 / freq).toLatin1());
	ps_socket.write(QString("ARB:CURR:PULS:TOP:TIM %1, (@1)\r\n").arg(0.5 / freq).toLatin1());
	ps_socket.write(QString("ARB:VOLT:PULS:TOP:TIM %1, (@1)\r\n").arg(0.5 / freq).toLatin1());
	ps_socket.write(QString("ARB:CURR:PULS:END:TIM %1, (@1)\r\n").arg(0.25 / freq).toLatin1());
	ps_socket.write(QString("ARB:VOLT:PULS:END:TIM %1, (@1)\r\n").arg(0.25 / freq).toLatin1());

	ps_socket.write(QString("ARB:COUN INF, (@1)\r\n").toLatin1());
	ps_socket.write(QString("VOLT:MODE ARB, (@1)\r\n").toLatin1());
	ps_socket.write(QString("TRIG:ARB:SOUR BUS\r\n").toLatin1());
	ps_socket.write(QString("OUTP ON, (@1)\r\n").toLatin1());
	ps_socket.write(QString("INIT:TRAN (@1)\r\n").toLatin1());
	ps_socket.write(QString("*TRG\r\n").toLatin1());

	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").\
		arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);
}



PSModule::PSModule()
{
	RenewDevices();
}


void PSModule::RenewDevices()
{
	try
	{
		SettingsManager config("Cometa", "СПО МКПА МЦА");

		ps_addr = config.GetString("ps_addr", "192.168.1.205");
		ps_num = config.GetInt("ps_num", 31);
		ps_port = config.GetInt("ps_port", 5025);
		ag_addr = config.GetString("ag_addr", "192.168.1.105");
		ag_port = config.GetInt("ag_port", 5025);

#ifdef SECOND_SERVER
		AddDevice<SorensenDevice>("ИП Sorensen XTR 40-21", "");
#else 
#ifdef	BKOI2_SERVER
		ag_addr = config.GetString("ps_addr", "192.168.1.104");
		ag_port = config.GetInt("ps_port", 5025);
		AddDevice<AgilentDevice>("ИП Agilent N6705 СЕРВИС", QString(", (@%1)").arg(config.GetInt("serv_chan", 2)).toLocal8Bit().data());
		AddDevice<AgilentDevice>("ИП Agilent N6705 БКОИ", QString(", (@%1)").arg(config.GetInt("bkoi_chan", 1)).toLocal8Bit().data());
#else
		ag_addr = config.GetString("ag_addr", "192.168.1.105");
		ag_port = config.GetInt("ag_port", 5025);
		AddDevice<AgilentDevice>("ИП Agilent N6700 НИ", ", (@2)");
		AddDevice<AgilentDevice>("ИП Agilent N6700 БКОИ", ", (@1)");
#endif
#endif
	}
	catch(std::exception& err)
	{
		SErrorLog::Instance().writeln(err.what());
	}
}

bool PSModule::selfTest(const QString& device)
{
	try
	{
		switchDevice(device);
		bool res = (**this)->selfTest();
		if (res)
		{
			err_msg = QString("%1 протестирован успешно").arg(device);
			if (!device.contains("БКОИ") && !device.contains("СЕРВИС"))
			{
				PS_SET_VOLT(27.0);
				PS_ON();
				if (device == "ИП Sorensen XTR 40-21")
				{
					status["ИБП"] = "ВКЛЮЧЕН";
				}
				else
				{
					PS_SET_CURR(1.2);
					status["НИ"] = "ВКЛЮЧЕН";
				}
			}
			(**this)->tested = true;
		}
		return res;
	}
	catch (std::exception& err)
	{
		err_msg = err.what();
		return false;
	}
}

SorensenDevice::SorensenDevice(char* _addr) \
	: PSModuleDevice(_addr, PSModule::ps_addr, PSModule::ps_port)
{
	int a = getSocket()->write(QString("*ADR %1\r\n").arg(PSModule::ps_num).toLatin1());
	getSocket()->waitForBytesWritten(3000);
}

AgilentDevice::AgilentDevice(char* _addr) \
	: PSModuleDevice(_addr, PSModule::ag_addr, PSModule::ag_port)
{
}
