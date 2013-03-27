///////////////////////////////////////////////////////////////////////////////////////////////
// cs.h

#ifndef _CS_H_
#define _CS_H_

unsigned csumLong ( unsigned int  sum, unsigned word );
ULONG GetCsum(BYTE *pbuf8,ULONG byteCnt);
ULONG GetCsum(CString fName,ULONG offset,ULONG byteCnt);

#endif

