#pragma once

#include <Pko_LKA2.h>

void DumpMemory(CPkoLKA::Ptr lka, int adr_start, int mem_len);
int WaitLoop(CPkoLKA::Ptr lka);

#define CHECK(_x) if (_x != 0) throw std::exception("Error")

int WriteFileRange(CPkoLKA::Ptr lka, const char* fname, 
  int adrStart, int fileOffset, int blockLen);
