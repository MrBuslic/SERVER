#ifndef _SYMBOLIC_H_
#define _SYMBOLIC_H_

///////////////////////////////////////////////////////
// class CSym

class CSym
{
// Construction
public:
	CSym(){}
	~CSym(){};
// Functions
public:
	static int S2F(UINT32 sadr, UINT32& fadr, UINT8* pPar=NULL)
	{
#if	(!defined(_AMG))
		return _s2f(sadr,fadr,pPar);
#else		
		fadr = sadr;		
#endif
		return ERROR_NO;
	}
	
	static int F2S(UINT32 fadr, UINT32& sadr)
	{
#if	(!defined(_AMG))
		return _f2s(fadr,sadr);
#else
		sadr = fadr;	
#endif
		return ERROR_NO;
	}

	static int P2S(UINT16 padr, UINT32& sadr, UINT8* pPar=NULL)
	{
#if	(!defined(_AMG))
		return _p2s(padr,sadr,pPar);
#else
		sadr = padr;
#endif
		return ERROR_NO;
	}

	static int S2P(UINT32 sadr, UINT16& padr, UINT8* pPar=NULL)
	{
#if	(!defined(_AMG))
		return _s2p(sadr,padr,pPar);
#else
		padr = (UINT16)sadr;		
#endif
		return ERROR_NO;
	}

protected:
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
//BSK,LCA,TOR
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
/*
|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||

							  +-----+------------+
 Формат программного адреса:	 i  |   offset   |
							  +-----+------------+
                               15 14 13         0

                              +---+--+-------+------------+
 Формат физического адреса:      0|Ti| Banki |   offset   |
                              +---+--+-------+------------+
                                19 18 17   14 13         0

                              +---+-----+-----+------------+
 Формат SYMBOLIC адреса:	     0| PARi|  0  |   offset   |
                              +---+-----+-----+------------+
                                24 23 16 15 14 13         0
                                                       
         7 6  5 4 3  0
        +-+--+---+----+
   PARi |0|Ti| 0 |Bank|   T =0/1  - ПЗУ/ОЗУ
        +-+--+---+----+   Bank=0-15 - номер банка

|||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
*/
	static int _s2f(UINT32 sadr, UINT32& fadr, UINT8* pPar=NULL)
	{
		fadr = 0;
		W2DW sa; sa.dw = sadr;
		UINT8 par=0;
		if(sa.w[1]==0)	//is virtual
		{	if(sa.w[0]<=0x00FF){ fadr = sa.w[0]; return ERROR_NO; }
			if(sa.w[0]>=0x3F00 && sa.w[0]<=0x3FFF)
			{ fadr = sa.w[0]+0x80000; return ERROR_NO; }
			
			UINT8 i = (UINT8)((sa.w[0]&0xC000)>>14);
			if(pPar) par = pPar[i];

		}
		else par = sa.b[2];

		UINT16 ofs = sa.w[0]&0x3FFF;
		UINT8 b = (par&0x0F) | ((par&0x40)>>2);
		fadr = b; fadr<<=14; fadr |= ofs; // form address
		return ERROR_NO;
	}
	
	static int _f2s(UINT32 fadr, UINT32& sadr)
	{
		sadr = 0;
		W2DW sa; sa.dw=0;
		UINT16 ofs = (UINT16)fadr&0x3FFF;
		UINT8 par = (UINT8)(((fadr&0x3C000)>>14)|((fadr&0x40000)>>12));
		sa.w[0] = ofs; sa.w[1] = par;
		sadr = sa.dw;
		return ERROR_NO;
	}

	/////////////////////////////////////////////////////////////////
	static int _p2s(UINT16 padr, UINT32 &sadr, UINT8* pPar=NULL)
	{
		sadr = 0;
		int res = ERROR_NO;
		
		if(padr<=0x00FF) sadr = padr;
		else if(padr>=0x3F00 && padr<=0x3FFF) sadr = padr + 0x80000;
		else
		{	UINT8 par; UINT16 ofs = padr&0x3FFF;
			// get par index
			UINT8 i = (UINT8)((padr&0xC000)>>14);
			if(pPar) par = pPar[i];
			else throw (int)ERROR_DATA;
			sadr = ((UINT32)par<<16) | ofs;		
		}

		return res;
	}

	/////////////////////////////////////////////////////////////////
	static int _s2p(UINT32 sadr, UINT16 &padr, UINT8* pPar=NULL)
	{
		padr = 0;
		int res = ERROR_NO;

		UINT8 par = (UINT8)((sadr&0x4F0000)>>16);
		int pIndex=0, cnt=0;
		if(pPar)
		{	for(int i=0; i<4; i++)
			{	UINT8 p = pPar[i] & 0x4F;
				if(p==par){ pIndex = i; cnt++; }	}
		}
		if(cnt==1)
			padr = (UINT16)(pIndex<<14) | (UINT16)(sadr&0x3FFF);
		else
			res = ERROR_DATA;

		return res;
	}

};


#endif