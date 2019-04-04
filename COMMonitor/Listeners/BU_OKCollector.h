#ifndef OKLISTENER_HPP
#define OKLISTENER_HPP

#include "BaseListener.h"
#include "../BU_DataStructs.h"

// Листенер, собирающий значения сигналов ОК 
class BU_OKCollector_Listener : public MonitorListenerInterface
{
public:
	explicit BU_OKCollector_Listener(BU_Data::MkoOKsStorage::Ptr _ptr) : okData(_ptr)
	{ }

	void Commit(const OMNI_msg::SPtr& mko_msg) override;
	bool IsFinished() const override { return false; }

	// Завершения заполнения блока, связанного с предыдущим дискретом, и начало нового
	void newBlock(BU_Data::StateSnapshotBase::tOnboardTime timestamp);
private:
	BU_Data::MkoOKsStorage::Ptr okData;
};

#endif