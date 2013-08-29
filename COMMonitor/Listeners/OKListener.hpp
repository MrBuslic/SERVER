#ifndef OKLISTENER_HPP
#define OKLISTENER_HPP

#include "MonitorListener.hpp"

class OKMonitorListener : public MonitorListenerInterface
{
	static const int BU_TIMESTAMP_ADDR = 0;
	static const int BU_TIMESTAMP_SADDR = 0;
	static const int BU_TIMESTAMP_WORD = 0;
public:
	OKMonitorListener(OkStorage::Ptr _ptr) : okData(_ptr)
	{ }

	void Commit(const OMNI_msg& mko_msg) override
	{
		 if ((mko_msg.addr == BU_TIMESTAMP_ADDR) && 
				 (mko_msg.saddr == BU_TIMESTAMP_SADDR))
		 {
				 okData->Add(0);
				 return;
		 }

		 auto snapshot = okData->Current();
		 if (!snapshot.get())
			 return;

		 //for(auto it=mko_msg.words.begin(), int i = 0;
			//	it != mko_msg.words.end(); ++it, ++it)
			//	{
			//		snapshot->storeRawData(mko_msg.addr, mko_msg.saddr, i, 
			//			static_cast<OKSnapshot::OKValue>(it->toUInt()));
			//	}
	}
private:
	OkStorage::Ptr okData;
};

/*
Алгоритм обмена ЦБК с МБК04:

*/
class MBK04_OKMonitorListener : public MonitorListenerInterface
{
	enum TransmissionState
	{

	};
	static const int MBK04_Addr = 0;
	static const int MBK04_ControlSAddr = 0;
	static const int MBK04_DataSAddr = 0;

public:
	MBK04_OKMonitorListener(CbkDataStorage::Ptr _ptr) : cbkData(_ptr)
	{ }

	void Commit(const OMNI_msg& mko_msg) override
	{

	}
private:
	CbkDataStorage::Ptr cbkData;
};

#endif