#include "BU_MkoData.h"
#include <boost/assign.hpp>

using namespace BU_Data;

static int BuildAddr(const unsigned char line, const unsigned char addr, const unsigned char saddr)
{
	return (line << 16) | (addr << 8) | (saddr);
}

#include "../generated/BUArray_lineparms.hpp"

void BU_MkoData_Listener::Commit(const OMNI_msg::SPtr& mko_msg)
{
	int addrCode = BuildAddr(static_cast<unsigned char>(mko_msg->chan), 
		static_cast<unsigned char>(mko_msg->addr), 
		static_cast<unsigned char>(mko_msg->saddr));

	auto it = s_msgMap.find(addrCode);
	if (it == s_msgMap.end())
		return; // для этого сообщения нет подходящего массива

	BlockDescr currentBlockDescr = it->second;

	if (std::get<1>(currentBlockDescr) != mko_msg->receive)
		return; // запись-чтение

	// если не было получено ОС, не обрабатываем это сообщение
	// т.к. когда нет ОС, фрагменты идут по несколько раз 
	if (mko_msg->noReply)
		return; 

	QString errMsg;
	DataArrayId blockId = std::get<0>(currentBlockDescr);
	if ((currentBlockType != DATA_DUMMY) && (blockId != currentBlockType))
	{
		// внезапно пришёл фрагмент до ожидаемого конца текущего блока
		// TODO: emit warning/error
		errMsg = QString("BU_MkoData_Listener: Зафиксирован фрагмент массива %1 до ожидаемого конца массива %2!\n")\
			.arg(NameResolver::GetName(blockId))\
			.arg(NameResolver::GetName(currentBlockType));
		errMsg += ProcessCollectedBlock();
	}

	currentBlockType = blockId;
	std::copy(mko_msg->words.begin(), mko_msg->words.end(),
		std::back_inserter(currentData)); // добавляем данные

	int totalMsgCount = std::get<2>(currentBlockDescr);

	if (++currentBlockPartIdx >= totalMsgCount) 
	{
		// счётчик сообщений совпал или больше 
		// (если вывалились из предыдущей обработки или массив УКП_КОРР из 2 частей)

		int desiredArrLen = std::get<3>(currentBlockDescr);
		if (currentData.length() != desiredArrLen)
		{
			errMsg += QString("BU_MkoData_Listener: неожиданная длина массива %1, ожидалось %2 СД, собрано %3 СД\n")\
				.arg(NameResolver::GetName(currentBlockType)).arg(desiredArrLen).arg(currentData.length());
		}

		errMsg += ProcessCollectedBlock();
		currentBlockType = DATA_DUMMY;
	}

	if (!errMsg.isEmpty())
		AddDebugLog(errMsg);
}

QString BU_MkoData_Listener::ProcessCollectedBlock()
{
	// use currentBlockType + currentData
	auto snapshotStorage = (*pDataSrc)[currentBlockType];

	double currentTime = pService->GetTime();

	/*if (currentTime < 1.0) // БВ ещё не пошло
		throw std::runtime_error(
		QString("BU_MkoData_Listener: ошибка получения метки времени при сохранеии массива с ID=%1 (%2 слов)")\
			.arg(static_cast<int>(currentBlockType))\
			.arg(currentData.length())\
		.toLocal8Bit());*/

	for (auto it = receivers.constBegin(), listEnd = receivers.constEnd(); it != listEnd; ++it)
	{
		try
		{
			(*it)->ProcessArray(currentBlockType, currentTime, currentData);
		}
		catch (const std::exception& e)
		{
			AddDebugLog(QString("BU_MkoData_Listener: ошибка в обработчике массива: %1")\
				.arg(e.what()).toLocal8Bit());
		}
		catch (...)
		{
			AddDebugLog(QString("BU_MkoData_Listener: неизвестная ошибка в обработчике массива!")\
				.toLocal8Bit());
		}
	}


	auto newState = snapshotStorage->Add(currentTime);
	newState->setData(currentBlockType, currentData);

	QString msg = QString("BU_MkoData_Listener: сохранён массив %1 (%2 СД) @ время = %3 s (дискрет №%4)\n")\
		.arg(NameResolver::GetName(currentBlockType)).arg(currentData.length()).arg(currentTime)\
		.arg(static_cast<int>(currentTime) / 4);

	currentData.clear();
	currentBlockPartIdx = 0;

	return msg;
}

BU_MkoData_Listener::BU_MkoData_Listener( BU_Data::MkoArraysHolder* dataSrc,
	MonitorServicesInterface* _pService)
	: currentBlockType(DATA_DUMMY), currentBlockPartIdx(0), pDataSrc(dataSrc),
	MonitorServicesConsumer(_pService)
{	}

void BU_MkoData_Listener::RegisterListener(BU_MkoData_ArrayReceiver* pReceiver)
{
	receivers.append(pReceiver);
}
