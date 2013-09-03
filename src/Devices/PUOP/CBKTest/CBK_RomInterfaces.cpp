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

MkoRomInterface::DATABUF MkoRomInterface::ReceiveBlock(ULONG romAddress, ULONG sizeBytes)
{
	//OutputDebugStringA(QString("In ReceiveBlock(%1, %2)")
	//	.arg(romAddress).arg(sizeBytes).toLocal8Bit());

	if ((sizeBytes > 64) || (sizeBytes < 1) || ((sizeBytes % 4) != 0))
		throw std::invalid_argument("Byte count must be in range(1..64) and multiple by 4!");

	DATABUF res;
	res.reserve(sizeBytes);

	OMNI_Abonent* abonent = pOmniModule->getDefaultAbonent((**pOmniModule)->getSourceChannel());
	if(!abonent)
		throw std::exception("Не настроен режим ОУ МКПА");

	pOmniModule->SendDir(
		QVariantList() 
		<< CMD_SetFlashOpAddr 
		<< static_cast<unsigned short>(romAddress & 0xFFFF)
		<< static_cast<unsigned short>((romAddress & 0xFFFF0000) >> 16),
		QVariantList(), 
		GetCommandTimeout(Timeout_Command));

	pOmniModule->SendDir(
		QVariantList() 
		<< CMD_ReadFlashData 
		<< static_cast<unsigned short>(sizeBytes),
		QVariantList(), 
		GetCommandTimeout(Timeout_Command));

	int readTimeout = GetCommandTimeout(Timeout_DataRd);
	auto dataReceiver = boost::shared_ptr<BaseWaiter>(new BaseWaiter(readTimeout));
	abonent->add_listener(
		SAddr_DataRx, 
		boost::shared_polymorphic_cast<Listener, BaseWaiter>(dataReceiver));

	abonent->read_data(SAddr_DataRx);
	QVariantList rx = dataReceiver->get_data();
	if (rx.length() != sizeBytes / 2)
		throw CBK_Err(QString("Получен неверный блок данных (ожидалось %1 байт, пришло %2 слов)").
		arg(sizeBytes).arg(rx.length()).toLocal8Bit(), 0);

	std::for_each(rx.begin(), rx.end(), 
		[&res](const QVariant& var)
			{
				res.push_back(var.toInt() & 0xFF);
				res.push_back((var.toInt() & 0xFF00) >> 8);
			}
	);

	//OutputDebugStringA(QString("Got %1 bytes")
	//	.arg(res.size()).toLocal8Bit());

	return res;
}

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
	/*
		стираем сектор:
		ВЫДАТЬ_ДИР([0x01, SectorIndex], []);
		(>= 20 сек) 
	*/
	if ((index < 0) || (index > 7))
		return false;

	pOmniModule->SendDir(
		QVariantList() << CMD_EraseSector << static_cast<unsigned short>(index), 
		QVariantList(), 
		GetCommandTimeout(Timeout_RomOp));

	return true;
};

bool MkoRomInterface::BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW)
{
  /*
    установить адрес чтения/записи во флеш
      ВЫДАТЬ_ДИР([0x06, LowAddrPart, HighAddrPart], []);
      адрес должен лежать в диапазоне флеша под СПО (сектора 2..7, адреса с 0x1FC80000 по 0x1FDFFFFF)

    чтение блока данных их флеша (адрес - текущий указанный адрес во флеше)
      (размер блока от 4 до 64 байт, кратно 4)
      ВЫДАТЬ_ДИР([0x09, BlockSize], []);
      на 5 подадрес выдает блок данных

	*/

	startAddr = startAddr & 0x1FFFFFFF; // fuck you submicron

	MessageOut("Чтение блока по адресу 0x%X (0x%d байт)", startAddr, sizeW * 4);

	ULONG endAddr=startAddr + sizeW * 4;
	if ((startAddr < 0x1FC80000) || (startAddr > 0x1FDFFFFF))
		throw std::invalid_argument("ROM address must be in range (0x1FC80000..0x1FDFFFFF)!");

	if ((sizeW < 0) || (sizeW > CRomChip::getSectorSize()))
		throw std::invalid_argument("Block size must be less than sector size");

	DATABUF data;
	data.reserve(sizeW * 4);

	// вычитывание блоков по 64 байта, потом дочитывание "хвоста"
	//for (int blocksRead=0; blocksRead < sizeW / MKO_BLOCK_SIZE_DWORDS; blocksRead += MKO_BLOCK_SIZE_DWORDS)
	for (ULONG currentAddr=startAddr; currentAddr < endAddr; currentAddr += MKO_BLOCK_SIZE_BYTES)
	{
		//ULONG currentAddr = startAddr + blocksRead * MKO_BLOCK_SIZE_DWORDS;
		ULONG blockSize = endAddr - currentAddr;
		assert(blockSize > 0);
		if (blockSize > 64)
			blockSize = 64;
			
		MessageOut("...0x%X (0x%d)", currentAddr, blockSize);

	 	DATABUF newBlock = ReceiveBlock(currentAddr, blockSize);
		std::copy(newBlock.begin(), newBlock.end(), std::back_inserter(data));
	};

	assert(data.size() == sizeW * 4);;

	std::copy(data.begin(), data.end(), reinterpret_cast<char*>(block));
	return true;
};

void MkoRomInterface::SendBlock(const MKOBUF& data, ULONG startAddr, ULONG startBufferPos, ULONG bufferBlockSize)
{
	MessageOut("Настройка передаваемого блока");
	//MessageOut("Setting address");
	if (startBufferPos + bufferBlockSize > data.size())
		throw std::invalid_argument("Ошибка формирования буфера записи");

	pOmniModule->SendDir(
		QVariantList() 
		<< CMD_SetFlashOpAddr 
		<< static_cast<unsigned short>(startAddr & 0xFFFF)
		<< static_cast<unsigned short>((startAddr >> 16) & 0xFFFF),
		QVariantList(), 
		GetCommandTimeout(Timeout_Command));

	//MessageOut("Resetting buffer index");
	pOmniModule->SendDir(
		QVariantList() << CMD_ResetBufferIndex,
		QVariantList(), 
		GetCommandTimeout(Timeout_Command));

	// Отправка данных 
	MessageOut("Передача данных");
	DWORD prevStamp = timeGetTime();
	for (int currentWordOffset = startBufferPos; currentWordOffset < startBufferPos + bufferBlockSize; currentWordOffset += 32)
	{
		static const int SPEED_REPORT_BLOCK_SIZE = (32 * 32); // every 1 kB
		if ((currentWordOffset > 0) && (currentWordOffset % SPEED_REPORT_BLOCK_SIZE == 0))
		{
			double timePassed = static_cast<double>(timeGetTime() - prevStamp) / 1000;
			MessageOut("Передача: %d%%, скорость=%d байт/с", 
				currentWordOffset * 100 / data.size(), 
				static_cast<int>(SPEED_REPORT_BLOCK_SIZE / timePassed));
			prevStamp = timeGetTime();
		}
		ULONG blockSizeWords = data.size() - currentWordOffset;
		assert(blockSizeWords > 0);
		if (blockSizeWords > 32)
			blockSizeWords = 32;

		//MessageOut("...0x%X (0x%x words)", currentWordOffset, blockSizeWords);

		QVariantList tmp;
		tmp.reserve(blockSizeWords);
		std::copy(data.begin() + currentWordOffset, data.begin() + currentWordOffset + blockSizeWords, std::back_inserter(tmp));

		pOmniModule->SendDir(
			QVariantList() 
			<< CMD_AppendDataBuffer 
			<< static_cast<unsigned short>(blockSizeWords * 2),
			tmp, 
			GetCommandTimeout(Timeout_Command)
			);
	};

	MessageOut("Выдача команды на запись");
	// Команда на запись
	pOmniModule->SendDir(
		QVariantList() << CMD_WriteFlashData,
		QVariantList(), 
		GetCommandTimeout(Timeout_RomOp));
}

bool MkoRomInterface::BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW)
{
/*
    установить адрес чтения/записи во флеш
      ВЫДАТЬ_ДИР([0x06, LowAddrPart, HighAddrPart], []);
      адрес должен лежать в диапазоне флеша под СПО (сектора 2..7, адреса с 0x1FC80000 по 0x1FDFFFFF)

    обнулить индекс приемного буфера СПО
      ВЫДАТЬ_ДИР([0x03], []);
     	(
      сформировать блок в 32 слова (МКО)
        
      добавить блок данных в буфер данных СПО
        ВЫДАТЬ_ДИР([0x05, BlockSize], []);
        (данные считываются с 2 подадреса КПА (от 4 до 64 байт, кратно 4))
			)
    запись блока данных во флеш
      ВЫДАТЬ_ДИР([0x08], []);
      (>= 20 сек) 
*/
	startAddr = startAddr & 0x1FFFFFFF; // fuck you submicron

	MessageOut("Запись блока по адресу 0x%X (0x%d байт)", startAddr, sizeW * 4);

	ULONG endAddr=startAddr + sizeW * 4;
	if ((startAddr < 0x1FC80000) || (startAddr > 0x1FDFFFFF))
		throw std::invalid_argument("ROM address must be in range (0x1FC80000..0x1FDFFFFF)!");

	if ((sizeW < 0) || (sizeW > CRomChip::getSectorSize()))
		throw std::invalid_argument("Block size must be less than sector size");

	// Подготовка данных для передачи по МКО

	MKOBUF allData;
	allData.reserve(sizeW * 2);

	std::for_each(block, block + sizeW, 
		[&allData](ULONG dataLong)
	{
		allData.push_back(dataLong & 0xFFFF);
		allData.push_back((dataLong >> 16) & 0xFFFF);	 // TODO: проверить очерёдность
	});

	assert(allData.size() == sizeW * 2);

	// Выдача команд

	for (ULONG blockOffset = 0; blockOffset < allData.size(); blockOffset += MKO_BLOCK_MAX_SHORTS)
	{
		ULONG remainingDataSize = allData.size() - blockOffset;
		SendBlock(allData, startAddr + blockOffset, blockOffset, 
			remainingDataSize > MKO_BLOCK_MAX_SHORTS ? MKO_BLOCK_MAX_SHORTS : remainingDataSize);
	}

	return true;
};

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
	ULONG fixedStartAddr = startAddr & 0x1FFFFFFF; // fuck you submicron

	if (fixedStartAddr >= 0x1FDD0000)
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
	ULONG fixedStartAddr = startAddr & 0x1FFFFFFF; // fuck you submicron

	if (fixedStartAddr < 0x1FDD0000)
	{
		MessageOut("ПКО: Пропуск блока @ 0x%X", startAddr);
		return true;
	}

	return PkoRomInterface::BlockWrite(block, startAddr, sizeW);
}