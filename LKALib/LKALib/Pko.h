///////////////////////////////////////////////////////////
//PKO.h
///////////////////////////////////////////////////////////
#ifndef _PKO_H_
#define _PKO_H_

#include <afxwin.h>
#include <afxmt.h>

#include "defs.h"
#include "serial.h"

#define GetSystemMessage(...) ""

#define PKO_LOCK		CSingleLock _pkocs(&m_pkoCS,TRUE);

////////////////////////////////////////////////////////////////////
class CPkoImpl: public CObject
{
// Construction
public:
  friend class CPkoLKA;
  friend class CPkoLKA2;
	enum
	{	RD		= 0x00,
		RA		= 0x01,
		RRate	= 0x02,
		REvnt	= 0x03,
		RSS		= 0x04,
		RReset	= 0x05,
		RAMod	= 0x0D,
		RRec	= 0x0E,
		RAcR	= 0x10,
		RAcW	= 0x11,
		RAcCh	= 0x1B	};

	enum
	{	CP		= 0x01,
		FU		= 0x04,
		CS		= 0x10	};
		

	CPkoImpl():m_pkoCS(15), m_pLogProc(NULL)
	{	
		m_RAcCh.dw=0;
		m_RAcW.dw=0;
		m_RAcR.dw=0;
		m_dataWidth = 0x20;
		m_pSerial = NULL;
		m_isInitialized = FALSE;
	}

	~CPkoImpl()
	{
        if (m_pSerial)
          pkoDeinitPko();
	}

// Functions
public:
	BOOL	pkoInitPko(LPCTSTR comName, int dw/*0x10=>8 бит, 0x20=>16 бит*/,
					BOOL doRegReset=FALSE);
	void	pkoDeinitPko();
	void	pkoClearBuffer()
	{
		if(!m_pSerial || !m_isInitialized) return;
		PKO_LOCK;
        m_pSerial->ClearQueue();
		//UCHAR b[100];
		//while(ReadCom(100,&b[0])!=0) continue;		
	}
	
	int		pkoONCE(BOOL on);
	int		pkoGetPAR(UINT8* par);
  int   pkoWatchDog(BOOL state);
	
	int		pkoReadByte(UINT32 adr, UINT8 &b)
	{
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = Rb(adr,b);
		return res;
	}
	int		pkoWriteByte(UINT32 adr, UINT8 b)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = Wb(adr,b);
		return res;
	}
	int		pkoReadWord(UINT32 adr, UINT16 &w)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = Rw(adr,w);
		return res;	
	}
	int		pkoWriteWord(UINT32 adr, UINT16 w)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = Ww(adr,w);
		return res;	
	}
	int		pkoReadDWord(UINT32 adr, UINT32 &dw)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		W2DW l;
		int res = Rw(adr,l.w[0]);
		res |= Rw(adr+2,l.w[1]);
		dw = l.dw;
		return res;	
	}
	int		pkoWriteDWord(UINT32 adr, UINT32 dw)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		W2DW l; l.dw = dw;
		int res = Ww(adr,l.w[0]);
		res |= Ww(adr+2,l.w[1]);
		return res;	
	}

	int		pkoWriteReg(UCHAR regAdr,int byteCnt,UCHAR *pBuf)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = Wr(regAdr,byteCnt,pBuf);
		return res;
	}
	int		pkoReadReg(UCHAR regAdr,int byteCnt,UCHAR *pBuf)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = Rr(regAdr,byteCnt,pBuf);
		return res;		
	}
	int		pkoWriteData(ULONG adr,int byteCnt,UCHAR *pBuf)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = WdF(adr,byteCnt,pBuf);
		return res;
	}
	int		pkoReadData(ULONG adr,int byteCnt,UCHAR *pBuf)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = RdF(adr,byteCnt,pBuf);
		return res;
	}
	int		pkoFillData(ULONG adr,int byteCnt,UCHAR ch)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		int res = FdF(adr,byteCnt,ch);
		return res;
	}

	UINT32	pkoGetRAcCh()
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		UINT32 v = m_RAcCh.dw;
		return v;
	}

	int		pkoWriteCom(int byteCnt,UCHAR *pBuf)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		return WriteCom(byteCnt,pBuf);		
	}
	int		pkoReadCom(int byteCnt,UCHAR *pBuf)
	{	
		if(!m_pSerial || !m_isInitialized) return ERROR_INIT;
		PKO_LOCK;
		return ReadCom(byteCnt,pBuf);		
	}



    typedef void (*tpLogProc)(const char*);
    void SetLogProc(tpLogProc proc)
    {
        m_pLogProc = proc;
    }
    
    bool  switchVM(int vmId);

    int   WriteA32(const char* imagePath); 

    UINT32 s2f(UINT32 sadr);
    UINT32 f2s(UINT32 fadr);
    UINT32 p2s(UINT16 padr);
    UINT16 s2p(UINT32 sadr);


protected:
	int		WriteCom(int col,UCHAR* buf);
	int		ReadCom(int col,UCHAR* buf);

	int		Rb(UINT32 adr, UINT8 &b);
	int		Wb(UINT32 adr, UINT8 b);
	int		Rw(UINT32 adr, UINT16 &w);
	int		Ww(UINT32 adr, UINT16 w);
	
	BOOL	InitReg();	
	BOOL	ChangeRate(DWORD BaudRate);

	int	Wr(UCHAR regAdr,int byteCnt,UCHAR *pBuf);
	int	Rr(UCHAR regAdr,int byteCnt,UCHAR *pBuf);

	virtual int	WdF(ULONG adr,int byteCnt,UCHAR *pBuf);
	virtual int	RdF(ULONG adr,int byteCnt,UCHAR *pBuf);
	virtual int	FdF(ULONG adr,int byteCnt,UCHAR ch);
	
	int		_changeRatePko(DWORD BaudRate);
	int		_changeRateCom(DWORD BaudRate);
	int		_selReg(UCHAR regAdr);
	int		_sendData(int byteCnt, UCHAR *pBuf, UINT32* pAdr=NULL);
	int		_receiveData(int byteCnt, UCHAR *pBuf, UINT32* pAdr=NULL);
	void	_inKzi(int byteCnt, UCHAR* pBufIn, UCHAR* pBufOut);

	virtual void echo(LPCTSTR pstrFormat, ...);
  
  int   UpdateParBuffer();

protected:
	//HANDLE	m_pSerial;	
    tpLogProc m_pLogProc;
    RS422*  m_pSerial;
	BOOL	m_isInitialized;
	int		m_dataWidth;

	W2DW	m_RAcCh;
	W2DW	m_RAcW;
	W2DW	m_RAcR;
  UCHAR m_ParBuf[4];

	CWorkCriticalSection	m_pkoCS;
};

#endif