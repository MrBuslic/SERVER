#ifndef OKMONITOR_H
#define OKMONITOR_H

#include "OKReader.h"
#include <exception>
#include <memory>
#include <boost/circular_buffer.hpp>

class OkSnapshotException : public std::exception
{
public:
	OkSnapshotException(const char* descr) : std::exception(descr) {};
};

class StateSnapshotInterface
{
public:
	typedef double onboardTimeType;

	virtual onboardTimeType getTime() = 0;
	virtual int getOK(const int okId) = 0;
	virtual int getOKByName(const QString& name) = 0;
};

class StateSnapshotBase : public StateSnapshotInterface
{
public:
	StateSnapshotBase(onboardTimeType _tstamp) : onboardTime(_tstamp) {};
	onboardTimeType getTime() override { return onboardTime; };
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

	int getOK(const int okId) override;
	int getOKByName(const QString& name) override;

	void storeRawData(const unsigned char addr, const unsigned char sAddr,
		const unsigned char wordNum, const BuMsgWord value);

private:
	int encodeAddrData(const unsigned char addr, const unsigned char sAddr, 
		const unsigned char wordNum) const;
	void decodeAddrData(const int addrHash, unsigned char& addr, unsigned char& sAddr, 
		unsigned char& wordNum) const;

	RawBuMsgWords values;
};

class CBKDataSnapshot : public StateSnapshotBase
{
public:
	typedef std::shared_ptr<CBKDataSnapshot> Ptr;
	typedef unsigned short BuMsgWord;
	typedef std::vector<BuMsgWord> BuDataArray;

	CBKDataSnapshot(onboardTimeType _tstamp) : StateSnapshotBase(_tstamp) {};

	int getOK(const int okId) override;
	int getOKByName(const QString& name) override;

	void storeRawData(const unsigned int arrayId, const BuDataArray& data);
private:
	typedef std::shared_ptr<BuDataArray> BuMsgDataPtr;

	typedef std::map<int /*номер массива*/, BuMsgDataPtr /*данные*/> RawBuMsgWords;

	BuMsgDataPtr getArray(const int id);
	RawBuMsgWords values;
};

template <typename T>
class SnapshotStorage
{
	static const int NUM_STATES = 10;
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
	typename T::Ptr Current() const { return currentSnapshot; };
	typename T::Ptr Add(typename T::onboardTimeType tStamp)
	{
		currentSnapshot = T::Ptr(new T(tStamp));
		buffer->push_back(currentSnapshot);
		return currentSnapshot;
	}
};

typedef SnapshotStorage<OKSnapshot> OkStorage;
typedef SnapshotStorage<CBKDataSnapshot> CbkDataStorage;

#endif