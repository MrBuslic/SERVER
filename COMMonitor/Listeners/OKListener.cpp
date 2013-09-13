#include "OKListener.h"

void OKMonitorListener::Commit(const OMNI_msg& mko_msg)
{
	auto snapshot = okData->Current();
	if (!snapshot.get())
		return;

	for(int i = 0; i < mko_msg.words.size(); ++i)
	{
		snapshot->storeRawData(mko_msg.addr, mko_msg.saddr, i, 
			static_cast<OKSnapshot::BuMsgWord>(mko_msg.words.at(i).toUInt()));
	}
}

void OKMonitorListener::newBlock(StateSnapshotInterface::onboardTimeType timestamp)
{
	okData->Add(timestamp);
}

/*
Алгоритм обмена ЦБК с МБК04:

*/
void MBK04_OKMonitorListener::Commit(const OMNI_msg& mko_msg)
{
	/*

	*/
}

void MBK04_OKMonitorListener::newBlock(StateSnapshotInterface::onboardTimeType timestamp)
{
	cbkData->Add(timestamp);
}
