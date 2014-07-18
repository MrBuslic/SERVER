#include "BU_MBK04Data.h"
#include <boost/assign.hpp>

#include "ResManager.h"

using namespace BU_Data;

const unsigned short BU_MBK04Data_Listener::M1_TimeStamp_ArrayId = MArrayReader::BuildMessageId(30, 2, 1);

BU_MBK04Data_Listener::BU_MBK04Data_Listener( BU_Data::MBK04ArraysHolder* _ptr, 
	MonitorServicesInterface* _pService )
	: m_mbk04Data(_ptr), LatestTx(ADDR_NONE), MonitorServicesConsumer(_pService), timeAnchor(-1)
{ }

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
			ProcessDataBlock(mko_msg.words);
			break;

		case DATA_4:
			if (LatestTx == DATA_3)
				throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: Передача на 3 п/а не покрыта квитанцией!");
			LatestTx = DATA_4;
			ProcessDataBlock(mko_msg.words);
			break;

		case CONTROL:
			flag = static_cast<unsigned short>(mko_msg.words.at(0).toUInt());
			if (((LatestTx == DATA_3) && (flag != FLAG_DATA_3))
				|| ((LatestTx == DATA_4) && (flag != FLAG_DATA_4)))
			{
				throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: Квитанция не соответствует подадресу!");
			}
			LatestTx = ADDR_NONE;

		default:
			break;
		}
	}
	catch (const std::exception&)
	{
		LatestTx = ADDR_NONE;
		throw;
	}

}

void BU_MBK04Data_Listener::extractTimestamp(const QVariantList& fullBlock)
{
		assert(fullBlock.at(0).toUInt() == M1_TimeStamp_ArrayId);
		// 1ый элемент после ИД массива - номер шага БВ
		timeAnchor = static_cast<unsigned short>(fullBlock.at(1).toUInt());

		AddDebugLog(QString("BU_MBK04Data_Listener: новый шаг БВ = %1").arg(timeAnchor));
}

void BU_MBK04Data_Listener::ProcessDataBlock(const QVariantList& TxData)
{
	// use TxData
	if (TxData.size() != 32)
		throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: размер сообщения не равен 32 словам");

	if (!m_arrayDataHolder.isLoaded())
		throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: не загружен файл конфигурации (mca_desc.xml)");

	// 0 слово - идентификатор
	unsigned short rawCurrentBlockID = static_cast<unsigned short>(TxData.at(0).toUInt());
	AddDebugLog(QString("BU_MBK04Data_Listener: Идентификатор сообщения = 0x%1 (%2)")\
		.arg(rawCurrentBlockID, 4, 16, QChar('0'))\
		.arg(QString::fromStdString(MArrayReader::GetMessageName(rawCurrentBlockID))));

	if (rawCurrentBlockID == M1_TimeStamp_ArrayId)
	{
		extractTimestamp(TxData);
	}

	const MArrayReader::MessageInfo& blockDescr = m_arrayDataHolder.getInfo(rawCurrentBlockID);

	int arrayId = std::get<0>(blockDescr);
	int msgNum = std::get<1>(blockDescr);
	int validWords = std::get<2>(blockDescr);
	if (validWords > 31)
		throw std::logic_error("BU_MBK04Data_Listener: Больше 31 слова в описании идентификатора");

	BU_Data::DataArrayId buArrayId = static_cast<BU_Data::DataArrayId>(arrayId);

	BU_Data::BuDataArray dataPart;
	std::copy(TxData.begin() + 1, TxData.begin() + validWords + 1,
		std::back_inserter(dataPart));

	AddDebugLog(QString("BU_MBK04Data_Listener: обработка сообщения с кодом = 0x%1 (%2), это массив %3, "\
													 "номер сообщения = %4, число СД = %5, для дискрета БВ №%6")\
									.arg(rawCurrentBlockID, 4, 16, QChar('0'))
									.arg(QString::fromStdString(MArrayReader::GetMessageName(rawCurrentBlockID)))
									.arg(NameResolver::GetName(buArrayId))
									.arg(msgNum)
									.arg(validWords)
									.arg(timeAnchor));

	auto snapshotStorage = (*m_mbk04Data)[buArrayId];

	// преобразуем номер дискрета в значение времни, в секундах, внутри этого дискрета
	StateSnapshotBase::tOnboardTime referenceTime = timeAnchor * 4 + 0.5;

	MBK04MArraySnapshot::Ptr statePtr = snapshotStorage->Get(referenceTime);
	if (statePtr == nullptr)
	{
		statePtr = snapshotStorage->Add(referenceTime);
		statePtr->initialize(&m_arrayDataHolder, buArrayId);

		if (msgNum == 0) // пришёл первый фрагмент массива в данном дискрете
		{
			AddDebugLog(QString("BU_MBK04Data_Listener: начало массива %1 для дискрета №%2")
				.arg(NameResolver::GetName(buArrayId)).arg(timeAnchor));
		}
		else // приходит "хвост" массива, начала в данном дискрете не видели - ошибка
		{
			AddDebugLog(QString("BU_MBK04Data_Listener: ОШИБКА: начало массива %1 пропущено в дискрете №%2!")
				.arg(NameResolver::GetName(buArrayId)).arg(timeAnchor));
		}
	}
	else
	{
		if (msgNum == 0) // повторно пришёл первый элемент массива в дискрете
		{
			AddDebugLog(QString("BU_MBK04Data_Listener: ОШИБКА: ПОВТОРНАЯ ПЕРЕДАЧА НАЧАЛА МАССИВА %1 в дискрете №%2, перезапись сохранённых данных")
					.arg(NameResolver::GetName(buArrayId)).arg(timeAnchor));
		}
	}

	if (statePtr == nullptr) // печаль и огорчение
		throw BU_MBK04Data_Exception("BU_MBK04Data_Listener: не удалось создать снимок массива");

	AddDebugLog(QString("BU_MBK04Data_Listener: добавление фрагмента в массив %1 в дискрете №%2")\
		.arg(NameResolver::GetName(buArrayId)).arg(timeAnchor));
	statePtr->setDataPart(msgNum, dataPart);

	//QString logMsg = QString("BU_MBK04Data_Listener: array = %1, msgNum = %2 (%3 words) @ time = %4")\
	//	.arg(NameResolver::GetName(buArrayId)).arg(msgNum).arg(dataPart.length()).arg(currentTime);
	//pService->AppendToLog(QVariantList() << logMsg, ClientMessage::msgDebugLogging);
}

void BU_MBK04Data_Listener::loadConfig( const std::string& path )
{
	m_arrayDataHolder.load(path);
}

void BU_MBK04Data_Listener::loadConfig()
{
	auto rl = ResourceLoader();

	const char* pDataRes = static_cast<const char*>\
		(rl.GetResourcePtr(L"IDR_FRAME_FORMAT", L"FRAME_FORMAT"));
	if (!pDataRes)
		throw std::runtime_error("FRAME_FORMAT is missing!");

	int size = rl.GetResourceSize(L"IDR_FRAME_FORMAT", L"FRAME_FORMAT") / sizeof(char);

	std::stringstream dataStream;
	dataStream.write(pDataRes, size);

	m_arrayDataHolder.load(dataStream);
}
