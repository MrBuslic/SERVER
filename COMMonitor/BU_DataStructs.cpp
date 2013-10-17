#include "BU_DataStructs.h"
#include "OKReader.h"

#include <algorithm>
#include <iterator>
#include <bitset>

namespace BU_Data
{
	int MkoOKSnapshot::getOK(const int okId) const
	{
		const OKDesc* descr = OKController().getDescByNom(okId);
		int okHash = encodeAddrData(static_cast<unsigned char>(descr->get<0>()), 
			static_cast<unsigned char>(descr->get<1>()), 
			static_cast<unsigned char>(descr->get<2>()) - 1); // в таблице номера слов с 1

		auto it = values.find(okHash);
		if (it == values.end())
			throw OkSnapshotException("OK value not found");
		BuMsgWord rawOkWord = it->second;

		OKDATA data = descr->get<3>();
		std::bitset<16> okMask;
		// у однобитового ОКа начало и конец совпадают по номеру бита -> добавляем 1
		for (int i=data.bits.first; i<data.bits.second + 1; ++i)
		{
			okMask.set(i);
		}

		return (rawOkWord & static_cast<BuMsgWord>(okMask.to_ulong())) >> data.bits.first;
	}

	int MkoOKSnapshot::getOKByName(const QString& name) const
	{
		return getOK(OKController().getOKNumber(name));
	} 

	void MkoOKSnapshot::storeRawData( const unsigned char addr, const unsigned char sAddr, 
		const unsigned char wordNum, const BuMsgWord value )
	{
			values[encodeAddrData(addr, sAddr, wordNum)] = value;
	}

	void MkoOKSnapshot::decodeAddrData( const int addrHash, unsigned char& addr, 
		unsigned char& sAddr, unsigned char& wordNum ) const
	{
		addr = (addrHash >> 16) & 0xFF;
		sAddr = (addrHash >> 8) & 0xFF;
		wordNum = (addrHash) & 0xFF;

		if ((addr > 33) || (sAddr > 33) || (wordNum > 33) ||
			(addr < 0) || (sAddr < 0) || (wordNum < 0))
			throw std::invalid_argument("Wrong address range");
	}

	int MkoOKSnapshot::encodeAddrData(const unsigned char addr, const unsigned char sAddr, 
		const unsigned char wordNum) const
	{
		if ((addr > 33) || (sAddr > 33) || (wordNum > 33) ||
			(addr < 0) || (sAddr < 0) || (wordNum < 0))
			throw std::invalid_argument("Wrong address range");

		int addrHash = addr << 16 | sAddr << 8 | wordNum;
		return addrHash;
	}

	void MBK04MArraySnapshot::initialize( const MArrayReader* pReader, const DataArrayId arrayId )
	{
		id = arrayId;
		arrayMsgsDescr = pReader->getMessagesForArray(static_cast<int>(arrayId));

		dataParts.resize(arrayMsgsDescr.size());
		std::for_each(arrayMsgsDescr.begin(), arrayMsgsDescr.end(),
			[&](const MArrayReader::MessageInfo* pMI)
		{
			assert(std::get<1>(*pMI) < dataParts.size());

			dataParts[std::get<1>(*pMI)] = \
				BuDataArray::fromStdList(std::list<QVariant>(std::get<2>(*pMI)));
		});
	}

	void MBK04MArraySnapshot::setDataPart( const int partNum, const BuDataArray& partData )
	{
		if (partNum > (dataParts.size() - 1))
			throw std::invalid_argument("Неверный ИД элемента массива!");

		if (partData.size() != dataParts[partNum].size())
			throw std::invalid_argument("Неверная длина фрагмента массива!");
		
		dataParts[partNum] = partData;
	}

	BuDataArray MBK04MArraySnapshot::getData() const
	{
		BuDataArray ret;

		std::for_each(dataParts.begin(), dataParts.end(), [&](const QVariantList& part)
		{
			ret.append(part);
		});

		return ret;
	}


	void MkoMArraySnapshot::setData( const DataArrayId arrayId, const BuDataArray& srcdata )
	{
		data = srcdata;
		id = arrayId;
	}

}
