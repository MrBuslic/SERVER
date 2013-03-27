///////////////////////////////////////////////////////////
// Pko.h

#ifndef _PKO_H_
#define _PKO_H_

#if defined(CBKPKO_DLL) // inside DLL
#   define CBKPKO_API   __declspec(dllexport)
#else // outside DLL
#   define CBKPKO_API   __declspec(dllimport)
#endif

#include "serial.h"

const UCHAR tabn0zap[]	={0x0,0x1,0x3,0x7,0xF};
const UCHAR tabn1zap[]	={0x0,0x2,0x6,0xE};
const UCHAR tabn2zap[]	={0x0,0x4,0xC};
const UCHAR tabn3zap[]	={0x0,0x8};
const UCHAR tabkzap[]	={0x0,0x1,0x3,0x7};

#define adr_mail 0xA0000200
#define adr_contact 336
#define adr_maila 340
#define adr_maill 344
#define TYPMES_OK       0x00001234 /*0x04*/
#define TYPMES_SPOK     0x00004321 /*0x01*/
#define TYPMES_SPGO     0x00002345 /*0x05*/
#define TYPMES_ER       0x0bad1234 /*0xB4*/
#define TYPMES_BADEXC   0x0bad2345 /*0xB5*/
#define TYPMES_PRINT    0x0bad3452 /*0xB2*/
#define TYPMES_SPER     0x0bad4321 /*0xB1*/
#define TYPMES_TMW2     0x0bad3333 /*0xB3*/

enum
{
	RD		= 0x00,
	RA		= 0x01,
	RRate	= 0x02,
	REvnt	= 0x03,
	RReset	= 0x05,
	RRec	= 0x0F,
	RAcR	= 0x10,
	RAcW	= 0x11,
	RAcCh	= 0x1B,
	RTmrD	= 0xC,
	RRecD	= 0xD,
	RRec2	= 0xE,
	RAcR2	= 0x12,
	RAcW2	= 0x13,
	RAcRD	= 0X14,
	RAcWD	= 0x15,
	RAcTD	= 0x1A
};


////////////////////////////////////////////////////////////////////
class CBKPKO_API CPko
{
friend class CRomChip;
// Construction
public:
	CPko(LogProc pLogProc, bool noSwitch);
	~CPko();
	bool DeInit();

// Functions
public:
	void MessageOut(LPCTSTR pstrFormat, ...);
	BOOL InitPko(const char* portname);
	BOOL InitVM(eCBK_VM vm);
	BOOL SwitchVM(eCBK_VM vm);
	eCBK_VM GetCurrentVM() const;
	BOOL ChangeRate(DWORD BaudRate);
	int RdatAdr(ULONG prog_adr, ULONG &word);
	int WdatAdr(ULONG prog_adr, ULONG word);
	int WdatAdrFast(ULONG prog_adr, ULONG word,UINT &os2Read);
	int ReadOsFast(UINT &os2Read);

	bool ClearBuffer();
	int WriteCom(int col,UCHAR* buf);
	int ReadCom(int col,UCHAR* buf);

//#ifdef CBKPKO_DLL
//protected:
	RS422*	RS422Int;
	UCHAR	m_bufkzi[4000];	
	BOOL m_ActiveVMs[RS422::s_iMaxVMs];

	void InKzi(int col,UCHAR* per,UCHAR* bufkzi);
	int PkoRr(UINT nom,int kol,UCHAR *pr);
	int PkoRmp(UINT adr,int kol,UCHAR *per);
	int PkoRmf(UINT adr,int kol,UCHAR *pr);
	
	int PkoWrFast(ULONG nom,int kol,UCHAR *per,UINT &os2Read);
	int PkoWr(ULONG nom,int kol,UCHAR *per);
	int PkoWmpFast(ULONG adr,int kol,UCHAR *per,UINT &os2Read);
	int PkoWmp(ULONG adr,int kol,UCHAR *per);
	int PkoWmfFast(ULONG adr,int kol,UCHAR *per,UINT &os2Read);	
	int PkoWmf(ULONG adr,int kol,UCHAR *per);

	//Backport from SOPDBG
	int PkoWr26(UINT nom,int kol,UCHAR *per);
	int PkoWmf26(UINT adr,int kol,UCHAR *per);
	int PkoInter();
	int PkoReset();
	int PkoWmpS(UINT adr,int kol,UCHAR *per);
	int PkoRmfast(UINT adr,int kol,UCHAR *pr);
	int PkoWrfast(UINT nom,int kol,UCHAR *per);
	int PkoWr1(UINT nom,int kol,UCHAR *per);
	int PkoWmpSet(UINT adr,int kol,UCHAR *per);

protected:
	//CWnd*	m_pOutWnd;
	LogProc m_LogProc;
	bool m_bNoSpeedSwitch;

	UCHAR bufkzi[4000];
	// Быстрое чтение
	UCHAR mask[2048];	// 1 данные, 2 ответное слово
	UCHAR dan[2048];
//#endif	
};

CBKPKO_API CPko* GetPkoInstance(LogProc pLogProc, bool noSwitch = false);

CBKPKO_API void FreePkoInstance(CPko* ptr);


#endif