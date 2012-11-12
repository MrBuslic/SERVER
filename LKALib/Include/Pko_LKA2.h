#pragma once

//#include <Windows.h>
#include <memory>
#include <exception>

#if defined(LKAPKO_DLL) // inside DLL
#define LKAPKO_INTERFACE   __declspec(dllexport) 
#else // outside DLL
#define LKAPKO_INTERFACE   __declspec(dllimport)
//#pragma comment(lib, "LKALib.lib")
#endif

class CPkoImpl;

class LKAPKO_INTERFACE CPkoLKA_Exception : public std::exception
{
public:
  CPkoLKA_Exception(const char* what) : std::exception(what)
  {  } ; 
};

class LKAPKO_INTERFACE CPkoLKA2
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
  CPkoLKA2();
  virtual ~CPkoLKA2();

  typedef void (*tpLogProc)(const char*);
  virtual void SetLogProc(tpLogProc proc);

  typedef std::shared_ptr<CPkoLKA2> Ptr;
  static Ptr GetNewInstance();

  virtual void    switchVM(int vmId);

  virtual void	pkoInitPko(const char* comName, int dw/*0x10=>8 бит, 0x20=>16 бит*/,
    bool doRegReset=0);
  virtual void	pkoDeinitPko();
  virtual void	pkoClearBuffer();

  virtual void		pkoONCE(bool on);
  //virtual int		pkoGetPAR(unsigned char* par);
  virtual void   pkoWatchDog(bool state);

  virtual unsigned char		pkoReadByte(unsigned long adr);
  virtual void		pkoWriteByte(unsigned long adr, unsigned char b);
  virtual unsigned short		pkoReadWord(unsigned long adr) ;
  virtual void		pkoWriteWord(unsigned long adr, unsigned short w);
  virtual unsigned long		pkoReadDWord(unsigned long adr);
  virtual void		pkoWriteDWord(unsigned long adr, unsigned long dw);

  //virtual int		pkoWriteReg(unsigned char regAdr, int byteCnt, unsigned char *pBuf);
  //virtual int		pkoReadReg(unsigned char regAdr, int byteCnt, unsigned char *pBuf) ;
  //virtual int		pkoWriteData(unsigned long adr, int byteCnt, unsigned char *pBuf) ;
  //virtual int		pkoReadData(unsigned long adr, int byteCnt, unsigned char *pBuf);
  //virtual int		pkoFillData(unsigned long adr, int byteCnt, unsigned char ch);

  //virtual unsigned int	pkoGetRAcCh();

  //virtual void		pkoWriteCom(int byteCnt,unsigned char *pBuf);
  //virtual void		pkoReadCom(int byteCnt,unsigned char *pBuf);

  virtual void   WriteA32(const char* imagePath);

  virtual unsigned long s2f(unsigned long sadr);
  virtual unsigned long f2s(unsigned long fadr);

  // TODO: move those
  //virtual void DumpMemory(int adr_start, int mem_len);
  virtual void WaitLoop(bool checkCounter);
  virtual void WriteFileRange(const char* fname, 
    int adrStart, int fileOffset, int blockLen);


protected:
  CPkoImpl* pImpl;
}
;