#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>
#include "monitor_socket_rpc.h"
#include "mon_application.h"
#include <fstream>

MonAppl::MonAppl(QObject *parent) : QObject(parent), client_answered(false),
	file_prof(QString("c:/%1_monitor_call_profiler.txt")
		.arg(QDateTime::currentDateTime().toString("yyyy.MM.dd_hh.mm.ss")))
{
	//MessageBox(0, L"Crab", L"Crab", 32);
	this->QObject::setObjectName("Сервер монитора для OmniBusBox");
	try
	{
		mko_monitor = &SMko_Monitor::Instance();

	}
	catch(const std::exception& err)
	{
		err_descr = QString("Ошибка при запуске монитора: ") + QString(err.what());
		SRPCSignalClass::Instance().toLog(QString("Ошибка при запуске монитора: ") + QString(err.what()));
	}

	try
	{
		QThread::currentThread()->setObjectName("main_thread");
		mko_monitor = &SMko_Monitor::Instance();
		mko_monitor->add_client();

		connect(mko_monitor, SIGNAL(toLogList(QVariantList)),
			this, SIGNAL(toLogList(QVariantList)), Qt::DirectConnection);
		connect(mko_monitor, SIGNAL(toProtocolList(QVariantList)),
			this, SIGNAL(toProtocolList(QVariantList)));
		connect(mko_monitor, SIGNAL(NPKError(int, QString)),
			this, SIGNAL(NPKError(int, QString)));
		connect(mko_monitor, SIGNAL(TpoDataError(QString)),
			this, SIGNAL(TpoDataError(QString)));
		connect(mko_monitor, SIGNAL(checkAliveSignal()),
			this, SLOT(checkAlive()));
		connect(mko_monitor, SIGNAL(KSFound(int, int, QVariantList, int)),
			this, SIGNAL(KSFound(int, int, QVariantList, int)), Qt::DirectConnection);
		connect(mko_monitor, SIGNAL(tmChanged(QVariantList)),
			this, SIGNAL(tmChanged(QVariantList)), Qt::DirectConnection);

		connect(mko_monitor, SIGNAL(OnboardTimeTick(int, QDateTime)),
			this, SIGNAL(OnboardTimeTick(int, QDateTime)), Qt::DirectConnection);

		connect(mko_monitor, SIGNAL(newPUPS(int)),
			this, SIGNAL(newPUPS(int)), Qt::DirectConnection);

		connect(mko_monitor, SIGNAL(newBAOData(QString, int)),
			this, SIGNAL(newBAOData(QString, int)), Qt::DirectConnection);

		QSettings sett("Cometa", "СПО МКПА МЦА");
		QString ip_str = sett.value("IP_mon", "").toString();
		int slot_port = sett.value("Slot_mon", 20007).toInt();
		int signal_port = sett.value("Signal_mon", 20008).toInt();

		monitor_Socket_RPC_SLOT_Server_Thread* rpc_slot_srv = new monitor_Socket_RPC_SLOT_Server_Thread;
		rpc_slot_srv->set_app(this);
		rpc_slot_srv->set_params(ip_str, slot_port);
		rpc_slot_srv->start();
		monitor_Socket_RPC_SIGNAL_Thread* rpc_signal_srv = new monitor_Socket_RPC_SIGNAL_Thread;
		rpc_signal_srv->set_app(this);
		rpc_signal_srv->set_params(ip_str, signal_port);
		rpc_signal_srv->start();
		QCoreApplication::processEvents();

		if (!mko_monitor->isRunning())
			mko_monitor->start();
	}
	catch(const std::exception& err)
	{
		err_descr = QString("Ошибка при запуске монитора: ") + QString(err.what());
		SRPCSignalClass::Instance().toLog(QString("Ошибка при запуске монитора: ") + QString(err.what()));
	}
}

MonAppl::~MonAppl()
{
	//SMko_Monitor::Instance().end_thread();
	SMko_Monitor::Instance().remove_client();
	disconnect(&SMko_Monitor::Instance(), SIGNAL(toLogList(QVariantList)),
		this, SIGNAL(toLogList(QVariantList)));
	disconnect(&SMko_Monitor::Instance(), SIGNAL(toProtocolList(QVariantList)),
		this, SIGNAL(toProtocolList(QVariantList)));
	disconnect(&SMko_Monitor::Instance(), SIGNAL(NPKError(int, QString)),
		this, SIGNAL(NPKError(int, QString)));
	disconnect(&SMko_Monitor::Instance(), SIGNAL(TpoDataError(QString)),
		this, SIGNAL(TpoDataError(QString)));	
	disconnect(&SMko_Monitor::Instance(), SIGNAL(checkAliveSignal()),
		this, SLOT(checkAlive()));
	disconnect(&SMko_Monitor::Instance(), SIGNAL(KSFound(int, int, QVariantList, int)),
		this, SIGNAL(KSFound(int, int, QVariantList, int)));

	disconnect(&SMko_Monitor::Instance(), SIGNAL(OnboardTimeTick(int, QDateTime)),
		this, SIGNAL(OnboardTimeTick(int, QDateTime)));
}

void MonAppl::checkAlive()
{
	//CallProfiler pf_timer(&file_prof, "checkAlive", 2000);
	//int tmp = 0;
	//emit keepClientAlive(tmp);
	//if ( (!client_answered) && (tmp != 0))
	//	client_answered = true;
	//if (client_answered && (tmp == 0))
	//	delete this;
}

void MonAppl::reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove)
{
	CallProfiler pf_timer(&file_prof, "reconfigOKsWatcher", 2000);
	try
	{
		mko_monitor->reconfigOKsWatcher(oksToAdd, oksToRemove);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() 
			<< QString("Ошибка установки НПК ОК: %1").arg(err.what()));
	}
}

void MonAppl::clear_awaited_ks( int KS )
{
	CallProfiler pf_timer(&file_prof, "clear_awaited_ks", 2000);
	QMutexLocker lock(&(mko_monitor->awaited_map_mutex));
	if (KS == 0)
	{
		mko_monitor->awaited_msgs.clear();
	}
	else
	{
		mko_monitor->awaited_msgs.remove(KS);
	}
}

void MonAppl::set_awaited_ks( int KS )
{
	CallProfiler pf_timer(&file_prof, "set_awaited_ks", 2000);
	QMutexLocker lock(&(mko_monitor->awaited_map_mutex));
	mko_monitor->awaited_msgs << KS;
}

void MonAppl::set_spobu_timer_active( bool flag )
{
	CallProfiler pf_timer(&file_prof, "set_spobu_timer_active", 2000);
	mko_monitor->setOnboardTimeTicking(flag);
	emit BvStateChanged(flag ? 1 : 0);
}

void MonAppl::onboardTimeBW( QVariant& time)
{
	CallProfiler pf_timer(&file_prof, "onboardTimeBW", 2000);
	time = mko_monitor->onboardTimeStamp();
}

void MonAppl::onboardTimeUTC( QVariant& utcTime )
{
	CallProfiler pf_timer(&file_prof, "onboardTimeUTC", 2000);
	QDateTime tmp;
	mko_monitor->onboardTimeStamp(&tmp);
	utcTime = tmp;
}

double MonAppl::getTBV()
{
	CallProfiler pf_timer(&file_prof, "getTBV", 2000);
	return mko_monitor->onboardTimeStamp();
}

QDateTime MonAppl::getUTC()
{
	CallProfiler pf_timer(&file_prof, "getUTC", 2000);
	QDateTime tmp;
	mko_monitor->onboardTimeStamp(&tmp);
	return tmp;
}

void MonAppl::timeStamp( QString& tim_str )
{
	CallProfiler pf_timer(&file_prof, "timeStamp", 3500);
	tim_str = mko_monitor->timeStamp();
}

void MonAppl::configMCANPK( const QVariantList& cmdToAdd, const QVariantList& cmdToRemove, 
	bool& result )
{
	CallProfiler pf_timer(&file_prof, "configMCANPK", 2000);
	result = mko_monitor->configMCANPK(cmdToAdd, cmdToRemove);
}

void MonAppl::reconfigMCAOkNPK( const QVariantList& oksToAdd, const QVariantList& oksToRemove,
	bool& result )
{
	CallProfiler pf_timer(&file_prof, "reconfigMCAOkNPK", 2000);
	result = mko_monitor->configMCAOkNPK(oksToAdd, oksToRemove);
}

void MonAppl::setupMkoXChgWatch( int _line, int _addr, int _saddr, double _timeStart, double _timeEnd, 
	double _waitTime, const QVariantList& _dataWords, bool _rxFlag, int _swd, int& xchgId )
{
	CallProfiler pf_timer(&file_prof, "setupMkoXChgWatch", 2000);
	xchgId = mko_monitor->setupMkoXChgWatch(_line, _addr, _saddr, _timeStart, 
		_timeEnd, _waitTime, _dataWords, _rxFlag, _swd);
}

void MonAppl::terminateMkoXChgWatch( int xchgId, bool& success, int& outState )
{
	CallProfiler pf_timer(&file_prof, "terminateMkoXChgWatch", 2000);
	XChgMon::XChgState state;
	success = mko_monitor->terminateMkoXChgWatch(xchgId, &state);
	outState = static_cast<int>(state);
}

void MonAppl::getXChgState( int id, int& state )
{
	CallProfiler pf_timer(&file_prof, "getXChgState", 2000);
	state = mko_monitor->getXChgState(id);
}

void MonAppl::getMkoXChgMatchedMessages(int xchgId, bool& success, QVariantList& result)
{
	CallProfiler pf_timer(&file_prof, "getMkoXChgMatchedMessages", 2000);


	success = mko_monitor->getMkoXChgMessages(xchgId, result);
}
	

void MonAppl::setupOKsWatcher(bool activeFlag)
{
	CallProfiler pf_timer(&file_prof, "setupOKsWatcher", 2000);
	try
	{
		mko_monitor->setupOKsWatcher(activeFlag);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка снятия с НПК ОК: %1").arg(err.what()));
	}
}

void MonAppl::setupTPOWatcher(bool activeFlag)
{
	CallProfiler pf_timer(&file_prof, "setupTPOWatcher", 2000);
	try
	{
		mko_monitor->setupTPOWatcher(activeFlag);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка установки наблюдения за сообщениями ТПО: %1").arg(err.what()));
	}
}

void MonAppl::getMArray_MBK04( QVariantList& outValues, const int arrayID, const double timeAt )
{
	CallProfiler pf_timer(&file_prof, "getMArray_MBK04", 2000);
	try
	{
		outValues = mko_monitor->getMArray_MBK04(arrayID, timeAt);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка getMArray_MBK04: %1").arg(err.what()));
	}
}

void MonAppl::getMArray_MBK04_Full(QVariantList& outValues, const int arrayID, const double timeAt)
{
	CallProfiler pf_timer(&file_prof, "getMArray_MBK04_Full", 2000);
	try
	{
		outValues = mko_monitor->getMArray_MBK04_Full(arrayID, timeAt);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка getMArray_MBK04: %1").arg(err.what()));
	}
}

void MonAppl::getMArray_MKO( QVariantList& outValues, const int arrayID, const double timeAt )
{
	CallProfiler pf_timer(&file_prof, "getMArray_MKO", 2000);
	try
	{
		outValues = mko_monitor->getMArray_MKO(arrayID, timeAt);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка getMArray_MKO: %1").arg(err.what()));
	}
}

void MonAppl::getOKs_MKO( QVariantList& outValues, const QVariantList& okIDs, const double timeAt )
{
	CallProfiler pf_timer(&file_prof, "getOKs_MKO", 2000);
	try
	{
		outValues = mko_monitor->getOKs_MKO(okIDs, timeAt);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка getOKs_MKO: %1").arg(err.what()));
	}
}

void MonAppl::getOKRawWord( int& outValue, const int& okId)
{
	CallProfiler pf_timer(&file_prof, "getOKRawWord", 2000);
	try
	{
		outValue = mko_monitor->getOKRawWord(okId);
	}
	catch(const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка getOKRawWord: %1").arg(err.what()));
	}
}


bool MonAppl::startCyclogram( const QString& fname, const QVariantList& stepsToRun )
{
	CallProfiler pf_timer(&file_prof, "startCyclogram", 2000);
	try
	{
		return mko_monitor->startCyclogram(fname, stepsToRun);
	}
	catch (const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка startCyclogram: %1").arg(err.what()));
		return false;
	}
}

bool MonAppl::stopCyclogram()
{
	CallProfiler pf_timer(&file_prof, "stopCyclogram", 2000);
	try
	{
		return mko_monitor->stopCyclogram();
	}
	catch (const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка stopCyclogram: %1").arg(err.what()));
		return false;
	}
}

bool MonAppl::isRunningCyclogram()
{
	CallProfiler pf_timer(&file_prof, "isRunningCyclogram", 2000);
	try
	{
		return mko_monitor->isRunningCyclogram();
	}
	catch (const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка isRunningCyclogram: %1").arg(err.what()));
		return false;
	}
}

bool MonAppl::getCyclogramResult( QVariantList& messages )
{
	CallProfiler pf_timer(&file_prof, "getCyclogramResult", 2000);
	try
	{
		return mko_monitor->getCyclogramResult(messages);
	}
	catch (const std::exception& err)
	{
		mko_monitor->sendToProtocol(QVariantList() << QString("Ошибка getCyclogramResult: %1").arg(err.what()));
		return false;
	}
}

void MonAppl::resetOnboardTimeTracker()
{
	CallProfiler pf_timer(&file_prof, "resetOnboardTimeTracker", 2000);
	mko_monitor->resetOnboardTimeTracker();
}

bool MonAppl::getCyclogramStepsState(const QVariantList& steps)
{
	CallProfiler pf_timer(&file_prof, "getCyclogramStepsState", 2000);
	return mko_monitor->getCyclogramStepsState(steps);
}

void MonAppl::reset_monitor()
{
	CallProfiler pf_timer(&file_prof, "reset_monitor", 2000);
	mko_monitor->reset_monitor();
}

void MonAppl::getLastError(QString& errstr)
{
	CallProfiler pf_timer(&file_prof, "getLastError", 2000);
	errstr = err_descr;
}

QVariantList MonAppl::getCBKConfig()
{
	CallProfiler pf_timer(&file_prof, "getCBKConfig", 2000);
	return mko_monitor->getCBKConfig();
}


void MonAppl::getPanelNames(QStringList& panel_list)
{
	CallProfiler pf_timer(&file_prof, "getPanelNames", 2000);
	mko_monitor->getPanelNames(panel_list);
}

bool MonAppl::getCyclogramDeviceState(const QString& device)
{
	return mko_monitor->getCyclogramDeviceState(device);
}


void MonAppl::setBAOFlags(bool flag, bool warm)
{
	mko_monitor->setBAOFlags(flag, warm);
}

void MonAppl::setBAOType(bool bao_type)
{
	mko_monitor->setBAOType(bao_type);
}