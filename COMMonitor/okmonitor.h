#ifndef OKMONITOR_H
#define OKMONITOR_H

#include "OKReader.h"
#include <exception>
#include <memory>
#include <boost/circular_buffer.hpp>

namespace BU_Data
{
	class OkSnapshotException : public std::exception
	{
	public:
		OkSnapshotException(const char* descr) : std::exception(descr) {};
	};

	class StateSnapshotBase
	{
	public:
		typedef double onboardTimeType;
		StateSnapshotBase(onboardTimeType _tstamp) : onboardTime(_tstamp) {};
		onboardTimeType getTime() { return onboardTime; };
	protected:
		onboardTimeType onboardTime;
	};

	class OKSnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<OKSnapshot> Ptr;

		typedef unsigned short BuMsgWord;
		typedef std::map<int, BuMsgWord> RawBuMsgWords;

		OKSnapshot(onboardTimeType _tstamp) : StateSnapshotBase(_tstamp) {};

		int getOK(const int okId);
		int getOKByName(const QString& name);

		void storeRawData(const unsigned char addr, const unsigned char sAddr,
			const unsigned char wordNum, const BuMsgWord value);

	private:
		int encodeAddrData(const unsigned char addr, const unsigned char sAddr, 
			const unsigned char wordNum) const;
		void decodeAddrData(const int addrHash, unsigned char& addr, unsigned char& sAddr, 
			unsigned char& wordNum) const;

		RawBuMsgWords values;
	};

	enum DataArrayId
	{
		DATA_DUMMY,

		M1 = 1,
		M2, M3, M4, M5, M6, M7, M8, M9, M10, 
		M11, M12, M13, M14, M15, M16, M17, M18, M19, M20, 
		M21, M22, M23, M24, M25, M26, M27, M28,
		/*” œ*/
		UKP_VREMYA,
		UKP_NAVIG,
		UKP_ORIENT,
		UKP_KORR,
		UKP_MCI,
		UKP_UPR_INF,

		DATA_MAX
	};

	class MkoArraySnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<MkoArraySnapshot> Ptr;

		typedef QVariantList BuDataArray;
		MkoArraySnapshot(onboardTimeType _tstamp) : StateSnapshotBase(_tstamp) {};

		void setData(const DataArrayId arrayId, const BuDataArray& srcdata);
	private:
		DataArrayId id;
		BuDataArray data;
	};

	template <typename T, int states = 10>
	class SnapshotStorage
	{
		static const int NUM_STATES = states;
		static const typename T::onboardTimeType STATE_TIMESTEP;

		typedef boost::circular_buffer<typename T::Ptr> SnapshotBuffer;

		SnapshotBuffer* buffer;
		typename T::Ptr currentSnapshot;
	public:
		//typedef std::shared_ptr<SnapshotStorage<T> > Ptr;
		typedef SnapshotStorage<T>* Ptr;

		SnapshotStorage()
		{
			buffer = new SnapshotBuffer(NUM_STATES);
		}

		~SnapshotStorage()
		{
			delete buffer;
		}

		typename T::Ptr Get(typename T::onboardTimeType tStamp)
		{
			auto it = std::find_if(buffer->begin(), buffer->end(), [=](const T::Ptr& ptr)
			{
				return (((ptr->getTime() - tStamp) < STATE_TIMESTEP) &&
					((ptr->getTime() - tStamp) > 0));
			});

			if (it == buffer->end())
				return nullptr;

			return *it;
		}
		
		typename T::Ptr operator[](typename T::onboardTimeType tStamp)
		{
			return Get(tStamp);
		}

		typename T::Ptr Current() const { return currentSnapshot; };
		
		typename T::Ptr Add(typename T::onboardTimeType tStamp)
		{
			currentSnapshot = T::Ptr(new T(tStamp));
			buffer->push_back(currentSnapshot);
			return currentSnapshot;
		}
	};

	typedef SnapshotStorage<OKSnapshot> OkStorage;
	typedef SnapshotStorage<MkoArraySnapshot> CbkDataStorage;

	class MkoStateStorage
	{
	public:
		CbkDataStorage::Ptr operator [](DataArrayId id);
	protected:
		typedef std::map<DataArrayId, CbkDataStorage::Ptr> Storage;

		Storage data;
	};
}


#endif