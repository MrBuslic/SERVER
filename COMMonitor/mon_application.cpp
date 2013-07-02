#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>

#include "mon_application.h"
#include <fstream>

MonAppl::MonAppl(QObject *parent) : QObject(parent), mko_monitor(SMko_Monitor::Instance())
{
	this->QObject::setObjectName("Сервер монитора для OmniBusBox");
	/*
	const QString crash_log_path = QString("%1/%2").arg(QCoreApplication::applicationDirPath()).arg("monitor_crash_logs");
	QDir crash_logs_dir(crash_log_path);
	if(!crash_logs_dir.exists())
		crash_logs_dir.mkpath(crash_log_path);
	std::fstream code_logging(QString("%1/%2_monitor_logging.log").arg(crash_log_path).arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_HH.mm.ss")).toLocal8Bit(), std::ios::out | std::ios::app);
	Trace::SetOutputStream(code_logging);
	*/
	try
	{
		connect(&mko_monitor, SIGNAL(toLog(QString)),			this, SIGNAL(toLog(QString)));
		connect(&mko_monitor, SIGNAL(toLogList(QVariantList)),	this, SIGNAL(toLogList(QVariantList)));
		connect(&mko_monitor, SIGNAL(gotSmthng(QVariantList)),	this, SLOT	(gotSmthngSlot(QVariantList)));
		connect(&mko_monitor, SIGNAL(NPKError(int, QString)),	this, SIGNAL(NPKError(int, QString)));
		connect(&mko_monitor, SIGNAL(TpoDataError(QString)),	this, SIGNAL(TpoDataError(QString)));

		if (!mko_monitor.isRunning())
			mko_monitor.start();
			
		connect(&alive_timer, SIGNAL(timeout()), this, SLOT(checkAlive()), Qt::DirectConnection);
	  alive_timer.start(5000);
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
  if (tmp == 0)
  {
    alive_timer.stop();
    delete this;
  }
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
