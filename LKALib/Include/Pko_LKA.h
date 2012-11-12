#pragma once

//#include <Windows.h>
#include <memory> 

#if defined(LKAPKO_DLL) // inside DLL
#define LKAPKO_INTERFACE   __declspec(dllexport) 
#else // outside DLL
#define LKAPKO_INTERFACE   __declspec(dllimport)
#pragma comment(lib, "lka_pko.lib")
#endif

class CPkoImpl;

class LKAPKO_INTERFACE CPkoLKA
{
public:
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

public:
    CPkoLKA();
    virtual ~CPkoLKA();

    typedef void (*tpLogProc)(const char*);
    virtual void SetLogProc(tpLogProc proc);

    //static CPko_LKA* GetRS422Instance(const char* portName);
    //static void FreeRS422Instance(CPko_LKA* ptr);


    typedef std::shared_ptr<CPkoLKA> Ptr;
    static Ptr GetNewInstance();

    virtual bool    switchVM(int vmId);

    virtual bool	pkoInitPko(const char* comName, int dw/*0x10=>8 бит, 0x20=>16 бит*/,
                       bool doRegReset=0);
    virtual void	pkoDeinitPko();
    virtual void	pkoClearBuffer();

    virtual int		pkoONCE(bool on);
    virtual int		pkoGetPAR(unsigned char* par);
    virtual int   pkoWatchDog(bool state);

    virtual int		pkoReadByte(unsigned long adr, unsigned char &b);
    virtual int		pkoWriteByte(unsigned long adr, unsigned char b);
    virtual int		pkoReadWord(unsigned long adr, unsigned short &w) ;
    virtual int		pkoWriteWord(unsigned long adr, unsigned short w);
    virtual int		pkoReadDWord(unsigned long adr, unsigned long &dw);
    virtual int		pkoWriteDWord(unsigned long adr, unsigned long dw);

    virtual int		pkoWriteReg(unsigned char regAdr,int byteCnt,unsigned char *pBuf);
    virtual int		pkoReadReg(unsigned char regAdr,int byteCnt,unsigned char *pBuf) ;
    virtual int		pkoWriteData(unsigned long adr,int byteCnt,unsigned char *pBuf) ;
    virtual int		pkoReadData(unsigned long adr,int byteCnt,unsigned char *pBuf);
    virtual int		pkoFillData(unsigned long adr,int byteCnt,unsigned char ch);

    virtual unsigned int	pkoGetRAcCh();

    virtual int		pkoWriteCom(int byteCnt,unsigned char *pBuf);
    virtual int		pkoReadCom(int byteCnt,unsigned char *pBuf);

    virtual int   WriteA32(const char* imagePath);

    virtual unsigned long s2f(unsigned long sadr);
    virtual unsigned long f2s(unsigned long fadr);

protected:
    CPkoImpl* pImpl;
}
;