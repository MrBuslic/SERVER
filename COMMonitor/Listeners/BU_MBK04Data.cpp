#include "BU_MBK04Data.h"
#include <boost/assign.hpp>

using namespace BU_Data;

void BU_MBK04Data_Listener::Commit(const OMNI_msg& mko_msg)
{
	if (mko_msg.addr != MBK04_Addr)
		return;

	unsigned short flag;
	switch (mko_msg.saddr)
	{
	case DATA_3:
		if (LatestTx == DATA_4)
			throw std::exception("Broken transmission (1)!");
		LatestTx = DATA_3;
		std::copy(mko_msg.words.begin(), mko_msg.words.end(), std::back_inserter(TxData));
		break;

	case DATA_4:
		if (LatestTx == DATA_3)
			throw std::exception("Broken transmission (2)!");
		LatestTx = DATA_4;
		std::copy(mko_msg.words.begin(), mko_msg.words.end(), std::back_inserter(TxData));
		break;

	case CONTROL:
		break;
		flag = static_cast<unsigned short>(mko_msg.words.at(0).toUInt());
		if (((LatestTx == DATA_3) && (flag != FLAG_DATA_3))
			|| ((LatestTx == DATA_4) && (flag != FLAG_DATA_4)))
		{
			throw std::exception("Broken transmission (3)!");
		}

		ProcessDataBlock();

		TxData.clear();
		LatestTx = ADDR_NONE;
	default:
		break;
	}
}

void BU_MBK04Data_Listener::ProcessDataBlock()
{
	// use TxData
	int rawCurrentBlockType = TxData.at(0).toUInt(); // UNCONFIRMED

	double currTime = 0.0;
	emit getTime(currTime);
	
	// FIXME: DIRTY
	DataArrayId currentBlockType = static_cast<DataArrayId>(rawCurrentBlockType);
	auto snapshotStorage = (*cbkData)[currentBlockType];
	
	auto newState = snapshotStorage->Add(currTime);
	newState->setData(currentBlockType, TxData);
}

static int BuildAddr(const unsigned char addr, const unsigned char saddr)
{
	return (addr << 8) | (saddr);
}

BU_MBK04Data_Listener::BU_MBK04Data_Listener( BU_Data::MkoStateStorage* _ptr ) 
	: cbkData(_ptr), LatestTx(ADDR_NONE)
{
	// FIXME: hedger: move to config
	try
	{
		m_arrayDataHolder.load("d://migrate//projects//env//ServerSide//mca_desc.xml");
	}
	catch (const std::exception& e)
	{
		// FIXME!
	}
	catch (...)
	{
	}
}
