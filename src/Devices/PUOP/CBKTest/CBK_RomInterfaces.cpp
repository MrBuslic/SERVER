#include "CBK_RomInterfaces.h"
#include "CBKModule.h"
#include "BaseListeners.hpp"
#include <exception>

#include "Settings.h"
#include <MMSystem.h>

void DummyRomInterface::PlainMessageOut(char* pMessage)
{
	CBKModuleDevice::newLog(pMessage);
};

bool DummyRomInterface::ClearOsBuf()
{ 
	throw std::exception("Not implemented"); 
};

bool DummyRomInterface::CleanChip() 
{ 
	throw std::exception("Not implemented"); 
};

bool DummyRomInterface::CleanSector(ULONG index) 
{ 
	throw std::exception("Not implemented"); 
};

bool DummyRomInterface::BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW) 
{ 
	throw std::exception("Not implemented"); 
};

bool DummyRomInterface::BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) 
{ 
	throw std::exception("Not implemented"); 
};

bool DummyRomInterface::CommitWriteOps()
{
	throw std::exception("Not implemented"); 
}


/////// Реализация RomInteractionInterface для взаимодействия по МКО

int MkoRomInterface::GetCommandTimeout(MkoRomInterface::Command_Timeout cmd)
{
	QString cmdKey;
	static SettingsManager config("Cometa", "СПО МКПА для БКУПИ");

	switch(cmd)
	{
	case Timeout_DataRd:
		cmdKey = "mkoflash_timeout_MkoDataRd";
		break;
	case Timeout_Command:
		cmdKey = "mkoflash_timeout_MkoCommand";
		break;
	case Timeout_RomOp:
		cmdKey = "mkoflash_timeout_MkoRomOp";
		break;
	default:
		throw std::invalid_argument("Invalid Command_Timeout value");
	};
	return config.GetInt(cmdKey, static_cast<int>(cmd));
};

void MkoRomInterface::PlainMessageOut(char* pMessage)
{
	CBKModuleDevice::newLog(pMessage);
};

bool MkoRomInterface::ClearOsBuf()
{
	// a stub
	return true;
};

bool MkoRomInterface::CleanChip()
{
	throw CBK_Err("Not implemented", -1);
};

bool MkoRomInterface::CleanSector(ULONG index)
{
	return true;
};

bool MkoRomInterface::BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW)
{
	return true;
};

bool MkoRomInterface::BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW)
{
	if (sizeW == 0)
	{
		MessageOut("Пропуск пустого блока 0x%X(+0x%X)", startAddr, sizeW * 4);
		return true;
	}
	startAddr = startAddr & ROM_ADDRESS_MASK; // fuck you submicron

	MessageOut("Запись блока по адресу 0x%X(+0x%X)", startAddr, sizeW * 4);

	ULONG endAddr=startAddr + sizeW * 4;
	if ((startAddr < ROM_ADDRESS_MIN) || (startAddr > ROM_ADDRESS_MAX))
		throw std::invalid_argument("ROM address must be in range (0x1FC80000..0x1FDFFFFF)!");

	RawDataBuf::Ptr dataCopy = RawDataBuf::Ptr(new RawDataBuf(startAddr));
	dataCopy->data.reserve(sizeW);
	std::copy(block, block + sizeW, std::back_inserter(dataCopy->data));

	rawDataBlocks.append(dataCopy);
	MessageOut("Данные добавлены в буфер");

	return true;
};

void MkoRomInterface::ProcessDataBlocks()
{
	for (auto it=rawDataBlocks.begin(); it!=rawDataBlocks.end(); ++it)
	{
		RawDataBuf* pBuf = it->get();
		MessageOut("Анализ блока @0x%X (+0x%X)", pBuf->address, pBuf->data.size() * 4);

		int startAddr = pBuf->address;
		int endAddr = pBuf->endAddress();

		int startSector = GetSectorByAddress(startAddr);
		if (startSector != GetSectorByAddress(endAddr))
		{
			bool looping = true;
			while (looping)
			{
				MessageOut("Разделение блока");
				int splitBound = (startAddr / ROM_SECTOR_SIZE + 1) * ROM_SECTOR_SIZE;
				if (splitBound > endAddr)
				{
					splitBound = endAddr;
					looping = false;
				}

				int partSize = splitBound - startAddr;
				MessageOut(" >> @0x%X + 0x%X", startAddr, partSize);
			
				MkoBuf part1(startAddr); 
				MkoBuf::Convert(pBuf->data.begin() + (startAddr - pBuf->address) / 4, 
					pBuf->data.begin() + (startAddr - pBuf->address) / 4 + partSize / 4, 
					part1.data);
				getSector(GetSectorByAddress(startAddr))->push_back(MkoBuf::Ptr(new MkoBuf(part1)));

				startAddr = splitBound; 
			}
		}
		else
		{
			MessageOut("Сохранение блока");
			getSector(startSector)->push_back(MkoBuf::Ptr(new MkoBuf(*pBuf)));
		}
	}

	std::for_each(processedDataBlocks.begin(), processedDataBlocks.end(), 
		[&](const tSectorDataPtr& pSectData)
		//[&](const tDataBatch::Iterator& it)
	{
		//tSectorDataPtr pSectData = it.value();
		MessageOut("Сортировка сегментов в секторах");
		std::sort(pSectData->begin(), pSectData->end(), 
			[](const MkoRomInterface::MkoBuf::Ptr& a, const MkoRomInterface::MkoBuf::Ptr& b)
			{
				return (a->address < b->address);
			});
	});
}

bool MkoRomInterface::CommitWriteOps()
{
	try
	{
		MessageOut("Обработка записываемых данных");
		ProcessDataBlocks();

		MessageOut("Запись данных");
		std::for_each(processedDataBlocks.begin(), processedDataBlocks.end(), 
			[&](const tSectorDataPtr& pSectData)
			//[&](const tDataBatch::Iterator& it)
		{
			//tSectorDataPtr pSectData = it.value();
			// Сброс
			// ВЫДАТЬ_ДИР([CMD_Reset], [])
			MessageOut("Сброс буфера");
			pOmniModule->SendDir(
				QVariantList() 
				<< CMD_Reset,
				QVariantList(), 
				GetCommandTimeout(Timeout_Command));

			std::for_each(pSectData->begin(), pSectData->end(), 
				[&](const MkoRomInterface::MkoBuf::Ptr& pBuf)
			{
				// Настройка буфера
				// ВЫДАТЬ_ДИР([CMD_SetupSegment, addr & 0xFFFF, (addr >> 16) & 0xFFFF], [])
				MessageOut("Конфигурация блока: 0x%X", pBuf->address);
				pOmniModule->SendDir(
					QVariantList() 
					<< CMD_SetupSegment 
					<< static_cast<unsigned short>(pBuf->address & 0xFFFF)
					<< static_cast<unsigned short>((pBuf->address & 0xFFFF0000) >> 16),
					QVariantList(), 
					GetCommandTimeout(Timeout_Command));

				// Выдача данных
				// ВЫДАТЬ_ДИР([CMD_AppendSegmentData, size], [])
				DWORD end, start = timeGetTime();
				MessageOut("Запись данных, таймут %d ms", GetCommandTimeout(Timeout_RomOp));
				MessageOut("Отправка данных: %d байт", pBuf->data.size() * 2);
				pOmniModule->SendBigData(
					CMD_AppendSegmentData,
					pBuf->data,
					GetCommandTimeout(Timeout_Command) * pBuf->data.size() / OMNIBUSModule::BIGDATA_BLOCK_SIZE);
				end = timeGetTime();

				MessageOut("Данные переданы, скорость %d байт/с", pBuf->data.size() * 2 * 1000 / (end - start));
			});

			// Команда на запись
			// ВЫДАТЬ_ДИР([CMD_WriteSector], [])
			pOmniModule->SendDir(
				QVariantList() 
				<< CMD_WriteSector,
				QVariantList(), 
				GetCommandTimeout(Timeout_RomOp));
		});
	}
	catch (const std::exception& ex)
	{
		MessageOut("Исключение: %s", QTextCodec::codecForName("CP1251")->fromUnicode(ex.what()));
		return false;
	}

	return true;
}

MkoRomInterface::tSectorDataPtr MkoRomInterface::getSector( int sectorId )
{
	auto sectorBlocksIt = processedDataBlocks.find(sectorId);
	if (sectorBlocksIt != processedDataBlocks.end())
		return *sectorBlocksIt;

	tSectorDataPtr ret = tSectorDataPtr(new tSectorData());
	processedDataBlocks[sectorId] = ret;
	return ret;
}

bool RestrictedMkoRomInterface::CleanSector(ULONG index)
{
	if (index == 7)
	{
		MessageOut("MKO: Пропуск сектора %d", index);
		return true;
	}
	return MkoRomInterface::CleanSector(index);
}

bool RestrictedMkoRomInterface::BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW)
{
	ULONG fixedStartAddr = startAddr & ROM_ADDRESS_MASK; // fuck you submicron

	ULONG s7Min, s7Max;
	GetSectorBounds(7, s7Min, s7Max);

	if (fixedStartAddr >= s7Min)
	{
		MessageOut("MKO: Пропуск блока @ 0x%X", startAddr);
		return true;
	}

	return MkoRomInterface::BlockWrite(block, startAddr, sizeW);
}

bool RestrictedPkoRomInterface::CleanSector(ULONG index)
{
	if (index != 7)
	{
		MessageOut("ПКО: Пропуск сектора %d", index);
		return true;
	}

	return PkoRomInterface::CleanSector(index);
}

bool RestrictedPkoRomInterface::BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW)
{
	ULONG fixedStartAddr = startAddr & ROM_ADDRESS_MASK; // fuck you submicron
	
	ULONG s7Min, s7Max;
	GetSectorBounds(7, s7Min, s7Max);

	if (fixedStartAddr < s7Min)
	{
		MessageOut("ПКО: Пропуск блока @ 0x%X", startAddr);
		return true;
	}

	return PkoRomInterface::BlockWrite(block, startAddr, sizeW);
}