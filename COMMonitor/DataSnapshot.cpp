#include "DataSnapshot.h"
#include "OKReader.h"

#include <algorithm>
#include <iterator>
#include <bitset>

namespace BU_Data
{
	const OKSnapshot::onboardTimeType SnapshotStorage<OKSnapshot>::STATE_TIMESTEP = 4.0;
	const OKSnapshot::onboardTimeType SnapshotStorage<MkoArraySnapshot>::STATE_TIMESTEP = 4.0;

	int OKSnapshot::getOK(const int okId)
	{
		const OKDesc* descr = OKController().getDescByNom(okId);
		int okHash = encodeAddrData(static_cast<unsigned char>(descr->get<0>()), 
			static_cast<unsigned char>(descr->get<1>()), 
			static_cast<unsigned char>(descr->get<2>()));

		auto it = values.find(okHash);
		if (it == values.end())
			throw OkSnapshotException("Not found");
		BuMsgWord rawOkWord = it->second;

		OKDATA data = descr->get<3>();
		std::bitset<16> okMask;
		for (int i=data.bits.first; i<data.bits.second; ++i)
		{
			okMask.set(i);
		}

		return (rawOkWord & static_cast<BuMsgWord>(okMask.to_ulong())) >> data.bits.first;
	}

	int OKSnapshot::getOKByName(const QString& name)
	{
		return getOK(OKController().getOKNumber(name));
	}

	void OKSnapshot::storeRawData( const unsigned char addr, const unsigned char sAddr, 
		const unsigned char wordNum, const BuMsgWord value )
	{
			values[encodeAddrData(addr, sAddr, wordNum)] = value;
	}

	void OKSnapshot::decodeAddrData( const int addrHash, unsigned char& addr, 
		unsigned char& sAddr, unsigned char& wordNum ) const
	{
		addr = (addrHash >> 16) & 0xFF;
		sAddr = (addrHash >> 8) & 0xFF;
		wordNum = (addrHash) & 0xFF;

		if ((addr > 33) || (sAddr > 33) || (wordNum > 33) ||
			(addr < 0) || (sAddr < 0) || (wordNum < 0))
			throw std::invalid_argument("Wrong address range");
	}

	int OKSnapshot::encodeAddrData(const unsigned char addr, const unsigned char sAddr, 
		const unsigned char wordNum) const
	{
		if ((addr > 33) || (sAddr > 33) || (wordNum > 33) ||
			(addr < 0) || (sAddr < 0) || (wordNum < 0))
			throw std::invalid_argument("Wrong address range");

		int addrHash = addr << 16 | sAddr << 8 | wordNum;
		return addrHash;
	}

	//int CBKDataSnapshot::getOK( const int okId )
	//{
	//	const OKDesc* descr = OKController().getDescByNom(okId);
	//	int msgId = descr->get<4>();
	//	int wordId = descr->get<5>();
	//
	//	if ((msgId == 0) || (wordId == 0))
	//		throw OkSnapshotException("ОК не передаётся в массивах ЦБК");
	//
	//	BuMsgDataPtr pData = getArray(msgId);
	//	if (pData->size() == 0)
	//		throw OkSnapshotException("Передача массива не была зарегистрирована");
	//	if (wordId >= pData->size())
	//		throw OkSnapshotException("ОК находится за пределами зарегистрированного массива");
	//
	//	BuMsgWord rawOkWord = pData->at(wordId);
	//
	//	OKDATA data = descr->get<3>();
	//	std::bitset<16> okMask;
	//	for (int i=data.bits.first; i<data.bits.second; ++i)
	//	{
	//		okMask.set(i);
	//	}
	//
	//	return (rawOkWord & static_cast<BuMsgWord>(okMask.to_ulong())) >> data.bits.first;
	//}
	//
	//int CBKDataSnapshot::getOKByName(const QString& name)
	//{
	//	return getOK(OKController().getOKNumber(name));
	//}

	void MkoArraySnapshot::setData(const DataArrayId arrayId, const BuDataArray& srcdata)
	{
		id = arrayId;
		data = srcdata;
	}

	CbkDataStorage::Ptr MkoStateStorage::operator[]( DataArrayId id )
	{
		auto it = data.find(id);
		if (it != data.end())
			return it->second;

		CbkDataStorage::Ptr tmp = CbkDataStorage::Ptr(new CbkDataStorage());
		data[id] = tmp;
		return tmp;
	}

}
