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

PSModuleDevice::PSModuleDevice(char * _adr_str) : SCPIDevice(_adr_str)
{
	init();
}

void PSModuleDevice::init()
{
	start();
	if (!wait_connected())
		throw PS_Err(QString("Источник питания %1: ошибка соединения").arg(get_rsrc_addr()).toUtf8(), 1);
	//SErrorLog::Instance().writeln(QString("%1:%2").arg(addr).arg(port));
	//ps_socket.connectToHost(addr,port);
	//if (!ps_socket.waitForConnected(5000))
	//	throw PS_Err(QString("источник питания: ошибка соединения %1").\
	//	arg(ps_socket.error()).toUtf8(), ps_socket.error());
}
void PSModuleDevice::deinit()
{
}


void PSModuleDevice::PS_SLEW(double _slew)
{
	sendCommand(QString(":VOLT:SLEW %1").arg(_slew));
}

void PSModuleDevice::PS_SENSE(bool _sense)
{
	sendCommand(QString("SENS:FUNC:VOLT %1").arg(_sense ? "ON" : "OFF"));
}


void PSModuleDevice::PS_ON()
{
	sendCommand(QString("OUTP ON"));
}

void PSModuleDevice::PS_OFF()
{
	sendCommand(QString("ABOR:TRAN"));
	sendCommand(QString("OUTP OFF"));
}

void PSModuleDevice::PS_SET_VOLT(double _volt)
{
	sendCommand(QString(":VOLT %1").arg(_volt));
}

void PSModuleDevice::PS_SET_CURR(double _curr)
{
	sendCommand(QString(":CURR %1").arg(_curr).toLatin1());
}

bool PSModuleDevice::selfTest()
{
	QString tmp = queryCommand("*TST?");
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
	return queryCommand(QString("MEAS:VOLT?")).toDouble();
}

double PSModuleDevice::PS_GET_CURR()
{
	return queryCommand(QString("MEAS:CURR?")).toDouble();
}

void PSModuleDevice::PS_SET_POMEH(double _volt, double topstar, int freq)
{
	sendCommand(QString("OUTP OFF"));
	sendCommand(QString("ARB:FUNC:TYPE VOLT"));
	sendCommand(QString("ARB:FUNC:SHAP PULS"));
	sendCommand(QString("ARB:CURR:PULS:STAR 2"));
	sendCommand(QString("ARB:VOLT:PULS:STAR %1").arg(_volt - topstar));
	sendCommand(QString("ARB:CURR:PULS:TOP 2"));
	sendCommand(QString("ARB:VOLT:PULS:TOP %1").arg(_volt + topstar));
	sendCommand(QString("ARB:CURR:PULS:STAR:TIM %1").arg(0.25/freq));
	sendCommand(QString("ARB:VOLT:PULS:STAR:TIM %1").arg(0.25 / freq));
	sendCommand(QString("ARB:CURR:PULS:TOP:TIM %1").arg(0.5 / freq));
	sendCommand(QString("ARB:VOLT:PULS:TOP:TIM %1").arg(0.5 / freq));
	sendCommand(QString("ARB:CURR:PULS:END:TIM %1").arg(0.25 / freq));
	sendCommand(QString("ARB:VOLT:PULS:END:TIM %1").arg(0.25 / freq));

	sendCommand(QString("ARB:COUN INF"));
	sendCommand(QString("VOLT:MODE ARB"));
	{
		auto disabler = GetChanSuffixDisabler();
		sendCommand(QString("TRIG:ARB:SOUR BUS"));
	}
	sendCommand(QString("OUTP ON"));
	sendCommand(QString("INIT:TRAN"));
	sendCommand(QString("*TRG"));
}

void PSModuleDevice::PS_OFF_POMEH()
{
	sendCommand(QString("ABOR:TRAN"));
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
		AddDevice<SorensenDevice>("ИП Sorensen XTR 40-21", QString("%1:%2:").arg(ps_addr).arg(ps_port).toLocal8Bit().data());
#else 
#ifdef	BKOI2_SERVER
		ag_addr = config.GetString("ps_addr", "192.168.1.104");
		ag_port = config.GetInt("ps_port", 5025);
		AddDevice<AgilentDevice>("ИП Agilent N6705 СЕРВИС", QString("%1:%2:%3").arg(ag_addr).arg(ag_port).arg(config.GetInt("serv_chan", 3)).toLocal8Bit().data());
		AddDevice<AgilentDevice>("ИП Agilent N6705 БКОИ", QString("%1:%2:%3").arg(ag_addr).arg(ag_port).arg(config.GetInt("bkoi_chan", 1)).toLocal8Bit().data());
#else
		ag_addr = config.GetString("ag_addr", "192.168.1.105");
		ag_port = config.GetInt("ag_port", 5025);
		AddDevice<AgilentDevice>("ИП Agilent N6700 НИ", QString("%1:%2:2").arg(ag_addr).arg(ag_port).toLocal8Bit().data());
		AddDevice<AgilentDevice>("ИП Agilent N6700 БКОИ", QString("%1:%2:1").arg(ag_addr).arg(ag_port).toLocal8Bit().data());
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
					PS_SET_CURR(12);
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
	: PSModuleDevice(_addr)
{
	sendCommand(QString("*ADR %1").arg(PSModule::ps_num));
}

AgilentDevice::AgilentDevice(char* _addr) \
	: PSModuleDevice(_addr)
{
}
