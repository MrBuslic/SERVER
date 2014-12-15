#include "BU_MkoData.h"
#include <boost/assign.hpp>

using namespace BU_Data;

static int BuildAddr(const unsigned char line, const unsigned char addr, const unsigned char saddr)
{
	return (line << 16) | (addr << 8) | (saddr);
}

BU_MkoData_Listener::BlocksDescrMap BU_MkoData_Listener::s_msgMap = boost::assign::map_list_of
	// Чтение из УКП
	(BuildAddr(0, 27, 2),  BU_MkoData_Listener::BlockDescr(M5, true, 1,  31, 0))
	(BuildAddr(0, 27, 5),  BU_MkoData_Listener::BlockDescr(M6, true, 20, 32, 0))
	(BuildAddr(0, 27, 6),  BU_MkoData_Listener::BlockDescr(M7, true, 1,  14, 0))
	(BuildAddr(0, 27, 3),  BU_MkoData_Listener::BlockDescr(M8, true, 7,  32, 28))
	
	(BuildAddr(0, 27, 7),  BU_MkoData_Listener::BlockDescr(UKP_MIRPK, true, 1,  27, 0))

	// Чтение из БАО-В
	(BuildAddr(0, 10, 5),  BU_MkoData_Listener::BlockDescr(M14, true, 3,  28, 0))
	(BuildAddr(0, 10, 6),  BU_MkoData_Listener::BlockDescr(M15, true, 15, 22, 0))
	(BuildAddr(0, 10, 7),  BU_MkoData_Listener::BlockDescr(M16, true, 2,  29, 0))
	
	// Чтение из АСН
	(BuildAddr(1, 3, 9),   BU_MkoData_Listener::BlockDescr(ASN_NAVIG, true, 1,  30, 0))

	// Запись в УКП
	(BuildAddr(0, 27, 8),  BU_MkoData_Listener::BlockDescr(UKP_NAVIG,   false, 1, 17, 0))
	(BuildAddr(0, 27, 9),  BU_MkoData_Listener::BlockDescr(UKP_ORIENT,  false, 1, 32, 0))
	(BuildAddr(0, 27, 11), BU_MkoData_Listener::BlockDescr(UKP_VREMYA,  false, 1, 5, 0))
	(BuildAddr(0, 27, 12), BU_MkoData_Listener::BlockDescr(UKP_UPR_INF, false, 1, 3, 0))
	(BuildAddr(0, 27, 13), BU_MkoData_Listener::BlockDescr(UKP_MCI,     false, 1, 32, 0))
	// Массив приходит в 2 сообщениях по 2 п/а, по одному в каждый
	(BuildAddr(0, 27, 14), BU_MkoData_Listener::BlockDescr(UKP_KORR,    false, 2, 32, 0))
	(BuildAddr(0, 27, 15), BU_MkoData_Listener::BlockDescr(UKP_KORR,    false, 2, 15, 0));

void BU_MkoData_Listener::Commit(const OMNI_msg& mko_msg)
{
	int addrCode = BuildAddr(static_cast<unsigned char>(mko_msg.chan), 
		static_cast<unsigned char>(mko_msg.addr), 
		static_cast<unsigned char>(mko_msg.saddr));

	auto it = s_msgMap.find(addrCode);
	if (it == s_msgMap.end())
		return; // для этого сообщения нет подходящего массива

	BlockDescr currentBlockDescr = it->second;

	if (std::get<1>(currentBlockDescr) != mko_msg.receive)
		return; // запись-чтение

	QString errMsg;
	DataArrayId blockId = std::get<0>(currentBlockDescr);
	if ((currentBlockType != DATA_DUMMY) && (blockId != currentBlockType))
	{
		// внезапно пришёл фрагмент до ожидаемого конца текущего блока
		// TODO: emit warning/error
		errMsg = QString("BU_MkoData_Listener: Зафиксирован фрагмент массива %1 до ожидаемого конца массива %2!\n")\
			.arg(static_cast<int>(blockId))\
			.arg(static_cast<int>(currentBlockType));
		errMsg += ProcessCollectedBlock();
	}

	currentBlockType = blockId;
	std::copy(mko_msg.words.begin(), mko_msg.words.end(),
		std::back_inserter(currentData)); // добавляем данные

	int totalMsgCount = std::get<2>(currentBlockDescr);
	if (std::get<4>(currentBlockDescr) != 0)
		++totalMsgCount;

	if (++currentBlockPartIdx >= totalMsgCount) 
	{
		// счётчик сообщений совпал или больше (если вывалились из предыдущей обработки)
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
