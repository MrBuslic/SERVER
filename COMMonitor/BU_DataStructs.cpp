#include "BU_DataStructs.h"
#include "OKReader.h"

#include <algorithm>
#include <iterator>
#include <bitset>
#include <allocators>

namespace BU_Data
{
	const StateSnapshotBase::tOnboardTime StateSnapshotBase::TIME_EPSILON = 0.1;
	const StateSnapshotBase::tOnboardTime StateSnapshotBase::ONBOARD_TIMESTEP = 4.0;

	//////////////////////////////////////////////////////////////////////////

#pragma region MkoOkSnapshot
	int MkoOKSnapshot::getOKRawWord(const int okId) const
	{
		const OKDesc* descr = OKController().getDescByNom(okId);
		return getOkWordByHash(OKController().getHashForDescr(descr));
	}

	int MkoOKSnapshot::getOK(const int okId) const
	{
		const OKDesc* descr = OKController().getDescByNom(okId);

		OKDATA data = descr->get<3>();
		std::bitset<16> okMask;
		// у однобитового ОКа начало и конец совпадают по номеру бита -> добавляем 1
		for (int i=data.bits.first; i<data.bits.second + 1; ++i)
		{
			okMask.set(i);
		}

		BuMsgWord rawOkWord = getOkWordByHash(OKController().getHashForDescr(descr));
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
		maxWord = OKController().getMaxWordNumber(addr, sAddr);
		if (maxWord <= 0) // для а/па нету ОКов
			return;

		// число сохраняемых чтений для данного сочетания а/па
		const unsigned char MAX_SADDR_PASSES_COUNT = (maxWord / 32) + 1;
		// хэш максимального прохода
		const int MAX_PASS_HASH = OKController::encodeAddrPassData(MAX_SADDR_PASSES_COUNT - 1, addr, sAddr, wordNum);
		
		if (values.find(MAX_PASS_HASH) != values.end())
		{
			// у нас уже полностью заполнены значения для всех проходов по подадресу
			// чистим всё, чтобы потом заполнять с самого начала
			for (unsigned char clearPass = 0; clearPass < MAX_SADDR_PASSES_COUNT; ++clearPass)
			{
				values.erase(OKController::encodeAddrPassData(clearPass, addr, sAddr, wordNum));
			}
		}

		unsigned char pass = 0;
		int addrHash = 0;
		do
		{
			// пробуем следующий хеш, пока индексы заняты
			// но не более MAX_SADDR_PASSES
			addrHash = OKController::encodeAddrPassData(pass++, addr, sAddr, wordNum);
		}
		while ((values.find(addrHash) != values.end()) && (pass < MAX_SADDR_PASSES_COUNT));

		// не должно быть зарегистрированного значения для этого индекса
		if (values.find(addrHash) != values.end())
			throw std::logic_error("Переполнение блока ОКов");
		values[addrHash] = value;
	}


	BuDataArray MkoOKSnapshot::rebuildM4(int nMessages, bool panicOnMissingValues) const
	{
		BuDataArray ret;
		return ret;

		ret.reserve(nMessages * 32);

		for (int i = 1; i <= nMessages; ++i)
		{
			// формируем идентификатор
			ret.push_back(MArrayReader::BuildMessageId(MSG_HEADER_CODE, i));

			for (int j = 2; j < 32; ++j)
			{
				QVariant arrayElement;
				try
				{
					int addrHash = OKController().getM4MessagePartInfo(i,j);
					arrayElement = getOkWordByHash(addrHash);
				}
				catch (const std::exception&)
				{
					if (panicOnMissingValues)
						throw;
					// в массив попадёт невалидный QVariant
				}
				ret.push_back(arrayElement);
			}
		}
		return ret;
	}

	MkoOKSnapshot::BuMsgWord MkoOKSnapshot::getOkWordByHash(int okHash) const
	{
		auto it = values.find(okHash);
		if (it == values.end())
			throw OkSnapshotException("OK value not found");
		return it->second;
	}
#pragma endregion MkoOkSnapshot

	//////////////////////////////////////////////////////////////////////////

#pragma region MBK04Snapshot
	void MBK04MArraySnapshot::initialize( const MArrayReader* pReader, const DataArrayId arrayId )
	{
		id = arrayId;
		arrayMsgsDescr = pReader->getMessagesForArray(static_cast<int>(arrayId));

		fullMessages.resize(arrayMsgsDescr.size());
		std::for_each(arrayMsgsDescr.begin(), arrayMsgsDescr.end(),
			[&](const MArrayReader::MessageInfo* pMI)
		{
			// проверка, что все идентификаторы начинаются с 0
			if (static_cast<size_t>(std::get<1>(*pMI)) >= fullMessages.size())
				throw std::logic_error("Слишком большой номер фрагмент массива");

			// иницализируем каждое сообщение пустыми вариантами
			fullMessages[std::get<1>(*pMI)] = std::make_shared<BuDataArray>();
			fullMessages[std::get<1>(*pMI)]->swap(
				BuDataArray::fromStdList(std::list<QVariant>(MESSAGE_SIZE))
				);
		});
	}

	void MBK04MArraySnapshot::storeMessage(const int messageNum, const BuDataArray& message)
	{
		if (static_cast<size_t>(messageNum) > (fullMessages.size() - 1))
			throw std::invalid_argument("Выход идентификатора за пределы массива!");

		if (message.size() != MESSAGE_SIZE)
			throw std::invalid_argument("Неверная длина фрагмента массива!");

		//fullMessages[messageNum] = message;

		//std::copy(message.constBegin(), message.constEnd(),
		//	fullMessages[messageNum].begin());
		BuDataArray* pArray = fullMessages[messageNum].get();
		pArray->clear();

		std::copy(message.constBegin(), message.constEnd(),
			std::back_inserter(*pArray));
	}

	BuDataArray MBK04MArraySnapshot::getStrippedArrayData() const
	{
		BuDataArray ret;
		ret.reserve(MESSAGE_SIZE * fullMessages.size()); // с запасом

		std::for_each(arrayMsgsDescr.begin(), arrayMsgsDescr.end(),
			[&](const MArrayReader::MessageInfo* pMI)
		{
			const BuDataArray* pMsg = fullMessages[std::get<1>(*pMI)].get();
			if (pMsg->size() != MESSAGE_SIZE)
				throw std::logic_error("Фрагмент массива не инициализирован!");

			std::copy(pMsg->constBegin() + 1, // отбрасываем идентификатор - 1 элемент
				pMsg->constBegin() + std::get<2>(*pMI) + 1, // копируем только значащие слова
				std::back_inserter(ret));
		});

		return ret;
	}

	BU_Data::BuDataArray MBK04MArraySnapshot::getFullMessageData() const
	{
		BuDataArray ret;
		ret.reserve(MESSAGE_SIZE * fullMessages.size());

		std::for_each(fullMessages.cbegin(), fullMessages.cend(),
			[&](std::shared_ptr<BuDataArray> pMsg)
		{
			std::copy(pMsg->constBegin(), pMsg->constEnd(), std::back_inserter(ret));
		});

		return ret;
	}

#pragma endregion MBK04Snapshot

	//////////////////////////////////////////////////////////////////////////

	void MkoMArraySnapshot::setData( const DataArrayId arrayId, const BuDataArray& srcdata )
	{
		data = srcdata;
		id = arrayId;
	}

}
