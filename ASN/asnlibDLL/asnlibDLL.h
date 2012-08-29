#ifndef __ASN_H
#define __ASN_H

#define USEDLL   1000
#define NOUSEDLL 1001
#define GENDLL   1002

#define USEASN   GENDLL

#if USEASN==NOUSEDLL || USEASN==GENDLL
  #define  DLL_ASNEXPORT __declspec(dllexport)
  extern "C" int   DLL_ASNEXPORT asn_Init         (char*, char*,void (*)(char*,int,unsigned short*)); //Инициализация библиотеки
  extern "C" void  DLL_ASNEXPORT asn_PutToDLLMKO  (unsigned short int*);
  extern "C" int   DLL_ASNEXPORT asn_GetFromDLLMKO(unsigned short int*);
  extern "C" int   DLL_ASNEXPORT asn_PutToDLLInfo (int);
  extern "C" int   DLL_ASNEXPORT asn_GetTime      (void);
#endif

#if USEASN==USEDLL
typedef int  DLL_asn_Init         (char*,void (*)(char*,int,unsigned short*)); extern DLL_asn_Init          *asn_Init;
typedef int  DLL_asnGetFromDLLMKO (unsigned short int*);       extern DLL_asnGetFromDLLMKO  *asn_GetFromDLLMKO;
typedef int  DLL_asnPutToDLLMKO   (unsigned short int*);       extern DLL_asnPutToDLLMKO    *asn_PutToDLLMKO;
typedef int  DLL_asn_PutToDLLInfo (int);                       extern DLL_asn_PutToDLLInfo  *asn_PutToDLLInfo;
typedef int  DLL_asn_GetTime      (void);                      extern DLL_asn_GetTime       *asn_GetTime;
#endif


#endif
