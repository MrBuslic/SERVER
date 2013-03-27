////////////////////////////////////////////////////////////////////////////
// cs.cpp
#include "stdafx.h"

/**********************************************************
 * Возвращает перенос от сложения (unsigned int) операндов
 */
unsigned int  get_carry_add ( const unsigned int operand1,
			      const unsigned int operand2 )
{
 return ( (operand1+operand2) < operand1 ) ? 1 : 0 ;
}


/************************************************************************
 * Возвращает контрольную сумму после прибавления очередного байта
 */
static unsigned int _csum (       unsigned int  sum,
		     const unsigned int  word  )
{
 register unsigned int carry;
    sum  = (sum<<1) + ((sum>>31)&1) ;
    carry=get_carry_add( sum, word );
    sum +=word;
    carry=get_carry_add( sum, carry );
    sum +=carry;
 return sum;
}


/*
	Подсчет контрольной суммы массива слов

        Подсчитывает контрольную сумму массива, расположенного по адресу
 start, длинной (end-start) байтов.

        ПРИМЕЧАНИЕ. end - адрес первого слова, расположенного за последним
 словом массива.
*/
unsigned
csumLong ( unsigned int  sum,
		   unsigned word )
{
	unsigned sum1,sum2,cary1,cary2;
	sum   = (sum<<1)+((sum>>31)&1);
	sum1  = sum+word;
	cary1 = sum1<sum ? 1 : 0;
	sum2  = sum1+cary1;
	cary2 = sum2<sum1 ? 1 : 0;
	sum   = sum2+cary2;
		
	return sum;
}
///////////////////////////////////////////////////////////////////
ULONG GetCsum(CString fName,ULONG offset,ULONG size=-1)
{
//size in bytes

	ULONG sum = 0;
	ULONG word;

	CError err;
	CFile file;
	CFileException e;
	
	try
	{
		if(!file.Open(fName,CFile::modeRead,&e)){ err.SetError(ERR_FILE_OPEN,fName); throw err; }
		file.Seek(offset,CFile::begin);
		if(size==-1)
		{
			while(file.Read(&word,sizeof(ULONG))) sum = csumLong(sum, word);
		}
		else
		{
			ULONG i = 0;
			while(i<size)
			{
				i+=file.Read(&word,sizeof(ULONG));
				sum = csumLong(sum, word);				
			}
		}
		file.Abort();
	}
	catch( CError &err)
	{
		err.Out();
		sum = 0;
	}
	catch(...)
	{
		CError err(ERR_FILE_READ, fName);
		sum = 0;
	}

	return sum;
}

/////////////////////////////////////////////////////////////////////////
ULONG GetCsum(BYTE* pbuf8,ULONG byteCnt)
{
	union
	{	ULONG dw;
		BYTE ch[4];
	}word;
	
	ULONG sum = 0;
	word.dw = 0;

	for(ULONG i=0; i<byteCnt; i++)
	{	word.ch[0] = pbuf8[i++];
		word.ch[1] = pbuf8[i++];
		word.ch[2] = pbuf8[i++];
		word.ch[3] = pbuf8[i];
		sum = csumLong(sum, word.dw);	}

	return sum;
}
/////////////////////////////////////////////////////////////////////////

