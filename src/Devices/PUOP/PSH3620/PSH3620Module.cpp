#include "PSH3620Module.h"
#include "Settings.h"
#include <QTime>


PSH3620ModuleDevice::PSH3620ModuleDevice(char* addr) : COMDevice(addr)
{
	init();
}

void PSH3620ModuleDevice::init()
{
	start();
	while (!com_port || !com_port->search_finished)
		Sleep(100);
	connect(com_port, &COMObject::show_error, this, &PSH3620ModuleDevice::show_error_slot, Qt::ConnectionType::BlockingQueuedConnection);
	if (com_port->port_name != "")
		SettingsManager("Cometa", "СПО РМ АТА МКПД").SetString("psh_port", com_port->port_name);
	else
		throw PSH_Err("Не удалось подключиться к источнику питания PSH-3620", 1);
}

void PSH3620ModuleDevice::deinit()
{
	//if (sPort->isOpen())
	//	sPort->close();
}

void PSH3620ModuleDevice::SetCurrent(double current)
{
	sendCommand(QString(":CHANnel1:CURRent %1\r\n").arg(current));
}

double PSH3620ModuleDevice::GetCurrent()
{
	return queryCommand(QString(":CHANnel1:CURRent?\r\n")).toDouble();
}

void PSH3620ModuleDevice::SetVoltage(double volt)
{
	sendCommand(QString(":CHANnel1:VOLTage %1\r\n").arg(volt));
}

double PSH3620ModuleDevice::GetVoltage()
{
	return queryCommand(QString(":CHANnel1:VOLTage?\r\n")).toDouble();
}

void PSH3620ModuleDevice::SetOutput(bool state)
{
	sendCommand(QString("OUTPut:STATe %1\r\n").arg(state ? 1 : 0));
}

double PSH3620ModuleDevice::IsOutput()
{
	return queryCommand(QString("OUTPut:STATe?\r\n")).toDouble();
}

double PSH3620ModuleDevice::MeasureCurrent()
{
	return queryCommand(QString(":CHANnel1:MEASure:CURRent?\r\n")).toDouble();
}

double PSH3620ModuleDevice::MeasureVoltage()
{
	return queryCommand(QString(":CHANnel1:MEASure:VOLTage?\r\n")).toDouble();
}

bool PSH3620ModuleDevice::SelfTest()
{
	double result = queryCommand(QString("*TST?\r\n")).toDouble();
	if (result != 0)
		throw PSH_Err("Самотестирование пройдено с ошибкой", 1);
	return true;
}

void PSH3620ModuleDevice::show_error_slot(QString error_message)
{
	throw PSH_Err(error_message.toLocal8Bit(), 1);
}

PSH3620Module::PSH3620Module()
{
	QString tmp_port_name = SettingsManager("Cometa", "СПО РМ АТА МКПД").GetString("psh_port", "COM3");
	int baud_rate = QSerialPort::Baud9600;
	int parity = QSerialPort::NoParity;
	int data_bits = QSerialPort::DataBits::Data8;
	int stop_bits = QSerialPort::StopBits::OneStop;
	int flow_control = QSerialPort::FlowControl::NoFlowControl;
	QString device_name = "PSH-3620A";
	AddDevice<PSH3620ModuleDevice>("PSH-3620",
		QString("%1:%2:%3:%4:%5:%6:%7").arg(tmp_port_name).arg(baud_rate).arg(parity).arg(data_bits).arg(stop_bits).arg(flow_control).arg(device_name).toLocal8Bit());
}

bool PSH3620Module::selfTest(const QString& device)
{
	try
	{
		switchDevice(device);
		bool res = (**this)->SelfTest();
		if (res)
		{
			err_msg = QString("%1 протестирован успешно").arg(device);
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