#include "HWModule.h"

SCPIObject::SCPIObject(QString params) : append_channel(true), connected(0)
{
	QStringList tmp_addr_list = params.split(":");
	scpi_addr = tmp_addr_list.at(0);
	scpi_port = tmp_addr_list.at(1).toInt();
	add_str = "";
	if (tmp_addr_list.at(2)!="")
		add_str = QString(", (@%1)").arg(tmp_addr_list.at(2));
	scpi_socket.setSocketOption(QAbstractSocket::KeepAliveOption, 1);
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
	bool tmp_flag;
	QString err_str;
	emit queryCommandSignal(command, &tmp_str, &tmp_flag, &err_str);
	if (!tmp_flag)
	{
		throw std::exception(QString("Ошибка выдачи команды \"%1\": %2").arg(command).arg(err_str).toLocal8Bit());
	}
	return tmp_str;
}

///Отправка команды
void SCPIDevice::sendCommand(QString command)
{
	QMutexLocker lock(&ps_mutex);
	bool tmp_flag;
	QString err_str;
	emit sendCommandSignal(command, &tmp_flag, &err_str);
	if (!tmp_flag)
	{
		throw std::exception(QString("Ошибка выдачи команды \"%1\": %2").arg(command).arg(err_str).toLocal8Bit());
	}

}

///Отправка команды с ответом
void SCPIObject::queryCommandSlot(QString command, QString* result, bool* flag, QString* err_str)
{
	try
	{
		if (scpi_socket.state() != QAbstractSocket::ConnectedState)
		{
			scpi_socket.connectToHost(scpi_addr, scpi_port);
			if (!scpi_socket.waitForConnected(5000))
				throw std::exception(QString("Ошибка открытия сокета %1 %2").\
					arg(scpi_socket.error()).arg(scpi_socket.errorString()).toLocal8Bit());
		}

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
		if (!scpi_socket.waitForReadyRead(3000) || !scpi_socket.bytesAvailable())
			throw std::exception(QString("Ошибка приема данных %1 %2").\
				arg(scpi_socket.error()).arg(scpi_socket.errorString()).toLocal8Bit());
		QString tmp_ret_str = scpi_socket.readAll();
		double tmp_double = tmp_ret_str.toDouble();
		*result = tmp_ret_str;
		if (flag)
		{
			*flag = true;
		}
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what());
		if (flag)
		{
			*flag = false;
		}
		if (err_str)
		{
			*err_str = err.what();
		}
	}
}
///Отправка команды
void SCPIObject::sendCommandSlot(QString command, bool* flag, QString* err_str)
{
	try
	{
		if (scpi_socket.state() != QAbstractSocket::ConnectedState)
		{
			scpi_socket.connectToHost(scpi_addr, scpi_port);
			if (!scpi_socket.waitForConnected(5000))
				throw std::exception(QString("Ошибка открытия сокета %1 %2").\
					arg(scpi_socket.error()).arg(scpi_socket.errorString()).toLocal8Bit());
		}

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
		if (flag)
		{
			*flag = true;
		}
	}
	catch (std::exception& err)
	{
		SSignalClass::Instance().toLog(err.what());
		if (flag)
		{
			*flag = false;
		}
		if (err_str)
		{
			*err_str = err.what();
		}
	}
}

void SCPIDevice::run()
{
	obj = new SCPIObject(get_rsrc_addr());
	if (obj->connected == 1)
	{
		connect(this, &SCPIDevice::sendCommandSignal, obj, &SCPIObject::sendCommandSlot, Qt::BlockingQueuedConnection);
		connect(this, &SCPIDevice::queryCommandSignal, obj, &SCPIObject::queryCommandSlot, Qt::BlockingQueuedConnection);
		exec();
	}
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