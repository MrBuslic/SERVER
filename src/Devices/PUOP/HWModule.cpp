#include "HWModule.h"

SCPIObject::SCPIObject(QString params) : append_channel(true), connected(0)
{
	QStringList tmp_addr_list = params.split(":");
	scpi_addr = tmp_addr_list.at(0);
	scpi_port = tmp_addr_list.at(1).toInt();
	add_str = "";
	if (tmp_addr_list.at(2)!="")
		add_str = QString(", (@%1)").arg(tmp_addr_list.at(2));

	scpi_socket.connectToHost(scpi_addr, scpi_port);
	if (!scpi_socket.waitForConnected(5000))
		//SRPCSignalClass::Instance().toLog(QString("источник питания: ошибка соединения %1").arg(scpi_socket.error()).toUtf8());
		connected = -1;
	else
		connected = 1;

}

///Конструктор класса HWDevice по умолчанию
HWDevice::HWDevice() : tested(false), addr("") {}

///Отправка команды с ответом
QString SCPIDevice::queryCommand(QString command)
{
	QMutexLocker lock(&ps_mutex);
	QString tmp_str;
	emit queryCommandSignal(command, &tmp_str);
	return tmp_str;
}

///Отправка команды
void SCPIDevice::sendCommand(QString command)
{
	QMutexLocker lock(&ps_mutex);
	emit sendCommandSignal(command);
}

///Отправка команды с ответом
void SCPIObject::queryCommandSlot(QString command, QString* result)
{
	if (scpi_socket.bytesAvailable() != 0)
		scpi_socket.readAll();

	QString tmp_str;
	if (append_channel && !command.startsWith("*"))
	{
		tmp_str = add_str;
		if (!add_str.isEmpty() && (!command.contains(" ")))
			tmp_str.remove(0, 1);
	}

	QString tmp_command = command + tmp_str + "\r\n";
	scpi_socket.write(tmp_command.toLocal8Bit());
	if (!scpi_socket.waitForBytesWritten(3000))
		throw std::exception(QString("Ошибка передачи данных %1 %2").\
		arg(scpi_socket.error()).arg(scpi_socket.errorString()).toLocal8Bit());
	//Sleep(200);
	if (!scpi_socket.waitForReadyRead(3000))
		throw std::exception(QString("Ошибка приема данных %1 %2").\
		arg(scpi_socket.error()).arg(scpi_socket.errorString()).toLocal8Bit());
	QString tmp_ret_str = scpi_socket.readAll();
	double tmp_double = tmp_ret_str.toDouble();
	*result = tmp_ret_str;

}
///Отправка команды
void SCPIObject::sendCommandSlot(QString command)
{
	QString tmp_str;
	if (append_channel && !command.startsWith("*"))
	{
		tmp_str = add_str;
		if (!add_str.isEmpty() && (!command.contains(" ")))
			tmp_str.remove(0, 1);
	}
	scpi_socket.write((command + tmp_str + "\r\n").toLatin1());
	if (!scpi_socket.waitForBytesWritten(3000))
		throw std::exception(QString("Ошибка передачи данных %1 %2").\
		arg(scpi_socket.error()).arg(scpi_socket.errorString()).toLocal8Bit());
	Sleep(100);
}

void SCPIDevice::run()
{
	obj = new SCPIObject(get_rsrc_addr());
	connect(this, &SCPIDevice::sendCommandSignal, obj, &SCPIObject::sendCommandSlot, Qt::BlockingQueuedConnection);
	connect(this, &SCPIDevice::queryCommandSignal, obj, &SCPIObject::queryCommandSlot, Qt::BlockingQueuedConnection);
	exec();
}

bool SCPIDevice::wait_connected()
{
	while (!obj || (obj->connected == 0))
		Sleep(100);
	if (obj->connected == 1)
		return true;
	else
		return false;
}

///Отправка команды с ответом
QString COMDevice::queryCommand(QString command)
{
	QMutexLocker lock(&ps_mutex);
	QString tmp_str;
	emit queryCommandSignal(command, &tmp_str);
	return tmp_str;
}

///Отправка команды
void COMDevice::sendCommand(QString command)
{
	QMutexLocker lock(&ps_mutex);
	emit sendCommandSignal(command);
}

void COMDevice::run()
{
	com_port = new COMObject(get_rsrc_addr());
	connect(this, &COMDevice::sendCommandSignal, com_port, &COMObject::sendCommandSlot, Qt::BlockingQueuedConnection);
	connect(this, &COMDevice::queryCommandSignal, com_port, &COMObject::queryCommandSlot, Qt::BlockingQueuedConnection);
	exec();
}

COMObject::COMObject(QString params)
{
	QStringList tmp_addr_list = params.split(":");
	port_name = tmp_addr_list.at(0);
	baud_rate = tmp_addr_list.at(1).toInt();
	parity = tmp_addr_list.at(2).toInt();
	data_bits = tmp_addr_list.at(3).toInt();
	stop_bits = tmp_addr_list.at(4).toInt();
	flow_control = tmp_addr_list.at(5).toInt();
	device_name = tmp_addr_list.at(6);
	sPort = new QSerialPort(0);
	search_com_port();
}

///Отправка команды с ответом
void COMObject::queryCommandSlot(QString command, QString* result)
{
	if (sPort->waitForReadyRead(1000))
		throw std::exception(QString("Ошибка превышения времени ожидания источника").toLocal8Bit());
	ensure_connection();
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw std::exception(QString("Ошибка передачи команды").toLocal8Bit());
	sPort->waitForReadyRead(1500);
	if (!sPort->bytesAvailable() > 0)
		throw std::exception(QString("Нет доступных данных для чтения").toLocal8Bit());
	QByteArray tmp_data = sPort->readAll();
	*result = tmp_data.data();
}
///Отправка команды
void COMObject::sendCommandSlot(QString command)
{
	if (sPort->waitForReadyRead(1000))
		throw std::exception(QString("Ошибка превышения времени ожидания источника").toLocal8Bit());
	ensure_connection();
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		throw std::exception(QString("Ошибка передачи команды").toLocal8Bit());
	Sleep(100); //just for fun. Может быть, можно убрать 
}

void  COMObject::connect_com_port()
{

	if (!sPort->setBaudRate(QSerialPort::BaudRate(baud_rate)))
		throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setParity(QSerialPort::Parity(parity)))
		throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setDataBits(QSerialPort::DataBits(data_bits)))
		throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setStopBits(QSerialPort::StopBits(stop_bits)))
		throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setFlowControl(QSerialPort::FlowControl(flow_control)))
		throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->open(QIODevice::ReadWrite))
		throw std::exception(QString("Ошибка открытия порта").toLocal8Bit());
}

void COMObject::ensure_connection()
{
	sPort->clear();
	if (!sPort->isOpen())
		connect_com_port();
}

void COMObject::search_com_port()
{
	bool success = false;
	int port_number = 1;
	QString tmp_port_name = port_name;
	while (!success){
		sPort->setPortName(tmp_port_name);
		sPort->setBaudRate(QSerialPort::BaudRate(baud_rate));
		sPort->setParity(QSerialPort::Parity(parity));
		sPort->setDataBits(QSerialPort::DataBits(data_bits));
		sPort->setStopBits(QSerialPort::StopBits(stop_bits));
		sPort->setFlowControl(QSerialPort::FlowControl(flow_control));
		if (sPort->open(QIODevice::ReadWrite)){
			sPort->waitForReadyRead(1000);
			ensure_connection();
			QString command = QString("*IDN?\r\n");
			err = sPort->write(command.toLatin1());
			sPort->waitForBytesWritten(1000);
			sPort->waitForReadyRead(1500);
			QByteArray data = sPort->readAll();
			QString str_data = data;
			if (str_data.contains(device_name)){
				success = true;
				port_name = tmp_port_name;
			}
			else{
				sPort->close();
				tmp_port_name = "COM" + QString::number(port_number);
				port_number++;
			}
		}
		else{
			if (port_number > 15){
				search_finished = true;
				throw std::exception(QString("Ошибка открытия порта. Не удалось найти устройство.").toLocal8Bit());
			}
			tmp_port_name = "COM" + QString::number(port_number);
			port_number++;
		}
	}
	search_finished = true;
}