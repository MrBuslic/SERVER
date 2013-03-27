////////////////////////////////////////////////////////////////////
// Rom.h

#ifndef _ROM_H_
#define _ROM_H_

#if defined(CBKFLASH_DLL) // inside DLL
#   define CBKFLASH_API   __declspec(dllexport)
#else // outside DLL
#   define CBKFLASH_API   __declspec(dllimport)
#endif

#if defined(CBKFLASH_DLL)
#include "..\Common_lib\Rom\Model.h"
#else 
typedef void (*LogProc)(LPCSTR log);
#endif
#include "..\cbk_pkodll\RomChip.h"

#define _THROW_STOP_PRESSED(val)	if(m_pStopPressed&&(*m_pStopPressed)){pRomChip->clearOsBuf();throw(int)val;}

class CBKFLASH_API CRom
{
	enum
	{	rCount = 0x03,
		wCount = 0x03	};

// Construction
public:
	CRom(LogProc pLogProc, BOOL* pStopPressed);
	~CRom();

// Functions
public:
	BOOL	Init(CPko* pkoIf);

	BOOL	ModelOpen(LPCSTR  mName);
	BOOL	ModelClose();
	BOOL	IsModelOpened();

	BOOL	ChipClean();

	BOOL	SectorClean(ULONG index);
	ULONG	SectorRead(ULONG index, ULONG* &block);
	BOOL	SectorWrite(ULONG index);

	ULONG	SegmentRead(int index, ULONG* &block);
	BOOL	SegmentWrite(int index);
	
	ULONG	TopSegRead(ULONG* &block);
	BOOL	TopSegWrite();
	
	BOOL	ModelWrite();
	BOOL	ModelCompare(bool fast = false);
	BOOL	ModelSectorsClean();

	void	GetModelSectors(int *sectors);

	int WriteCom(int col,UCHAR* buf);
	int ReadCom(int col,UCHAR* buf);

#if defined(CBKFLASH_DLL)
protected:
	CRomChip* pRomChip;

	ULONG	GetModelSegmentCount(){ return m_pModel->GetSegmentCount(); }
	ULONG	GetSectorCount(){ return pRomChip->getSectorCount(); }
	ULONG	GetSectorSize(){ return pRomChip->getSectorSize(); }
	ULONG	GetSectorAdr(ULONG index){ return pRomChip->getSectorAdr(index); }

	int		GetErrCnt(){ return m_errCnt;}
	void	ResetErrCnt(){ m_errCnt=0;}

	void	GetSegmentSectors(int index, CArray<int,int> &sectList);
	void	GetTopSegSectors(CArray<int,int> &sectList);
	CSettings	GetModelSettings(){ return m_pModel->GetSettings(); }
	CProgram	GetModelSegment(int index){	return m_pModel->GetSegment(index);	}
	CString		GetModelName(){ return m_pModel->GetModelName(); }
	CString GetRomName(){ return pRomChip->getName(); }
	CString GetRomInfo(){ return pRomChip->getInfo(); }

	//BOOL	LoadLibAndGetPtrs();
	BOOL	WordRead(ULONG &word, ULONG adr);
	BOOL	WordWrite(ULONG word, ULONG adr);
	BOOL	BlockRead(ULONG *block, ULONG adr, ULONG size);		// size in words
	BOOL	BlockWrite(ULONG *block, ULONG adr, ULONG size);	// size in words

	void	MessageOut(LPCTSTR pstrFormat, ...);


// Members
public:
	BOOL*		m_pStopPressed;

protected:
	int			m_lastIndex;
	CModel*		m_pModel;
	//CWnd*		m_pOutWnd;
	LogProc		m_LogProc;
	int			m_errCnt;
#endif
};

//extern CRom* romPtr;

CBKFLASH_API CRom*  GetRomInstance(LogProc pLogProc);
CBKFLASH_API void FreeRomInstance(CRom* ptr);

#endif

