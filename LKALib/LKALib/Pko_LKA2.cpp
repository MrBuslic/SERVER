#include "Pko_LKA2.h"

#include "Pko.h"

//////// TEMP: MOVE IT

#include <Windows.h>
#include <fstream>
#include <vector>
//#include <iostream>
//#include <iomanip>

#define TYPMES_WORK     0xffff
#define TYPMES_OK       0x0123
#define TYPMES_SPOK     0x0321
#define TYPMES_ER       0xbad1
#define TYPMES_BADEXC   0xbad2
#define TYPMES_PRINT    0xbad3
#define TYPMES_SPER     0xbad4

/*   Директивы управления*/
#define TYPDIR_GOP      0xd234
#define TYPDIR_GOPDELAY 0xd345
#define TYPDIR_STOP     0xd456

enum controlAddr 
{
  _From    = 0x405000,
  _To      = 0x405004,
  _Size    = 0x405008,
  _Contact = 0x40500a,
  _Count   = 0x40500c
};

//void CPkoLKA2::DumpMemory(int adr_start, int mem_len) // takes physical address
//{
//  //unsigned char buf;
//  unsigned short buf;
//  std::ofstream out;
//  char chrbuf[2];
//
//  out.open("dump.bin", std::ios::binary);
//  out.seekp(adr_start);
//  //unsigned long buf;
//
//  std::cout << "Memory region 0x" << std::hex << adr_start << " - 0x" << adr_start + mem_len << std::endl;
//
//  for (int adr = adr_start; adr < adr_start + mem_len; adr += sizeof(buf))
//  {
//    if (adr % 0x10 == 0) 
//    {
//      std::cout << std::endl << std::setw(8) << std::hex << adr << " | " ;
//      //adr += 0x500;
//    }
//    //this->pkoReadByte(adr, buf);
//    buf= this->pkoReadWord(adr);
//
//    chrbuf[0] = static_cast<char>(buf & 0x00FF);
//    chrbuf[1] = static_cast<char>((buf & 0xFF00) >> 8);
//    out.write(chrbuf, 2);
//
//    //this->pkoReadDWord(adr, buf);
//    std::cout << std::hex  << std::setw(3) 
//      << (int)(buf & 0x00FF) << std::setw(3) << (int)((buf & 0xFF00) >> 8);
//    //std::cout << std::setw(sizeof(buf) * 2 + 1) << std::hex << (int)buf;
//  }
//  out.close();
//  std::cout << std::endl << std::endl;
//}

void CPkoLKA2::WaitLoop(bool checkCounter)
{
  unsigned short contactVal;
  unsigned long fromAddr, toAddr, byteCount, prevByteCount = 0;
  unsigned short lenVal;

  while (true)
  {
    Sleep(20);
    contactVal = this->pkoReadWord(this->s2f(_Contact));
    //std::cout << " Cont = 0x%X " << std::hex << contactVal << std::endl;

    switch(contactVal)
    {
    case TYPMES_OK:
      pImpl->echo("OK!");
      //std::cout << " OK!" << std::endl;
      return;
    case TYPMES_ER:
      fromAddr = this->pkoReadDWord(this->s2f(_From));
      toAddr = this->pkoReadDWord(this->s2f(_To));
      lenVal = this->pkoReadWord(this->s2f(_Size));

      pImpl->echo("Wrong STATE == TYPMES_ER, addr dump: from = 0x%X, to = 0x%X, len = 0x%X",
        fromAddr, toAddr, lenVal);
      throw CPkoLKA_Exception("CPkoLKA2::WaitLoop: TYPMES_ER");
      //std::cout << "Wrong STATE == TYPMES_ER, addr dump:\n" << std::hex <<
      //  "from = 0x" << fromAddr << "\n" << 
      //  "to   = 0x" << toAddr << "\n" << 
      //  "len  = 0x" << lenVal << "\n" << 
      //  std::endl;
    case TYPDIR_GOP:
      throw CPkoLKA_Exception("CPkoLKA2::WaitLoop: Wrong STATE == TYPDIR_GOP, CPU didn't start?");
    default:
      byteCount = this->pkoReadDWord(this->s2f(_Count));
      if (checkCounter)
        pImpl->echo("state = 0x%X, counter = 0x%X", contactVal, byteCount);
      else
        pImpl->echo("state = 0x%X", contactVal);
      if (checkCounter && (byteCount == prevByteCount))
        throw CPkoLKA_Exception("CPkoLKA2::WaitLoop: byteCount didn't change, was ROM erased?");
      prevByteCount = byteCount;
      break;
    }
  }
}

void CPkoLKA2::WriteFileRange(const char* fname, 
  int adrStart, int fileOffset, int blockLen) // takes physical address
{
  pImpl->echo("Загрузка \"%s\" (диапазон 0x%X - 0x%X) в память @ 0x%X", 
    fname, fileOffset, fileOffset + blockLen, adrStart);
  //std::cout << "Loading \"" << fname << "\" (range 0x" << std::hex << 
  //  fileOffset << " - 0x" << fileOffset + blockLen << ") to memory @ 0x" << 
  //  adrStart << std::endl;
  std::vector<unsigned char> blockBuf(blockLen);
  std::ifstream f_in;
  f_in.exceptions ( std::ifstream::failbit | std::ifstream::badbit | std::ifstream::eofbit );


  f_in.open(fname, std::ios::binary | std::ios::_Nocreate);
  if (!f_in)
    throw CPkoLKA_Exception("CPkoLKA2::WriteFileRange: Could not open file");

  f_in.seekg(0, std::ios::end);
  size_t fsize = f_in.tellg();

  if ((fsize - fileOffset) < blockLen)
  {
    pImpl->echo("ВНИМАНИЕ: Размер блока уменьшен с 0x%X байт до 0x%X байт.", blockLen, fsize - fileOffset);
    blockLen =  fsize - fileOffset;
    //std::cout << "WARNING: Truncating block size from 0x" << std::hex << blockLen << " bytes to 0x";
    //blockLen =  fsize - fileOffset;
    //std::cout << std::hex << blockLen << " bytes." << std::endl;
  }

  try
  {
    f_in.seekg(fileOffset, std::ios::beg);
    f_in.read(reinterpret_cast<char*>(&blockBuf[0]), blockLen);
    f_in.close();
  }
  catch(const std::ios::failure&)
  {
    f_in.close();
    throw CPkoLKA_Exception("CPkoLKA2::WriteFileRange: File IO failure");
  }

  pImpl->echo("Запись буфера...");
  //std::cout << "Writing buffer data..." << std::endl;
  if (pImpl->pkoWriteData(adrStart, blockLen, &blockBuf[0]) != 0)
    throw CPkoLKA_Exception("CPkoLKA2::WriteFileRange: pkoWriteData failure");
}


////////////////////////////////////////////////////////////////////

void CPkoLKA2::WriteA32(const char* imagePath)
{
  if (pImpl->WriteA32(imagePath) != 0)
    throw CPkoLKA_Exception("CPkoLKA2::WriteA32");
}

void CPkoLKA2::SetLogProc(CPkoLKA2::tpLogProc proc)
{
  pImpl->SetLogProc(proc);
}

CPkoLKA2::Ptr CPkoLKA2::GetNewInstance()
{
  return Ptr(new CPkoLKA2());
}

CPkoLKA2::CPkoLKA2()
{
  pImpl = new CPkoImpl();
};

CPkoLKA2::~CPkoLKA2()
{
  delete pImpl;
}

void CPkoLKA2::switchVM(int vmId)
{
  if (!pImpl->switchVM(vmId))
    throw CPkoLKA_Exception("CPkoLKA2::switchVM");
}

void	CPkoLKA2::pkoInitPko(const char* comName, int dw, bool doRegReset)
{
  if (!pImpl->pkoInitPko(comName, dw, doRegReset))
    throw CPkoLKA_Exception("CPkoLKA2::pkoInitPko");
};

void	CPkoLKA2::pkoDeinitPko()
{
  pImpl->pkoDeinitPko();
};

void	CPkoLKA2::pkoClearBuffer()
{
  pImpl->pkoClearBuffer();
};

void		CPkoLKA2::pkoONCE(bool on)
{
  if (pImpl->pkoONCE(on) != 0)
    throw CPkoLKA_Exception("CPkoLKA2::pkoONCE");
};

void CPkoLKA2::pkoWatchDog(bool state)
{
  if (pImpl->pkoWatchDog(state) != 0)
    throw CPkoLKA_Exception("CPkoLKA2::pkoWatchDog");
};

//int		CPkoLKA2::pkoGetPAR(unsigned char* par)
//{
//  return pImpl->pkoGetPAR(par);
//};  

unsigned char		CPkoLKA2::pkoReadByte(unsigned long adr)
{
  unsigned char b;
  if (pImpl->pkoReadByte(adr, b) != 0)
    throw CPkoLKA_Exception("CPkoLKA2::pkoReadByte");
  return b;
};

void		CPkoLKA2::pkoWriteByte(unsigned long adr, unsigned char b)
{
  if (pImpl->pkoWriteByte(adr, b) != 0)
    throw CPkoLKA_Exception("CPkoLKA2::pkoWriteByte");
};

unsigned short		CPkoLKA2::pkoReadWord(unsigned long adr) 
{
  unsigned short w;
  if (pImpl->pkoReadWord(adr, w))
    throw CPkoLKA_Exception("CPkoLKA2::pkoReadWord");
  return w;
};

void		CPkoLKA2::pkoWriteWord(unsigned long adr, unsigned short w)
{
  if (pImpl->pkoWriteWord(adr, w))
    throw CPkoLKA_Exception("CPkoLKA2::pkoWriteWord");
};

unsigned long		CPkoLKA2::pkoReadDWord(unsigned long adr)
{
  unsigned long dw;
  if (pImpl->pkoReadDWord(adr, dw))
    throw CPkoLKA_Exception("CPkoLKA2::pkoReadDWord");
  return dw;
};

void		CPkoLKA2::pkoWriteDWord(unsigned long adr, unsigned long dw)
{
  if (pImpl->pkoWriteDWord(adr, dw))
    throw CPkoLKA_Exception("CPkoLKA2::pkoWriteDWord");
};

//int		CPkoLKA2::pkoWriteReg(unsigned char regAdr,int byteCnt,unsigned char *pBuf)
//{
//  return pImpl->pkoWriteReg(regAdr, byteCnt, pBuf);
//};
//
//int		CPkoLKA2::pkoReadReg(unsigned char regAdr,int byteCnt,unsigned char *pBuf)
//{
//  return pImpl->pkoReadReg(regAdr, byteCnt, pBuf);
//};
//
//int		CPkoLKA2::pkoWriteData(unsigned long adr,int byteCnt,unsigned char *pBuf)
//{
//  return pImpl->pkoWriteData(adr, byteCnt, pBuf);
//};
//
//int		CPkoLKA2::pkoReadData(unsigned long adr,int byteCnt,unsigned char *pBuf)
//{
//  return pImpl->pkoReadData(adr, byteCnt, pBuf);
//};
//
//int		CPkoLKA2::pkoFillData(unsigned long adr,int byteCnt,unsigned char ch)
//{
//  return pImpl->pkoFillData(adr, byteCnt, ch);
//};
//
//
//unsigned int	CPkoLKA2::pkoGetRAcCh()
//{
//  return pImpl->pkoGetRAcCh();
//};
//
//
//void		CPkoLKA2::pkoWriteCom(int byteCnt,unsigned char *pBuf)
//{
//  if (pImpl->pkoWriteCom(byteCnt, pBuf))
//    throw CPkoLKA_Exception("CPkoLKA2::pkoWriteCom");
//};
//
//void		CPkoLKA2::pkoReadCom(int byteCnt,unsigned char *pBuf)
//{
//  if (pImpl->pkoReadCom(byteCnt, pBuf))
//    throw CPkoLKA_Exception("CPkoLKA2::pkoReadCom");
//};

unsigned long CPkoLKA2::s2f(unsigned long sadr)
{
  return pImpl->s2f(sadr);
}

unsigned long CPkoLKA2::f2s(unsigned long fadr)
{
  return pImpl->f2s(fadr);
}


