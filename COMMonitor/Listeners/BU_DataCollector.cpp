#include "BU_DataCollector.h"
#include <boost/assign.hpp>

using namespace BU_Data;

static int BuildAddr(const unsigned char addr, const unsigned char saddr)
{
	return (addr << 8) | (saddr);
}

BU_MkoData_Listener::BlocksDescrMap BU_MkoData_Listener::s_msgMap = boost::assign::map_list_of
	// Чтение из УКП
	(BuildAddr(27, 2),  BU_MkoData_Listener::BlockDescr(M5, true, 1,  31, 0))
	(BuildAddr(27, 5),  BU_MkoData_Listener::BlockDescr(M6, true, 20, 32, 0))
	(BuildAddr(27, 6),  BU_MkoData_Listener::BlockDescr(M7, true, 1,  14, 0))
	(BuildAddr(27, 7),  BU_MkoData_Listener::BlockDescr(M8, true, 7,  32, 28))

	// Чтение из БАО-В
	(BuildAddr(10, 5),  BU_MkoData_Listener::BlockDescr(M14, true, 3,  28, 0))
	(BuildAddr(10, 6),  BU_MkoData_Listener::BlockDescr(M15, true, 15, 22, 0))
	(BuildAddr(10, 7),  BU_MkoData_Listener::BlockDescr(M16, true, 2,  29, 0))
	
	// Запись в УКП
	(BuildAddr(27, 8),  BU_MkoData_Listener::BlockDescr(UKP_NAVIG,   false, 1, 17, 0))
	(BuildAddr(27, 9),  BU_MkoData_Listener::BlockDescr(UKP_ORIENT,  false, 1, 32, 0))
	(BuildAddr(27, 11), BU_MkoData_Listener::BlockDescr(UKP_VREMYA,  false, 1, 5, 0))
	(BuildAddr(27, 12), BU_MkoData_Listener::BlockDescr(UKP_UPR_INF, false, 1, 3, 0))
	(BuildAddr(27, 13), BU_MkoData_Listener::BlockDescr(UKP_MCI,     false, 1, 32, 0))
	// Массив приходит в 2 сообщениях по 2 п/а, по одному в каждый
	(BuildAddr(27, 14), BU_MkoData_Listener::BlockDescr(UKP_KORR,    false, 2, 32, 0))
	(BuildAddr(27, 15), BU_MkoData_Listener::BlockDescr(UKP_KORR,    false, 2, 15, 0));

void BU_MkoData_Listener::Commit(const OMNI_msg& mko_msg)
{
	int addrCode = BuildAddr(mko_msg.addr, mko_msg.saddr);
	auto it = s_msgMap.find(addrCode);
	if (it == s_msgMap.end())
		return; // no matching address in list

	BlockDescr currentBlockDescr = it->second;

	if (std::get<1>(currentBlockDescr) != mko_msg.receive)
		return; // запись-чтение

	DataArrayId blockId = std::get<0>(currentBlockDescr);
	if ((currentBlockType != DATA_DUMMY) && (blockId != currentBlockType))
	{
		// внезапно пришёл фрагмент до ожидаемого конца текущего блока
		// TODO: emit warning/error
		ProcessCollectedBlock();
	}

	currentBlockType = blockId;
	std::copy(mko_msg.words.begin(), mko_msg.words.end(),
		std::back_inserter(currentData)); // добавляем данные

	int totalMsgCount = std::get<2>(currentBlockDescr);
	if (std::get<4>(currentBlockDescr) != 0)
		++totalMsgCount;

	if (++currentBlockPartIdx == totalMsgCount) // счётчик сообщений совпал
	{
		ProcessCollectedBlock();
		currentBlockType = DATA_DUMMY;
	}
}

void BU_MkoData_Listener::ProcessCollectedBlock()
{
	// use currentBlockType + currentData
	auto snapshotStorage = (*pDataSrc)[currentBlockType];

	double currTime = 0.0;
	emit getTime(currTime);

	auto newState = snapshotStorage->Add(currTime);
	newState->setData(currentBlockType, currentData);

	currentData.clear();
	currentBlockPartIdx = 0;
}

BU_MkoData_Listener::BU_MkoData_Listener( BU_Data::MkoArraysHolder* dataSrc )
	:	currentBlockType(DATA_DUMMY), currentBlockPartIdx(0), pDataSrc(dataSrc)
{	}

