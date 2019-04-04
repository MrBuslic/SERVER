#include "MKO_Monitor.h"

MonCyclogramService::MonCyclogramService(Mko_Monitor* parent)
	: pParent(parent) 
{
	connect(parent, SIGNAL(OnboardTimeTick(int, QDateTime)),
		this, SIGNAL(OnboardTimeTick(int, QDateTime)), Qt::DirectConnection);
}

//void MonCyclogramService::setupListener(std::shared_ptr<BaseXChgListener> pListener, bool state)
//{
//	pParent->setupXChgListener(pListener, state);
//}

QVariantList MonCyclogramService::getOkValues(const QVariantList& ids)
{
	return pParent->getOKs_MKO(ids,
		static_cast<double>(pParent->latestOnboardTick) * 4 - 1);
}

QVariantList MonCyclogramService::getArray(const BU_Data::DataArrayId arrId)
{
	return pParent->getMArray_MKO(static_cast<int>(arrId), 
		static_cast<double>(pParent->latestOnboardTick) * 4 - 1);
}

void MonCyclogramService::addDebugMessages(const QVariantList& msgs)
{
	pParent->sendToLog(msgs, ClientMessage::msgDebugLogging);
}


void MonListenerService::AppendToLog(const QVariantList& what, ClientMessage::MsgTypes msgtype)
{
	pParent->sendToLog(what, msgtype);
}

double MonListenerService::GetTime()
{
	double ret;
	pParent->getOnboardTimeStamp(&ret);
	return ret;
}

void MonListenerService::SetTimeStamp(int tickId, QDateTime utc)
{
	pParent->onTimeTick(tickId, utc);
}

void MonListenerService::SetNewPUPS(int pups)
{
	pParent->onNewPUPS(pups);
}

void MonListenerService::SetBVData(long long msk, int tickId, QDateTime utc)
{
	pParent->onBvDbData(msk, tickId, utc);
}

void MonListenerService::SetBAOData(QString name, int com_code)
{
	pParent->onNewBAOData(name, com_code);
}

void MonListenerService::SetCBKConfig(const QVariantList& words)
{
	pParent->updateCBKConfig(words);
}

MonListenerService::MonListenerService(Mko_Monitor* parent) : pParent(parent)
{
	
}
