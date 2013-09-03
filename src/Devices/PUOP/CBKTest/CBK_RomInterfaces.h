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
		CMD_EraseSector = 0x1,
		CMD_IsClear = 0x2,
		CMD_ResetBufferIndex = 0x3,
		CMD_GetBufferIndex = 0x4,
		CMD_AppendDataBuffer = 0x5,
		CMD_SetFlashOpAddr = 0x6,
		CMD_GetFlashOpAddr = 0x7,
		CMD_WriteFlashData = 0x8,
		CMD_ReadFlashData = 0x9
	};

	typedef QVector<byte> DATABUF;
	typedef QVector<unsigned short> MKOBUF;
	DATABUF ReceiveBlock(ULONG romAddress, ULONG sizeBytes);
	void SendBlock(const MKOBUF& data, ULONG startAddr, ULONG startBufferPos, ULONG bufferBlockSize);

	OMNIBUSModule* pOmniModule;
public:
	MkoRomInterface(OMNIBUSModule* pOmni) : pOmniModule(pOmni)
	{ };
 
	void PlainMessageOut(char* pMessage) override;
	bool ClearOsBuf()	override;
	bool CleanChip() override;
	bool CleanSector(ULONG index) override;
	bool BlockRead(ULONG *block, ULONG startAddr, ULONG sizeW) override;
	bool BlockWrite(ULONG *block, ULONG startAddr, ULONG sizeW) override;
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
};