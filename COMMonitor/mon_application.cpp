#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>

#include "mon_application.h"
#include <fstream>

class LogHolder
{
	std::ofstream code_logging;

	LogHolder()
	{
		//QString crash_log_path = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg("monitor_crash_logs");
		//QDir crash_logs_dir(crash_log_path);
		//QString log = QString("%1/%2_monitor_logging.log").arg(crash_log_path).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_HH.mm.ss"));
		QString log = "temp.log";
		code_logging = std::ofstream(log.toLocal8Bit());
		if (!code_logging.good())
			throw std::exception("FAIL!");
	};
public:
	static LogHolder& instance()
	{
		static LogHolder h;
		return h;
	};

	std::ofstream& stream()
	{
		return code_logging;
	}
};

MonAppl::MonAppl(QObject *parent) : QObject(parent), mko_monitor(SMko_Monitor::Instance()), client_answered(false)
{
	//MessageBox(0, L"Crab", L"Crab", 32);
	this->QObject::setObjectName("Сервер монитора для OmniBusBox");
	Trace::SetOutputStream(LogHolder::instance().stream());
	Trace::SetOutputLevel(Trace::MSG_DEBUG);
	try
	{
		mko_monitor.add_client();
		connect(&mko_monitor, SIGNAL(toLog(QString)),			this, SIGNAL(toLog(QString)));
		connect(&mko_monitor, SIGNAL(toLogList(QVariantList)),	this, SIGNAL(toLogList(QVariantList)));
		connect(&mko_monitor, SIGNAL(NPKError(int, QString)),	this, SIGNAL(NPKError(int, QString)));
		connect(&mko_monitor, SIGNAL(TpoDataError(QString)),	this, SIGNAL(TpoDataError(QString)));
		connect(&mko_monitor, SIGNAL(checkAliveSignal()),	this, SLOT(checkAlive()));
		connect(&mko_monitor, SIGNAL(KSFound(int, QVariantList)),	this, SIGNAL(KSFound(int, QVariantList)));

		if (!mko_monitor.isRunning())
			mko_monitor.start();
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка при создании монитора") + QString(err.what()));
	}

}

void MonAppl::checkAlive()
{
  int tmp = 0;
  emit keepClientAlive(tmp);
  if ( (!client_answered) && (tmp!=0))
	  client_answered = true;
  if (client_answered && (tmp == 0))
    delete this;
}

void MonAppl::addOKsWatch(QVariantList oks)
{
	try
	{
		//добавить обработчики
		mko_monitor.addOKsWatchers(oks);
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка установки НПК ОК: %s").arg(err.what()));
	}
}

void MonAppl::resetOKsWatch()
{
	try
	{
		mko_monitor.resetOKsWatchers();
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка снятия с НПК ОК: %s").arg(err.what()));
	}
}

void MonAppl::addTPOWatcher()
{
	try
	{
		//добавить обработчики
		mko_monitor.addTPOWatcher();
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка установки наблюдения за сообщениями ТПО: %s").arg(err.what()));
	}
}

void MonAppl::resetTPOWatcher()
{
	try
	{
		mko_monitor.resetTPOWatcher();
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка снятия наблюдения за сообщениями ТПО: %s").arg(err.what()));
	}
}
