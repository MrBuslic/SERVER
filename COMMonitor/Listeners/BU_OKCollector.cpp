#include "BU_OKCollector.h"

using namespace BU_Data;

void BU_OKCollector_Listener::Commit(const OMNI_msg::SPtr& mko_msg)
{
	if (!mko_msg->receive)
		return;

	auto snapshot = okData->Current();
	if (!snapshot.get())
		return;

	for(int i = 0; i < mko_msg->words.size(); ++i)
	{
		snapshot->storeRawData(mko_msg->addr, mko_msg->saddr, i,
			static_cast<MkoOKSnapshot::BuMsgWord>(mko_msg->words.at(i).toUInt()));
	}
}

void BU_OKCollector_Listener::newBlock(StateSnapshotBase::tOnboardTime timestamp)
{
	okData->Add(timestamp);
}
