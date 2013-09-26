#ifndef OKLISTENER_HPP
#define OKLISTENER_HPP

#include "BaseListener.h"
#include "../OKMonitor.h"

class BU_OKCollector_Listener : public MonitorListenerInterface
{
public:
	BU_OKCollector_Listener(OkStorage::Ptr _ptr) : okData(_ptr)
	{ }

	void Commit(const OMNI_msg& mko_msg) override;
	void newBlock(StateSnapshotBase::onboardTimeType timestamp);
private:
	OkStorage::Ptr okData;
};

#endif