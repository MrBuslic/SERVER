#include "BU_MBK04Data.h"
#include <boost/assign.hpp>

using namespace BU_Data;

void BU_MBK04Data_Listener::Commit(const OMNI_msg& mko_msg)
{
	if (mko_msg.addr != MBK04_Addr)
		return;

	unsigned short flag;
	try
	{
		switch (mko_msg.saddr)
		{
		case DATA_3:
			if (LatestTx == DATA_4)
				throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: Передача на 4 п/а не покрыта квитанцией!");
			LatestTx = DATA_3;
			TxData = mko_msg.words;
			break;

		case DATA_4:
			if (LatestTx == DATA_3)
				throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: Передача на 3 п/а не покрыта квитанцией!");
			LatestTx = DATA_4;
			TxData = mko_msg.words;
			break;

		case CONTROL:
			flag = static_cast<unsigned short>(mko_msg.words.at(0).toUInt());
			if (((LatestTx == DATA_3) && (flag != FLAG_DATA_3))
				|| ((LatestTx == DATA_4) && (flag != FLAG_DATA_4)))
			{
				throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: Квитанция не соответствует подадресу!");
			}

			ProcessDataBlock();
			TxData.clear();
			LatestTx = ADDR_NONE;

		default:
			break;
		}
	}
	catch (const std::exception&)
	{
		TxData.clear();
		LatestTx = ADDR_NONE;
		throw;
	}

}

void BU_MBK04Data_Listener::ProcessDataBlock()
{
	// use TxData
	if (TxData.size() != 32)
		throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: размер сообщения не равен 32 словам");

	if (!m_arrayDataHolder.isLoaded())
		throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: не загружен файл конфигурации (mca_desc.xml)");

	// 0 слово - идентификатор
	unsigned short rawCurrentBlockID = static_cast<unsigned short>(TxData.at(0).toUInt());
	const MArrayReader::MessageInfo& blockDescr = m_arrayDataHolder.getInfo(rawCurrentBlockID);

	int arrayId = std::get<0>(blockDescr);
	int msgNum = std::get<1>(blockDescr);
	int validWords = std::get<2>(blockDescr);
	if (validWords >= 32)
		throw std::logic_error("Больше 32 слов в описании идентификатора");

	BU_Data::DataArrayId buArrayId = static_cast<BU_Data::DataArrayId>(arrayId);

	BU_Data::BuDataArray dataPart;
	std::copy(TxData.begin() + 1, TxData.begin() + validWords + 1,
		std::back_inserter(dataPart));

	if (dataPart.size() != validWords)
		throw std::logic_error("Несовпадение числа слов в блоке с ожидаемым");

	double currentTime = pService->GetTime();

	auto snapshotStorage = (*m_mbk04Data)[buArrayId];

	MBK04MArraySnapshot::Ptr statePtr;
	QString msg;

	if (msgNum == 0) // мы поймали начало нового блока, заводим под него место
	{
		statePtr = snapshotStorage->Add(currentTime);
		statePtr->initialize(&m_arrayDataHolder, buArrayId);
	}
	else 
		statePtr = snapshotStorage->Get(currentTime);

	if (statePtr == nullptr) // печаль и огорчение
		throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: Начало блока потеряно");

	statePtr->setDataPart(msgNum, dataPart);

	QString logMsg = QString("BU_MBK04Data_Listener: array = %1, msgNum = %2 (%3 words) @ time = %4")\
		.arg(NameResolver::GetName(buArrayId)).arg(msgNum).arg(dataPart.length()).arg(currentTime);

	pService->AppendToLog(QVariantList() << logMsg, ClientMessage::msgDebugLogging);
	//throw ListenerMessage(.toLocal8Bit());
}

BU_MBK04Data_Listener::BU_MBK04Data_Listener( BU_Data::MBK04ArraysHolder* _ptr, 
	MonitorServicesInterface* _pService )
	: m_mbk04Data(_ptr), LatestTx(ADDR_NONE), MonitorServicesConsumer(_pService)
{ }

void BU_MBK04Data_Listener::loadConfig( const std::string& path )
{
	m_arrayDataHolder.load(path);
}
