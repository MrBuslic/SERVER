#include "HWModule.h"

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
void SCPIDevice::queryCommandSlot(QString command, QString* result)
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
void SCPIDevice::sendCommandSlot(QString command)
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
	scpi_socket.connectToHost(scpi_addr, scpi_port);
	connect(this, &SCPIDevice::sendCommandSignal, this, &SCPIDevice::sendCommandSlot, Qt::BlockingQueuedConnection);
	connect(this, &SCPIDevice::queryCommandSignal, this, &SCPIDevice::queryCommandSlot, Qt::BlockingQueuedConnection);
	if (!scpi_socket.waitForConnected(5000))
		SRPCSignalClass::Instance().toLog(QString("источник питания: ошибка соединения %1").arg(scpi_socket.error()).toUtf8());

}