#pragma once

#pragma warning (push, 0) 

#include <winsock2.h>

#include <QMap>
#include <QList>
#include <QStringList>
#include <QVariantList>
#include <QFile>
#include <QTextStream>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include "../../COMMonitor/monitor_rpc.h"
#pragma warning (pop)

//#define s(y) S##y::Instance()

/**
*	\class ErrorLog
*	\brief Класс для логирования
*/
class ErrorLog
{
public:
	/**
	*	\brief Запись строки
	*	\param msg - текст сообщения
	*/
	void writeln(const QString& msg)
	{
		err_out << msg << "\n";
		flush();
	}
	/**
	*	\brief Запись текста
	*	\param msg - текст сообщения
	*/
	void write(const QString& msg)
	{
		err_out << msg;
	}
	///Запись буфера на диск
	void flush()
	{
		err_file.flush();
	}

	static ErrorLog& Instance()
	{
		static ErrorLog inst;
		return inst;
	}
	ErrorLog(ErrorLog const&) = delete;
	ErrorLog& operator= (ErrorLog const&) = delete;
private:
	///Конструктор класса ErrorLog
	ErrorLog() : err_file ("c:\\err_log.txt"), err_out(&err_file)
	{
		err_file.open(QIODevice::WriteOnly | QIODevice::Text);
		err_out.setCodec("UTF-8");
	}
	///Деструктор класса ErrorLog
	~ErrorLog()
	{
		err_file.close();
	}
	///Файл для записи
	QFile err_file;
	///Поток для записи
	QTextStream err_out;
};



///Класс для передачи сигналов всем подключенным клиентам
//Т. к. все клиенты создают свой экземпляр сервера, действия, вызванные одним клентом, не видны другим клиентам.
//Поэтому нужен объект, который будет общим у всех серверов, выдающий сигналы клиентам об изменении состояния устройств и сообщения в протокол и журнал
class SignalClass : public QObject, public boost::noncopyable
{
	Q_OBJECT
public:
	///Конструктор класса SignalClass
	SignalClass(){}

	static SignalClass& Instance()
	{
		static SignalClass inst;
		return inst;
	}
	SignalClass(SignalClass const&) = delete;
	SignalClass& operator= (SignalClass const&) = delete;
	std::shared_ptr<RPC_monitor_SLOT_Object> get_Monitor()
	{
		return monitor_slot_thr.get_monitor_obj();
	}
	bool Init(const QString& _addr, int _slot_port, int _signal_port)
	{
		if (!monitor_slot_thr.isRunning())
		{
			monitor_slot_thr.set_connection_params(_addr, _slot_port);
			monitor_slot_thr.start();
		}
		if (!monitor_slot_thr.wait_connected(3))
			return false;
		if (_signal_port)
		{
			if (!monitor_signal_thr.isRunning())
			{
				monitor_signal_thr.set_connection_params(_addr, _signal_port);
				monitor_signal_thr.start();
			}
			if (!monitor_signal_thr.wait_connected(3))
				return false;
		}
		return true;
	}
	QString time_stamp()
	{
		QString tmp;
		if (monitor_slot_thr.isRunning() && monitor_slot_thr.get_obj()->is_connected())
			get_Monitor()->timeStamp(tmp);
		else
			tmp = QTime::currentTime().toString("hh:mm:ss.zzz ");
		return tmp;
	}
public slots:
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(const QString& message)
	{
		emit toProtocols(time_stamp() + message);
	}

	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(const QString& message)
	{
		emit toLogs(time_stamp() + message, 2/*ClientMessage::msgDebugLogging*/);
	}
	
	/**
	 *  \brief Изменение статуса устройств
	 *
	 *  \param key - имя устройств
	 *  \param status - статус устройства
	 *  \param time - временная привязка
	 */
	void changeStatusFunc(QString key, QString status, QString time)
	{
		emit changeStatus(key, status, time);
	}

	/**
	 *
	 *  \brief Информирование клиентов о изменении списка адресов подключенных клиентов
	 *
	 *  \param addr_list - список адресов подключенных клиентов
	 */
	void client_list_update(QStringList addr_list)
	{
		emit client_list_updated(addr_list);
	}
private:
	RPC_monitor_SLOT_Thread monitor_slot_thr;
	RPC_monitor_SIGNAL_Thread monitor_signal_thr;
signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в протокол
	 *	\param message - текст сообщения
	 */
	void toProtocols(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLogs(QString message, int msgType);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение об изменении статуса устройства
	 *	\param key - имя устройства
	 *	\param status - статус
	 *  \param time - временная метка
	 */
	void changeStatus(QString key, QString status, QString time);
	/**
	 *
	 *  \brief Информирование клиентов о изменении списка адресов подключенных клиентов
	 *
	 *  \param addr_list - список адресов подключенных клиентов
	 */
	void client_list_updated(QStringList addr_list);
};
typedef SignalClass SSignalClass;