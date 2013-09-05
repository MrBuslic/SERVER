#pragma once

#include "OMNIBUSModule.h"
#include "Rom.h"

class MkoRomInterface : public RomInteractionInterface
{
	static const int MKO_BLOCK_SIZE_BYTES = 64;
	static const int MKO_BLOCK_SIZE_DWORDS = MKO_BLOCK_SIZE_BYTES / 4;
	static const int KPA_MKO_ADDR = 1;
	static const int MKO_BLOCK_MAX_SHORTS = 256 * 1024 / 2;

	enum Command_Timeout
	{
		Timeout_DataRd = 5000,
		Timeout_Command = 6000,
		Timeout_RomOp = 150000,
	};
	int GetCommandTimeout(Command_Timeout cmd);

	enum Client_Subaddr
	{
		SAddr_DataRx = 0x5,
		SAddr_DataTx = 0x2
	};

	enum TPO_CommandWord
	{
		CMD_Reset = 0x10,
		CMD_SetupSegment = 0x11,
		CMD_AppendSegmentData = 0x12,
		CMD_WriteSector = 0x13
	};

	//typedef QVector<ULONG> tRawDataBuf;
	struct RawDataBuf
	{
		typedef std::shared_ptr<RawDataBuf> Ptr;

		RawDataBuf(ULONG startAddr) : address(startAddr) {};
		ULONG endAddress() const { return address + data.size() * 4 - 1; };

		QVector<ULONG> data;
		ULONG address;
	};

	typedef QList<RawDataBuf::Ptr> tRawDataBatch;

	//typedef QVector<unsigned short> tMkoBuf;
	struct MkoBuf
	{
		typedef std::shared_ptr<MkoBuf> Ptr;

		MkoBuf(ULONG startAddr) : address(startAddr) {};
		MkoBuf(const RawDataBuf& src) : address(src.address)
		{	
			Convert(src.data.begin(), src.data.end(), data);
		};

		static void Convert(const QVector<ULONG>::const_iterator begin, 
			const QVector<ULONG>::const_iterator end, 
			QVariantList& dest)
		{
			dest.reserve((end - begin) / 2);
			std::for_each(begin, end, 
				[&](ULONG dataLong)
			{
				dest.push_back(QVariant::fromValue(dataLong & 0xFFFF));
				dest.push_back(QVariant::fromValue((dataLong >> 16) & 0xFFFF));
			});
		}

		//QVector<unsigned short> data;
		QVariantList data;
		//QVector<unsigned short> data;
		ULONG address;
	};

	typedef QList<MkoBuf::Ptr> tSectorData;
	typedef std::shared_ptr<tSectorData> tSectorDataPtr;
	typedef QMap<int, tSectorDataPtr> tDataBatch;

	void ProcessDataBlocks();

	OMNIBUSModule* pOmniModule;

	tRawDataBatch rawDataBlocks;
	tDataBatch processedDataBlocks;
	tSectorDataPtr getSector(int sectorId);
public:
	MkoRomInterface(OMNIBUSModule* pOmni) : pOmniModule(pOmni)
	{ };
 
	void PlainMessageOut(char* pMessage) override;
	bool ClearOsBuf() override;
	bool CleanChip() override;
	bool CleanSector(ULONG index) override;
	bool BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
	bool CommitWriteOps() override;
};

class RestrictedMkoRomInterface : public MkoRomInterface
{
public:
	RestrictedMkoRomInterface(OMNIBUSModule* pOmni) : MkoRomInterface(pOmni)
	{ };
	bool CleanSector(ULONG index) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
};

class RestrictedPkoRomInterface : public PkoRomInterface
{
public:
	RestrictedPkoRomInterface(CPko* p_Pko, int vmNumber, bool doSpeedSwitch, LogProc p_LogProc)
		: PkoRomInterface(p_Pko, vmNumber, doSpeedSwitch, p_LogProc) {};
	bool CleanSector(ULONG index) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
};

class DummyRomInterface : public RomInteractionInterface
{
	void PlainMessageOut(char* pMessage) override;
	bool ClearOsBuf() override;
	bool CleanChip() override;
	bool CleanSector(ULONG index) override;
	bool BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
	bool CommitWriteOps() override;
};