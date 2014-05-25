#include "BU_DataStructs.h"
#include "OKReader.h"

#include <algorithm>
#include <iterator>
#include <bitset>

namespace BU_Data
{
	const StateSnapshotBase::onboardTimeType StateSnapshotBase::TIME_EPSILON = 0.1;
	const StateSnapshotBase::onboardTimeType StateSnapshotBase::ONBOARD_TIMESTEP = 4.0;

	int MkoOKSnapshot::getOKRawWord(const int okId) const
	{
		const OKDesc* descr = OKController().getDescByNom(okId);
		int wordNum = static_cast<unsigned char>(descr->get<2>()) - 1; // в таблице номера слов с 1
		int okHash = encodeAddrData(
			wordNum / 32,
			static_cast<unsigned char>(descr->get<0>()), 
			static_cast<unsigned char>(descr->get<1>()), 
			wordNum % 32); 

		auto it = values.find(okHash);
		if (it == values.end())
			throw OkSnapshotException("OK value not found");
		BuMsgWord rawOkWord = it->second;
		return rawOkWord;
	}

	int MkoOKSnapshot::getOK(const int okId) const
	{
		const OKDesc* descr = OKController().getDescByNom(okId);
		int wordNum = static_cast<unsigned char>(descr->get<2>()) - 1; // в таблице номера слов с 1
		int okHash = encodeAddrData(
			wordNum / 32,
			static_cast<unsigned char>(descr->get<0>()), 
			static_cast<unsigned char>(descr->get<1>()), 
			wordNum % 32); 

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
		// операция сохранения значния А/ПА при итерации больше MAX_SADDR_PASSES 
		// перезапишет уже сохранённые данные. Для всех устройств, 
		// кроме БКОИ, это значение получается равным 1
		// Это нужно для обновления ОКов при остановленном БВ.
		int maxWord = -1;
		//try
		//{
		maxWord = OKController().getMaxWordNumber(addr, sAddr);
		if (maxWord <= 0)
			return;
		//}
		//catch (const std::exception&) // для а/па нету ОКов
		//{
		//	return;
		//}
		const unsigned char MAX_SADDR_PASSES = (maxWord / 32) + 1;

		unsigned char pass = -1;
		int addrHash;
		do 
		{
			addrHash = encodeAddrData(++pass, addr, sAddr, wordNum);
		} while ((values.find(addrHash) != values.end()) && (pass < MAX_SADDR_PASSES));
		values[addrHash] = value;

		// удаляем все следующие значения для этого слова в А/ПА,
		// которые могли остаться от предыдущих итераций.
		// Для всего, кроме БКОИ, выполняться не должно
		for (++pass; pass < MAX_SADDR_PASSES; ++pass)
		{
			values.erase(encodeAddrData(pass, addr, sAddr, wordNum));
		}
	}

	int MkoOKSnapshot::encodeAddrData( const unsigned char pass, const unsigned char addr,
		const unsigned char sAddr, const unsigned char wordNum ) const
	{
		if ((addr > 33) || (sAddr > 33) || (wordNum > 33) ||
			(addr < 0) || (sAddr < 0) || (wordNum < 0))
			throw std::invalid_argument("Wrong address range");

		int addrHash = pass << 24 | addr << 16 | sAddr << 8 | wordNum;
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
			assert(static_cast<size_t>(std::get<1>(*pMI)) < dataParts.size());

			dataParts[std::get<1>(*pMI)] = \
				BuDataArray::fromStdList(std::list<QVariant>(std::get<2>(*pMI)));
		});
	}

	void MBK04MArraySnapshot::setDataPart( const int partNum, const BuDataArray& partData )
	{
		if (static_cast<size_t>(partNum) > (dataParts.size() - 1))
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
