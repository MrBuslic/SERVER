#include "COMModule.h"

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
	com_port->connect_com_port();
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
	//search_com_port();
	//connect_com_port();
	//После конструктора сразу делать connect_com_port!!!!
}

///Отправка команды с ответом
void COMObject::queryCommandSlot(QString command, QString* result)
{
	if (sPort->waitForReadyRead(1000))
		//throw std::exception(QString("Ошибка превышения времени ожидания источника").toLocal8Bit());
		emit show_error(QString("Ошибка превышения времени ожидания источника").toLocal8Bit());
	ensure_connection();
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		//throw std::exception(QString("Ошибка передачи команды").toLocal8Bit());
		emit show_error(QString("Ошибка передачи команды").toLocal8Bit());
	sPort->waitForReadyRead(1500);
	if (!sPort->bytesAvailable() > 0)
		//throw std::exception(QString("Нет доступных данных для чтения").toLocal8Bit());
		emit show_error(QString("Нет доступных данных для чтения").toLocal8Bit());
	QByteArray tmp_data = sPort->readAll();
	*result = tmp_data.data();
}
///Отправка команды
void COMObject::sendCommandSlot(QString command)
{
	if (sPort->waitForReadyRead(1000))
		//throw std::exception(QString("Ошибка превышения времени ожидания источника").toLocal8Bit());
		emit show_error(QString("Ошибка превышения времени ожидания источника").toLocal8Bit());
	ensure_connection();
	err = sPort->write(command.toLatin1());
	sPort->waitForBytesWritten(1000);
	if (err == -1)
		//throw std::exception(QString("Ошибка передачи команды").toLocal8Bit());
		emit show_error(QString("Ошибка передачи команды").toLocal8Bit());
	Sleep(100); //just for fun. Может быть, можно убрать 
}

void  COMObject::connect_com_port()
{
	sPort->setPortName(port_name);
	if (!sPort->setBaudRate(QSerialPort::BaudRate(baud_rate)))
		//throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
		emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setParity(QSerialPort::Parity(parity)))
		//throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
		emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setDataBits(QSerialPort::DataBits(data_bits)))
		//throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
		emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setStopBits(QSerialPort::StopBits(stop_bits)))
		//throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
		emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->setFlowControl(QSerialPort::FlowControl(flow_control)))
		//throw std::exception(QString("Ошибка инициализации порта").toLocal8Bit());
		emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!sPort->open(QIODevice::ReadWrite) && search_finished)
		//throw std::exception(QString("Ошибка открытия порта").toLocal8Bit());
		emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
	if (!search_finished){
		sPort->waitForReadyRead(1000);
		QString command = QString("*IDN?\r\n");
		err = sPort->write(command.toLatin1());
		sPort->waitForBytesWritten(1000);
		sPort->waitForReadyRead(1500);
		QByteArray data = sPort->readAll();
		QString str_data = data;
		if (str_data.contains(device_name)){
			search_finished = true;
		}
		else{
			sPort->close();
			search_com_port();
		}
	}
}

void COMObject::ensure_connection()
{
	sPort->clear();
	if (!sPort->isOpen())
		connect_com_port();
}

void COMObject::search_com_port()
{
	QSerialPortInfo* s_port_info = new QSerialPortInfo();
	QList<QSerialPortInfo> s_ports_available = s_port_info->availablePorts();
	for (int i = 0; i < s_ports_available.size(); i++)
	{
		QString tmp_port_name = s_ports_available[i].portName();
		sPort->setPortName(tmp_port_name);
		sPort->setBaudRate(QSerialPort::BaudRate(baud_rate));
		sPort->setParity(QSerialPort::Parity(parity));
		sPort->setDataBits(QSerialPort::DataBits(data_bits));
		sPort->setStopBits(QSerialPort::StopBits(stop_bits));
		sPort->setFlowControl(QSerialPort::FlowControl(flow_control));
		if (sPort->open(QIODevice::ReadWrite)){
			sPort->waitForReadyRead(1000);
			QString command = QString("*IDN?\r\n");
			err = sPort->write(command.toLatin1());
			sPort->waitForBytesWritten(1000);
			sPort->waitForReadyRead(1500);
			QByteArray data = sPort->readAll();
			QString str_data = data;
			if (str_data.contains(device_name)){
				port_name = tmp_port_name;
				search_finished = true;
				return;
			}
			else
				sPort->close();
		}
	}
	//throw std::exception(QString("Ошибка открытия порта. Не удалось найти устройство.").toLocal8Bit());
	port_name = "";
	search_finished = true;
	emit show_error(QString("Ошибка инициализации порта").toLocal8Bit());
}