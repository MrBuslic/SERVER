#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>

#include "mon_application.h"

MonAppl::MonAppl(QObject *parent) : QObject(parent), mko_monitor(SMko_Monitor::Instance())
{
	this->QObject::setObjectName("Сервер монитора для OmniBusBox");
	try
	{
		connect(&mko_monitor, SIGNAL(toLog(QString)),			this, SIGNAL(toLog(QString)));
		connect(&mko_monitor, SIGNAL(toLogList(QVariantList)),	this, SIGNAL(toLogList(QVariantList)));
		connect(&mko_monitor, SIGNAL(gotSmthng(QVariantList)),	this, SLOT	(gotSmthngSlot(QVariantList)));
		connect(&mko_monitor, SIGNAL(NPKError(int, QString)),	this, SIGNAL(NPKError(int, QString)));
		connect(&mko_monitor, SIGNAL(TpoDataError(QString)),	this, SIGNAL(TpoDataError(QString)));

		if (!mko_monitor.isRunning())
			mko_monitor.start();
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка при создании монитора") + QString(err.what()));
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
