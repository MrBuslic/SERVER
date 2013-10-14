#ifndef OKMONITOR_H
#define OKMONITOR_H

#include "OKReader.h"
#include "MArrayReader.h"

#include <exception>
#include <memory>
#include <boost/circular_buffer.hpp>

namespace BU_Data
{
	typedef QVariantList BuDataArray;

	enum DataArrayId
	{
		DATA_DUMMY,

		M1 = 1,
		M2, M3, M4, M5, M6, M7, M8, M9, M10, 
		M11, M12, M13, M14, M15, M16, M17, M18, M19, M20, 
		M21, M22, M23, M24, M25, M26, M27, M28,
		MMAX,

		/*” œ*/
		UKP_VREMYA,
		UKP_NAVIG,
		UKP_ORIENT,
		UKP_KORR,
		UKP_MCI,
		UKP_UPR_INF,

		DATA_MAX
	};


	class OkSnapshotException : public std::exception
	{
	public:
		explicit OkSnapshotException(const char* descr) : std::exception(descr) {};
	};

	class StateSnapshotBase
	{
	public:
		typedef double onboardTimeType;
		explicit StateSnapshotBase(onboardTimeType _tstamp) : onboardTime(_tstamp) {};
		onboardTimeType getTime() { return onboardTime; };
	protected:
		StateSnapshotBase() {} ;
		onboardTimeType onboardTime;
	};

	template <typename T, int states = 10>
	class SnapshotStorage
	{
		static const int NUM_STATES = states;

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

		typename T::Ptr Get(typename T::onboardTimeType tStamp) const
		{
			//auto it = std::find_if(buffer->begin(), buffer->end(), [=](const T::Ptr& ptr)
			//{
			//	return (((ptr->getTime() - tStamp) < STATE_TIMESTEP) &&
			//		((ptr->getTime() - tStamp) > 0));
			//});

			auto it = std::find_if(buffer->rbegin(), buffer->rend(), [=](const T::Ptr& ptr)
			{
				return (ptr->getTime() < tStamp);
			});

			if (it == buffer->rend())
				return nullptr;

			return *it;
		}

		typename T::Ptr operator[] (typename T::onboardTimeType tStamp) const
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

		explicit MkoOKSnapshot(onboardTimeType _tstamp) : StateSnapshotBase(_tstamp) {};

		int getOK(const int okId) const;
		int getOKByName(const QString& name) const;

		void storeRawData(const unsigned char addr, const unsigned char sAddr,
			const unsigned char wordNum, const BuMsgWord value);

	private:
		MkoOKSnapshot() {} ;
		int encodeAddrData(const unsigned char addr, const unsigned char sAddr, 
			const unsigned char wordNum) const;
		void decodeAddrData(const int addrHash, unsigned char& addr, unsigned char& sAddr, 
			unsigned char& wordNum) const;

		RawBuMsgWords values;
	};

	class MkoMArraySnapshot : public StateSnapshotBase
	{
	public:
		typedef std::shared_ptr<MkoMArraySnapshot> Ptr;

		explicit MkoMArraySnapshot(onboardTimeType _tstamp) : StateSnapshotBase(_tstamp) {};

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

		explicit MBK04MArraySnapshot(onboardTimeType _tstamp) : StateSnapshotBase(_tstamp) {};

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