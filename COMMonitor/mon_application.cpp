#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>

#include "mon_application.h"

MonAppl::MonAppl(QObject *parent)
: QObject(parent)
{
	this->QObject::setObjectName("Сервер монитора для OmniBusBox");
	try {
	Mko_Monitor& mko_monitor = SMko_Monitor::Instance();
	connect(&mko_monitor, SIGNAL(toLog(QString)), this, SIGNAL(toLog(QString)));
	connect(&mko_monitor, SIGNAL(toLogList(QVariantList)), this, SIGNAL(toLogList(QVariantList)));
	connect(&mko_monitor, SIGNAL(gotSmthng(int)), this, SIGNAL(gotSmthng(int)));
	if (!mko_monitor.isRunning())
		mko_monitor.start();
	}
	catch(std::exception& err)
	{
		emit toLog(QString("Ошибка при создании монитора")+QString(err.what()));
	}

}
