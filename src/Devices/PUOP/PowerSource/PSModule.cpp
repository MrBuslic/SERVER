#include "PSModule.h"
#include "Settings.h"

static SettingsManager config("Cometa", "СПО МКПА для БКУПИ");

const QString ps_addr = config.GetString("ps_addr", "192.168.0.205");
const int ps_port = config.GetInt("ps_port", 10001);
const QString ag_addr = config.GetString("ag_addr", "192.168.0.105");
const int ag_port = config.GetInt("ag_port", 5025);

PSModuleDevice::PSModuleDevice(char * _add_str, QString _addr, int _port) : HWDevice(), addr(_addr), port(_port)
{
	add_str = _add_str;
	ps_socket.connectToHost(addr,port);
	if (!ps_socket.waitForConnected(5000))
		throw PS_Err(QString("источник питания: ошибка соединения %1").arg(ps_socket.error()).toUtf8(), ps_socket.error());
}

void PSModuleDevice::PS_ON()
{
	int a = ps_socket.write(QString("OUTP ON%1\r\n").arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
}
void PSModuleDevice::PS_OFF()
{
	ps_socket.write(QString("OUTP OFF%1\r\n").arg(add_str).toLatin1());
	if(!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
}
void PSModuleDevice::PS_SET_VOLT(double _volt)
{
	ps_socket.write(QString(":VOLT %1%2\r\n").arg(_volt).arg(add_str).toLatin1());
	if (!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(100);
}
bool PSModuleDevice::selfTest()
{
	ps_socket.write("*TST?\r\n");
	ps_socket.waitForBytesWritten(3000);
	Sleep(100);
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
double PSModuleDevice::PS_GET_VOLT()
{
	QString tmp_str = add_str;
	if (add_str != "")
		tmp_str.remove(0,1);
	ps_socket.write(QString("MEAS:SCAL:VOLT?%1\r\n").arg(add_str).toLatin1());
	if(!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
	if(!ps_socket.waitForReadyRead(3000))
		throw PS_Err(QString("Ошибка приема данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	return QString(ps_socket.readAll()).toDouble();
}

double PSModuleDevice::PS_GET_CURR()
{
	QString tmp_str = add_str;
	if (add_str != "")
		tmp_str.remove(0,1);
	ps_socket.write(QString("MEAS:SCAL:CURR?%1\r\n").arg(add_str).toLatin1());
	if(!ps_socket.waitForBytesWritten(3000))
		throw PS_Err(QString("Ошибка передачи данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	Sleep(500);
	if(!ps_socket.waitForReadyRead(3000))
		throw PS_Err(QString("Ошибка приема данных %1 %2").arg(ps_socket.error()).arg(ps_socket.errorString()).toLocal8Bit(), 1);
	return QString(ps_socket.readAll()).toDouble();
}

PSModule::PSModule()
{
#ifdef SECOND_SERVER
	try
	{
		AddDevice<SorensenDevice>("ИП Sorensen XTR 40-21", "");
	}
	catch(std::exception& err)
	{
		SErrorLog::Instance().writeln(err.what());
	}
	try
	{
		AddDevice<AgilentDevice>("ИП Agilent N6700", ", (@2)");
	}
	catch(std::exception& err)
	{
		SErrorLog::Instance().writeln(err.what());
	}
#endif
}

bool PSModule::selfTest(const QString& device)
{
	try
	{
		switchDevice(device);
		bool res = (**this)->selfTest();
		err_msg = QString("%1 протестирован успешно").arg(device);
		return true;
	}
	catch (std::exception& err)
	{
		err_msg = err.what();
		return false;
	}
}

SorensenDevice::SorensenDevice(char* _addr) : PSModuleDevice(_addr, ps_addr, ps_port)
{
	int a = getSocket()->write("*ADR 1\r\n");
	getSocket()->waitForBytesWritten(3000);
}
AgilentDevice::AgilentDevice(char* _addr) : PSModuleDevice(_addr, ag_addr, ag_port)
{
}
