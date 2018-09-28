#pragma once

#pragma warning (push, 0) 

#include <winsock2.h>

#include <QMap>
#include <QList>
#include <QStringList>
#include <QVariantList>
#include <QFile>
#include <QTextStream>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <Visa.h>
#include "../../COMMonitor/monitor_rpc.h"
#include "../../tools/log_message.hpp"

#pragma warning (pop)

#ifdef _TEST_FACILITY_
  #define TESTABLE virtual
#else
  #define TESTABLE
#endif

#include "HWModule.h"
#include "RMinit.h"

class COMObject : public QObject
{
	Q_OBJECT
public:
	COMObject(QString params);
	///Порт для соединения
	QSerialPort* sPort;
	///Имя порта
	QString port_name;
	int baud_rate;
	int parity;
	int data_bits;
	int stop_bits;
	int flow_control;
	QString device_name;
	bool search_finished = false;
	void connect_com_port();

public slots:
	void sendCommandSlot(QString command);
	void queryCommandSlot(QString command, QString* result);

private:
	void ensure_connection();
	void search_com_port();
	int err;

signals:
	void show_error(QString error_text);
};

///Класс для COM устройств
class COMDevice : public QThread, public HWDevice
{
	Q_OBJECT
public:
	COMDevice(const char* _addr) : HWDevice(ViRsrc(_addr)), com_port(NULL)
	{

	}
	COMObject* com_port;
	///Отправка команды с ответом
	QString queryCommand(QString command);
	///Отправка команды
	void sendCommand(QString command);
	QMutex ps_mutex;

signals:
	void sendCommandSignal(QString command);
	void queryCommandSignal(QString command, QString* result);

protected:
	void run();
};