#include "LKA_Subs.h"
#include "LKA_Defs.h"

#include <Windows.h>
#include <fstream>
#include <vector>
#include <iostream>
#include <iomanip>

void DumpMemory(CPkoLKA::Ptr lka, int adr_start, int mem_len) // takes physical address
{
  //unsigned char buf;
  unsigned short buf;
  std::ofstream out;
  char chrbuf[2];

  out.open("dump.bin", std::ios::binary);
  out.seekp(adr_start);
  //unsigned long buf;

  std::cout << "Memory region 0x" << std::hex << adr_start << " - 0x" << adr_start + mem_len << std::endl;

  for (int adr = adr_start; adr < adr_start + mem_len; adr += sizeof(buf))
  {
    if (adr % 0x10 == 0) 
    {
      std::cout << std::endl << std::setw(8) << std::hex << adr << " | " ;
      //adr += 0x500;
    }
    //lka->pkoReadByte(adr, buf);
    lka->pkoReadWord(adr, buf);

    chrbuf[0] = static_cast<char>(buf & 0x00FF);
    chrbuf[1] = static_cast<char>((buf & 0xFF00) >> 8);
    out.write(chrbuf, 2);

    //lka->pkoReadDWord(adr, buf);
    std::cout << std::hex  << std::setw(3) 
      << (int)(buf & 0x00FF) << std::setw(3) << (int)((buf & 0xFF00) >> 8);
    //std::cout << std::setw(sizeof(buf) * 2 + 1) << std::hex << (int)buf;
  }
  out.close();
  std::cout << std::endl << std::endl;
}

int WaitLoop(CPkoLKA::Ptr lka)
{
  unsigned short contactVal;
  unsigned long fromAddr, toAddr, byteCount;
  unsigned short lenVal;

  while (true)
  {
    Sleep(20);
    lka->pkoReadWord(lka->s2f(_Contact), contactVal);
    //std::cout << " Cont = 0x%X " << std::hex << contactVal << std::endl;

    switch(contactVal)
    {
    case TYPMES_OK:
      std::cout << " OK!" << std::endl;
      return 0;
    case TYPMES_ER:
      lka->pkoReadDWord(lka->s2f(_From), fromAddr);
      lka->pkoReadDWord(lka->s2f(_To), toAddr);
      lka->pkoReadWord(lka->s2f(_Size), lenVal);

      std::cout << "Wrong STATE == TYPMES_ER, addr dump:\n" << std::hex <<
        "from = 0x" << fromAddr << "\n" << 
        "to   = 0x" << toAddr << "\n" << 
        "len  = 0x" << lenVal << "\n" << 
        std::endl;

      return 1;
    case TYPDIR_GOP:
      std::cout << "Wrong STATE == TYPDIR_GOP, CPU didn't start?" << std::endl;
      return 2;
    default:
      lka->pkoReadDWord(lka->s2f(_Count), byteCount);
      std::cout << "state: " << std::hex << contactVal << ", bytes: " << byteCount << std::endl;
      //std::cout << "." << std::endl;
      break;
    }
  }

  return 0;
}

int WriteFileRange(CPkoLKA::Ptr lka, const char* fname, 
  int adrStart, int fileOffset, int blockLen) // takes physical address
{
  std::cout << "Loading \"" << fname << "\" (range 0x" << std::hex << 
    fileOffset << " - 0x" << fileOffset + blockLen << ") to memory @ 0x" << 
    adrStart << std::endl;
  std::vector<unsigned char> blockBuf(blockLen);
  std::ifstream f_in;
  f_in.exceptions ( std::ifstream::failbit | std::ifstream::badbit | std::ifstream::eofbit );


  f_in.open(fname, std::ios::binary | std::ios::_Nocreate);
  if (!f_in)
    return 1;
  
  f_in.seekg(0, std::ios::end);
  size_t fsize = f_in.tellg();

  if ((fsize - fileOffset) < blockLen)
  {
    std::cout << "WARNING: Truncating block size from 0x" << std::hex << blockLen << " bytes to 0x";
    blockLen =  fsize - fileOffset;
    std::cout << std::hex << blockLen << " bytes." << std::endl;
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
    return 1;
  }

  std::cout << "Writing buffer data..." << std::endl;
  return lka->pkoWriteData(adrStart, blockLen, &blockBuf[0]);
}
