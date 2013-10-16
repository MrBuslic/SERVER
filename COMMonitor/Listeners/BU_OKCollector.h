#ifndef OKLISTENER_HPP
#define OKLISTENER_HPP

#include "BaseListener.h"
#include "../DataSnapshot.h"

class BU_OKCollector_Listener : public MonitorListenerInterface
{
public:
	explicit BU_OKCollector_Listener(BU_Data::OkStorage::Ptr _ptr) : okData(_ptr)
	{ }

	void Commit(const OMNI_msg& mko_msg) override;
	void newBlock(BU_Data::StateSnapshotBase::onboardTimeType timestamp);
private:
	BU_Data::OkStorage::Ptr okData;
	double GetTime();
};

#endif