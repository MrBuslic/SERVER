#include "PSH3620Module.h"
#include "Settings.h"
#include <QTime>


PSH3620ModuleDevice::PSH3620ModuleDevice(char* addr)
{
	sPort = new QSerialPort(0);
	//sPort->setPortName(addr);
	port_name = addr;
	search_com_port();
	//init();
}

void PSH3620ModuleDevice::init()
{
	if (!sPort->setBaudRate(QSerialPort::Baud9600))
		throw PSH_Err("Ошибка инициализации порта", 1);
	if (!sPort->setParity(QSerialPort::NoParity))
		throw PSH_Err("Ошибка инициализации порта", 1);
	if (!sPort->setDataBits(QSerialPort::DataBits::Data8))
		throw PSH_Err("Ошибка инициализации порта", 1);
	if (!sPort->setStopBits(QSerialPort::StopBits::OneStop))
		throw PSH_Err("Ошибка инициализации порта", 1);
	if (!sPort->setFlowControl(QSerialPort::FlowControl::NoFlowControl))
		throw PSH_Err("Ошибка инициализации порта", 1);
	if (!sPort->open(QIODevice::ReadWrite))
		throw PSH_Err("Ошибка открытия порта", 1);
}

void PSH3620ModuleDevice::search_com_port()
{
	bool success = false;
	int port_number = 1;
	while (!success){
		sPort->setPortName(port_name);
		sPort->setBaudRate(QSerialPort::Baud9600);
		sPort->setParity(QSerialPort::NoParity);
		sPort->setDataBits(QSerialPort::DataBits::Data8);
		sPort->setStopBits(QSerialPort::StopBits::OneStop);
		sPort->setFlowControl(QSerialPort::FlowControl::NoFlowControl);
		if (sPort->open(QIODevice::ReadWrite)){
			sPort->waitForReadyRead(1000);
			EnsureConnection();
			QString command = QString("*IDN?\r\n");
			err = sPort->write(command.toLatin1());
			sPort->waitForBytesWritten(1000);
			sPort->waitForReadyRead(1500);
			QByteArray data = sPort->readAll();
			QString str_data = data;
			if (str_data.contains("PSH-3620A")){//сюда вписать идн источника.
				success = true;
				SettingsManager("Cometa", "СПО РМ АТА МКПД").SetString("psh_port", port_name);
			}
		}
		else{
			if (port_number > 10){
				throw PSH_Err("Ошибка открытия порта. Не удалось найти источник питания.", 1);
			}
			port_name = "COM" + QString::number(port_number);
			port_number++;
		}
	}
}

void PSH3620ModuleDevice::deinit()
{
	if (sPort->isOpen())
		sPort->close();
}

void PSH3620ModuleDevice::EnsureConnection()
{
	sPort->clear();
	if (!sPort->isOpen())
		init();
}

double PSH3620ModuleDevice::ReadData()
{
	sPort->waitForReadyRead(1500);
	if (!sPort->bytesAvailable() > 0)
		throw PSH_Err("Нет доступных данных для чтения", 1);
	QByteArray data = sPort->readAll();
	QString str_data = data;
	double result = str_data.toDouble();
	return result;
}

void PSH3620ModuleDevice::SetCurrent(double current)
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString(":CHANnel1:CURRent %1\r\n").arg(current);
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка установки силы тока", 1);
}

double PSH3620ModuleDevice::GetCurrent()
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString(":CHANnel1:CURRent?\r\n");
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка определения силы тока", 1);
	double result = ReadData();
	return result;
}

void PSH3620ModuleDevice::SetVoltage(double volt)
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString(":CHANnel1:VOLTage %1\r\n").arg(volt);
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка установки напряжения", 1);
}

double PSH3620ModuleDevice::GetVoltage()
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString(":CHANnel1:VOLTage?\r\n");
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка определения напряжения", 1);
	double result = ReadData();
	return result;
}

void PSH3620ModuleDevice::SetOutput(bool state)
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString("OUTPut:STATe %1\r\n").arg(state ? 1 : 0);
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка включения источника", 1);
}

double PSH3620ModuleDevice::IsOutput()
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString("OUTPut:STATe?\r\n");
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка определения доступности источника", 1);
	double result = ReadData();
	return result;
}

double PSH3620ModuleDevice::MeasureCurrent()
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString(":CHANnel1:MEASure:CURRent?\r\n");
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка измерения силы тока", 1);
	double result = ReadData();
	return result;
}

double PSH3620ModuleDevice::MeasureVoltage()
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString(":CHANnel1:MEASure:VOLTage?\r\n");
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка измерения напряжения", 1);
	double result = ReadData();
	return result;
}

bool PSH3620ModuleDevice::SelfTest()
{
	QMutexLocker lock(&sp_mut);
	if (sPort->waitForReadyRead(1000))
		throw PSH_Err("Ошибка превышения времени ожидания источника", 1);
	EnsureConnection();
	QString command = QString("*TST?\r\n");
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw PSH_Err("Ошибка отправки команды самотестирования", 1);
	double result = ReadData();
	if (result != 0)
		throw PSH_Err("Самотестирование пройдено с ошибкой", 1);
	return true;
}

PSH3620Module::PSH3620Module()
{
	AddDevice<PSH3620ModuleDevice>("PSH-3620",
		SettingsManager("Cometa", "СПО РМ АТА МКПД").GetString("psh_port", "COM3").toLocal8Bit());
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