#ifndef OKMONITOR_H
#define OKMONITOR_H

#include "OKReader.h"
#include "MArrayReader.h"
#include "BU_ArrayIDs.h"

#include <exception>
#include <memory>
#include <boost/circular_buffer.hpp>

namespace BU_Data
{
	typedef QVariantList BuDataArray;

	class OkSnapshotException : public std::runtime_error
	{
	public:
		explicit OkSnapshotException(const char* descr) 
			: std::runtime_error(descr) {};
	};

	class StateSnapshotBase
	{
	public:
		typedef double tOnboardTime;
		static const tOnboardTime TIME_EPSILON;
		static const tOnboardTime ONBOARD_TIMESTEP;

		explicit StateSnapshotBase(tOnboardTime _tstamp) : onboardTime(_tstamp) {};
		tOnboardTime getTime() { return onboardTime; };

	protected:
		StateSnapshotBase() {} ;
		tOnboardTime onboardTime; 
	};

	template <typename T, int states = 100>
	class SnapshotStorage
	{
		static const int NUM_STATES = states;

		typedef boost::circular_buffer<typename T::Ptr> SnapshotBuffer;

		std::unique_ptr<SnapshotBuffer> pBuffer;
		typename T::Ptr currentSnapshot;
	public:
		typedef SnapshotStorage<T, states>* Ptr;

		SnapshotStorage()
		{
			pBuffer = std::unique_ptr<SnapshotBuffer>(new SnapshotBuffer(NUM_STATES));
		}

		typename T::Ptr Get(typename T::tOnboardTime tStamp) const
		{
			TimestampToLowerTick(tStamp);
			typename T::tOnboardTime epsilon = T::TIME_EPSILON;

			auto it = std::find_if(pBuffer->rbegin(), pBuffer->rend(), [=](const T::Ptr& ptr) -> bool
			{
				return (fabs(ptr->getTime() - tStamp) < epsilon);
			});

			if (it == pBuffer->rend())
				return nullptr;

			return *it;
		}

		typename T::Ptr operator[] (const typename T::tOnboardTime tStamp) const
		{
			return Get(tStamp);
		}

		typename T::Ptr Current() const { return currentSnapshot; };
		
		typename T::Ptr Add(typename T::tOnboardTime tStamp)
		{
			TimestampToLowerTick(tStamp);

			currentSnapshot = T::Ptr(new T(tStamp));
			pBuffer->push_back(currentSnapshot);
			return currentSnapshot;
		}

	private:
		static void TimestampToLowerTick(typename T::tOnboardTime& tStamp)
		{
			tStamp = std::floor(tStamp / T::ONBOARD_TIMESTEP) * T::ONBOARD_TIMESTEP; 
		}

	};

	template<class Storage>
	class MArrayHolder
	{
	public:
		typename Storage::Ptr operator[] (const DataArrayId id)
		{
			auto it = data.find(id);
			if (it != data.end())
				return it->second;

			Storage::Ptr tmp = Storage::Ptr(new Storage());
			data[id] = tmp;
			return tmp;
		};
	protected:
		typedef std::map<DataArrayId, typename Storage::Ptr> ArrayMap;

		ArrayMap data;
	};

	//////////////////////////////////////////////////////////////////////////

	class MkoOKSnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<MkoOKSnapshot> Ptr;

		typedef unsigned short BuMsgWord;
		typedef std::map<int, BuMsgWord> RawBuMsgWords;

		explicit MkoOKSnapshot(tOnboardTime _tstamp) : StateSnapshotBase(_tstamp) {};

		int getOKRawWord(const int okId) const;
		int getOK(const int okId) const;
		int getOKByName(const QString& name) const;

		void storeRawData(const unsigned char addr, const unsigned char sAddr,
			const unsigned char wordNum, const BuMsgWord value);

		BuDataArray rebuildM4(bool panicOnMissingValues) const;

	private:
		MkoOKSnapshot() {} ;
		int encodeAddrData(const unsigned char pass, const unsigned char addr, 
			const unsigned char sAddr, const unsigned char wordNum) const;

		RawBuMsgWords values;
	};

	class MkoMArraySnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<MkoMArraySnapshot> Ptr;

		explicit MkoMArraySnapshot(tOnboardTime _tstamp) : StateSnapshotBase(_tstamp) {};

		void setData(const DataArrayId arrayId, const BuDataArray& srcdata);

		const BuDataArray& getData() const { return data; };
		DataArrayId getId() const { return id; };
	private:
		MkoMArraySnapshot() {};
		DataArrayId id;
		BuDataArray data;
	};

	class MBK04MArraySnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<MBK04MArraySnapshot> Ptr;

		explicit MBK04MArraySnapshot(tOnboardTime _tstamp) : StateSnapshotBase(_tstamp) {};

		void initialize(const MArrayReader* pReader, const DataArrayId arrayId);
		void setDataPart(const int partNum, const BuDataArray& partData);

		BuDataArray getData() const;
		DataArrayId getId() const { return id; };
	private:
		MBK04MArraySnapshot() {};

		DataArrayId id;
		MArrayReader::MessageInfoPtrDeque arrayMsgsDescr;
		std::vector<BuDataArray> dataParts;
	};


	typedef SnapshotStorage<MkoOKSnapshot> MkoOKSStorage;

	typedef MArrayHolder<SnapshotStorage<MkoMArraySnapshot> > MkoArraysHolder;
	typedef MArrayHolder<SnapshotStorage<MBK04MArraySnapshot> > MBK04ArraysHolder;
}


#endif