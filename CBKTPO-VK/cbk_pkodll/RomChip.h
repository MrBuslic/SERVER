////////////////////////////////////////////////////////////////////
// RomChip.h

#ifndef _ROM_CHIP_H_
#define _ROM_CHIP_H_

#if defined(CBKPKO_DLL) // inside DLL
#   define CBKPKO_API   __declspec(dllexport)
#else // outside DLL
#   define CBKPKO_API   __declspec(dllimport)
#endif

#include "Pko.h"

#define DT_SIZE		18
#define OS_SIZE		4

#define DT_BLOCK_SIZE	4*DT_SIZE+1
#define OS_BLOCK_SIZE	4*OS_SIZE+1

UINT PtoF(const UINT adr);

////////////////////////////////////////////////////////////////////
class CBKPKO_API CRomChip
{
// Construction
public:
	friend class CRom;

	enum
	{
		secCleanDelay = 20000,	// миллисекунды
		chipCleanDelay = 70000,
		writeDelay = 0/*1*/
	};

	CRomChip();
	~CRomChip() {} ;

// Functions
public:
	BOOL Init(CPko* pkoIf, LogProc pLogProc);

	BOOL chipClean();
	BOOL sectorClean(ULONG index);
	BOOL wordRead(ULONG &word, ULONG adr);
	BOOL wordWrite(ULONG word, ULONG adr);
	int WriteCom(int col,UCHAR* buf);
	int ReadCom(int col,UCHAR* buf);

	ULONG	getSectorCount();
	ULONG	getSectorSize();
	ULONG	getSectorAdr(ULONG index);
	LPCTSTR getName();
	LPCTSTR getInfo();
	void	clearOsBuf();
	bool	PkoDeInit();
	
#ifdef CBKPKO_DLL
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
private:
	BOOL	_wordWriteFast(ULONG word, ULONG padr);
	void	_wordWriteFastInit();
	BOOL	_getkzi(ULONG d,UCHAR *pkzi);
	BOOL	_getword(ULONG adr, ULONG dw, UCHAR *pbuf);

	UCHAR dt[DT_BLOCK_SIZE]; 
	UCHAR os[OS_BLOCK_SIZE];
	UCHAR os_etal[OS_BLOCK_SIZE];
	
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

// Members
protected:
	char		m_name[64];
	char		m_info[256];

	ULONG		m_sectCount;
	ULONG		m_sectSize;
	ULONG		m_sect0Adr;

	CPko*		m_Pko;
	ULONG		m_adr0,m_adr1;
#endif
};

CBKPKO_API CRomChip* GetRomChipInstance();
CBKPKO_API void FreeRomChipInstance(CRomChip* ptr);

#endif

