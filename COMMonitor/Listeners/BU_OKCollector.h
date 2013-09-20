#ifndef OKLISTENER_HPP
#define OKLISTENER_HPP

#include "BaseListener.h"
#include "../OKMonitor.h"

class BU_OKCollector_Listener : public MonitorListenerInterface
{
	static const int BU_TIMESTAMP_ADDR = 0;
	static const int BU_TIMESTAMP_SADDR = 0;
	static const int BU_TIMESTAMP_WORD = 0;
public:
	BU_OKCollector_Listener(OkStorage::Ptr _ptr) : okData(_ptr)
	{ }

	void Commit(const OMNI_msg& mko_msg) override;
	void newBlock(StateSnapshotInterface::onboardTimeType timestamp);
private:
	OkStorage::Ptr okData;
};

/*
Алгоритм обмена ЦБК с МБК04:

*/
class BU_MBK04Data_Listener : public MonitorListenerInterface
{
	enum TransmissionState
	{

	};
	static const int MBK04_Addr = 0;
	static const int MBK04_ControlSAddr = 0;
	static const int MBK04_DataSAddr = 0;

public:
	BU_MBK04Data_Listener(CbkDataStorage::Ptr _ptr) : cbkData(_ptr)
	{ }

	void Commit(const OMNI_msg& mko_msg) override;
	void newBlock(StateSnapshotInterface::onboardTimeType timestamp);
private:
	CbkDataStorage::Ptr cbkData;
};

#endif