#include "MKO_Monitor.h"

void Mko_Monitor::setupXChgListener(BaseXChgListener* pListener, bool activeFlag)
{
	auto rec = std::find(listeners.begin(), listeners.end(), pListener);
	bool listenerActive = (rec != listeners.end()); 

	if (!activeFlag && listenerActive)
	{
		// помечаем для сборки в цикле обработки сообщений
		pListener->EnforceFinalization();
	}
	else if (activeFlag && !listenerActive)
	{
		pListener->SetMonitorService(pListenerHelper.get());
		listeners.push_back(pListener);
	}
}

int Mko_Monitor::setupMkoXChgWatch(int _line, int _addr, int _saddr, 
	double _timeStart, double _timeEnd, double _waitTime, 
	const QVariantList& _dataWords, bool _rxFlag, int _swd)
{
	DataXChgListener* newListener = new DataXChgListener(allocXChgId(), false);
	newListener->setup(_line, _addr, _saddr, _dataWords, _rxFlag);
	newListener->setupTimeBoundaries(_timeStart, _timeEnd, _waitTime);
	newListener->setupAwaitedSWD(_swd);

	activeXChgWatchers[newListener->getId()] = newListener;
	connect(newListener, SIGNAL(Completed(BaseXChgListener*)),
		this, SLOT(onExchangeCompleted(BaseXChgListener*)), Qt::DirectConnection);

	setupXChgListener(newListener, true);

	return newListener->getId();
}

bool Mko_Monitor::terminateMkoXChgWatch( int xchId, XChgMon::XChgState* outState )
{
	auto xchgIt = activeXChgWatchers.find(xchId);
	if (xchgIt == activeXChgWatchers.cend())
	{
		if (outState != nullptr)
			*outState = XChgMon::XS_Invalid;
		return false;
	}

	BaseXChgListener* listener = xchgIt->second;
	setupXChgListener(listener, false);

	if (completedXChgResults.find(xchId) != completedXChgResults.cend())
		throw std::logic_error("Дублирующийся идентификатор обмена");

	activeXChgWatchers.erase(xchId);

	if (outState != nullptr)
		*outState = listener->getCurrentState();

	completedXChgResults[xchId] = listener->getCurrentState();

	QVariantList xchgResult;
	xchgResult.append( QString("Завершен мониторинг обмена #%1. Результат: %2")\
		.arg(xchId).arg(XChgMon::XChgStateNameResolver::getStateDescr(listener->getCurrentState())) );
	for (auto it = listener->getMatchedMessages().begin(); 
		it != listener->getMatchedMessages().end(); ++it)
	{
		QString tmpStr = QString("(%1/%2/%3), СД")\
			.arg(it->time_stamp.c_str()).arg(it->addr).arg(it->saddr);
		for (auto it2 = it->words.begin(); 
			it2 != it->words.end(); ++it2)
		{
			tmpStr += QString(" %1").arg(it2->toUInt(), 4, 16, QChar('0'));
		}

		xchgResult.append(tmpStr);
	}
	sendToLog(xchgResult, ClientMessage::msgOther);

	listener->disconnect();
	
	return true;
}

void Mko_Monitor::onExchangeCompleted( BaseXChgListener* listener )
{
	terminateMkoXChgWatch(listener->getId(), nullptr);
}

int Mko_Monitor::allocXChgId()
{
	return latestXChgId++;
}

XChgMon::XChgState Mko_Monitor::getXChgState( int id )
{
	auto it = completedXChgResults.find(id);
	if (it != completedXChgResults.end())
		return it->second;

	auto it2 = activeXChgWatchers.find(id);
	if (it2 != activeXChgWatchers.end())
		return it2->second->getCurrentState();

	return XChgMon::XS_Invalid;
}

bool Mko_Monitor::getMkoXChgMessages(int xchgId, QVariantList& outMsgs)
{
	auto it = activeXChgWatchers.find(xchgId);
	if (it == activeXChgWatchers.end())
		return false;

	BaseXChgListener* pList = it->second;
	auto& msgs = pList->getMatchedMessages();

	for (auto it = msgs.cbegin(); it != msgs.cend(); ++it)
	{
		const OMNI_msg& msg = *it;

		QVariantList msgInfo;
		if (msg.noReply)
			msgInfo << OMNIBUS_INTERFACE::NO_SWD << QVariant(QVariantList());
		else
			msgInfo << msg.swd << QVariant(msg.words);

		outMsgs << QVariant(msgInfo);
	}

	return true;
}
