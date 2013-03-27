////////////////////////////////////////////////////////////////////
// RomChip.cpp

#include "stdafx.h"
#include "Pko.h"
#include "RomChip.h"
#include "RomTypeDlg.h"


//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// CRomChip
//////////////////////////////////////////////////////////////////////////////

ULONG CRomChip::getSectorAdr(ULONG index)
{
	if(index>=m_sectCount) return m_sect0Adr;
	return (m_sect0Adr + index*m_sectSize);
};

LPCTSTR CRomChip::getName()
{ 
	return m_name; 
}

LPCTSTR CRomChip::getInfo()
{ 
	return m_info; 
}

void CRomChip::clearOsBuf()
{
	if (!m_Pko)
		return;
	m_Pko->RS422Int->ClearQueue();
}

bool CRomChip::PkoDeInit()
{
	if (!m_Pko)
		return false;
	return m_Pko->DeInit();
}

CRomChip::CRomChip() : m_Pko(NULL)
{
	memset(dt,0,DT_BLOCK_SIZE);
	memset(os,0,OS_BLOCK_SIZE);
	memset(os_etal,0,OS_BLOCK_SIZE);

	//m_adr1 = 0xBFC15554; //suki
	//m_adr0 = 0xBFC0AAA8;		
	m_adr1 = 0xBFC15544;
	m_adr0 = 0xBFC0AAB8;		

#if defined(_WITH_ERROR1)
	m_adr1 = 0xBFC15558;
	m_adr0 = 0xBFC0AAA4;
#endif
#if defined(_WITH_ERROR2)
	m_adr1 = 0xBFC15544;
	m_adr0 = 0xBFC0AAB8;
#endif

	m_sectCount		= 0x00000008;
	m_sectSize		= 0x00040000;	// in bytes
	m_sect0Adr		= 0xBFC00000;

	strcpy(m_name,"");

	sprintf(m_info,"0x%.8X, 0x%.8X",m_adr1,m_adr0);
#if defined(_WITH_ERROR1)
	sprintf(m_info,"With error1: 0x%.8X, 0x%.8X",m_adr1,m_adr0);
#endif
#if defined(_WITH_ERROR2)
	sprintf(m_info,"With error2: 0x%.8X, 0x%.8X",m_adr1,m_adr0);
#endif
}


BOOL CRomChip::chipClean()
{
	if (!m_Pko)
		return FALSE;
// magic actions	
#if defined(_PKO_FAST)
	/*UINT os2Read=0;
	if(	m_Pko->WdatAdrFast(m_adr1,0xAAAAAAAA,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr0,0x55555555,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr1,0x80808080,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr1,0xAAAAAAAA,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr0,0x55555555,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr1,0x10101010,os2Read)==1		)
	{	
		m_Pko->ReadOsFast(os2Read);
		return FALSE;	}

	if(m_Pko->ReadOsFast(os2Read)!=0) return FALSE;*/
	if(	m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(m_adr1,0x80808080)==1 ||
		m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(m_adr1,0x10101010)==1		) return FALSE;

#else
	if(	m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(m_adr1,0x80808080)==1 ||
		m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(m_adr1,0x10101010)==1		) return FALSE;
	ee
#endif
// delay
	CWaitCursor wc;
	Sleep(chipCleanDelay);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CRomChip::sectorClean(ULONG index)
{
	if (!m_Pko)
		return FALSE;
// magic actions	
#if defined(_PKO_FAST)
	/*UINT os2Read=0;
	if(	m_Pko->WdatAdrFast(m_adr1,0xAAAAAAAA,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr0,0x55555555,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr1,0x80808080,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr1,0xAAAAAAAA,os2Read)==1 ||
		m_Pko->WdatAdrFast(m_adr0,0x55555555,os2Read)==1 ||
		m_Pko->WdatAdrFast(getSectorAdr(index),0x30303030,os2Read)==1	)
	{	
		m_Pko->ReadOsFast(os2Read);
		//return FALSE;	
	}
	if(m_Pko->ReadOsFast(os2Read)!=0) return FALSE;*/
	if(	m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(m_adr1,0x80808080)==1 ||
		m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(getSectorAdr(index),0x30303030)==1	) return FALSE;

#else
	if(	m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(m_adr1,0x80808080)==1 ||
		m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)==1 ||
		m_Pko->WdatAdr(m_adr0,0x55555555)==1 ||
		m_Pko->WdatAdr(getSectorAdr(index),0x30303030)==1	) return FALSE;
	ee
#endif
// delay
	Sleep(secCleanDelay);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CRomChip::wordWrite(ULONG word, ULONG adr)
{
	if (!m_Pko)
		return FALSE;

	BOOL res = TRUE;
// magic actions
#if defined(_PKO_FAST)
/*	UINT os2Read=0;
	if(	(m_Pko->WdatAdrFast(m_adr1,0xAAAAAAAA,os2Read)!=0) ||
		(m_Pko->WdatAdrFast(m_adr0,0x55555555,os2Read)!=0) ||
		(m_Pko->WdatAdrFast(m_adr1,0xA0A0A0A0,os2Read)!=0) ||
		(m_Pko->WdatAdrFast(adr,word,os2Read)!=0)	)
	{	
		m_Pko->ReadOsFast(os2Read);
		return FALSE;	}

	if(m_Pko->ReadOsFast(os2Read)!=0) return FALSE;
*/
	res = _wordWriteFast(word,adr);
#else
	if(	(m_Pko->WdatAdr(m_adr1,0xAAAAAAAA)!=0) ||
		(m_Pko->WdatAdr(m_adr0,0x55555555)!=0) ||
		(m_Pko->WdatAdr(m_adr1,0xA0A0A0A0)!=0) ||
		(m_Pko->WdatAdr(adr,word)!=0)	) res = FALSE;
	ee
#endif

// delay
	if(writeDelay!=0) Sleep(writeDelay);

	return res;
	
}

//////////////////////////////////////////////////////////////////////////////
BOOL CRomChip::wordRead(ULONG &word, ULONG adr)
{
	if (!m_Pko)
		return FALSE;

	if(m_Pko->RdatAdr(adr,word)==0) return TRUE;

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CRomChip::Init(CPko* pkoIf, LogProc pLogProc)
{
	//if(!m_Pko->InitPko(port,pLogProc)) return FALSE;
	if (!pkoIf)
		return FALSE;
	m_Pko = pkoIf;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	_wordWriteFastInit();
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	return TRUE;
}

BOOL CRomChip::_wordWriteFast(ULONG word, ULONG padr)
{/*
 1) заполнение переменной части массива для отправки
 в COM-порт при записи слова в ПЗУ
 2) отправка данных в COM-порт
 3) чтение ОС
 */
	if (!m_Pko)
		return FALSE;

	UINT res=0,res2=0;
	ULONG fadr=PtoF(padr);
	_getword(fadr,word,&dt[1+DT_SIZE*3]);

	/*		CString otl;
	for(int i=0;i<DT_BLOCK_SIZE+1;i++)
	{	otl.Format("\n   #[i]=%x",i,dt[i]);
	m_Pko->MessageOut(otl);	}
	*/
	res = m_Pko->WriteCom(DT_BLOCK_SIZE,&dt[0]);
	if(res != DT_BLOCK_SIZE)
	{	m_Pko->MessageOut("     #ПКО: Ошибка - нет передачи");
	return FALSE; }

	res = m_Pko->ReadCom(OS_BLOCK_SIZE,&os[0]);
	if(res<OS_BLOCK_SIZE) res2 = m_Pko->ReadCom(OS_BLOCK_SIZE-res,&os[res]);
	if((res+res2)==0) 
	{	m_Pko->MessageOut("     #ПКО: Ошибка - нет ОС");
	return FALSE;
	}
	else
	{	
		//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
#if defined(_TST_OS)			
		if((res+res2)!=OS_BLOCK_SIZE)
		{	m_Pko->MessageOut("     #ПКО: Ошибка - не все ОС получены");
		return FALSE;	}
		for(int i=0;i<OS_BLOCK_SIZE;i++)
		{	if(os[i]!=os_etal[i])
		{	m_Pko->MessageOut("     #ПКО: Ошибка - неверное ОС");
		return FALSE;	}
		}			
#endif
		//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	}

	return TRUE;
}

BOOL	CRomChip::_getkzi(ULONG d,UCHAR *pkzi)
{/*	
 формирование буфера КЗи для 32-разрядного слова
 */
	if (!m_Pko)
		return FALSE;
	if(!pkzi) return FALSE;
	memset(pkzi,0x40,8);
	for(int i=0;i<8;i++) pkzi[i]|=((UCHAR)((d>>(4*i))&0xF));
	return TRUE;
}

BOOL	CRomChip::_getword(ULONG adr, ULONG dw, UCHAR *pbuf)
{/*	
 формирование блока для записи 32-разрядного слова по 32-разрядному адресу
 */
	if (!m_Pko)
		return FALSE;
	if(!pbuf) return FALSE;
	pbuf[0]=0x21;
	if(!_getkzi(adr,&pbuf[1])) return FALSE;
	pbuf[9]=0x20;
	if(!_getkzi(dw,&pbuf[10])) return FALSE;
	return TRUE;
}

void	CRomChip::_wordWriteFastInit()
{/*	
 заполнение постоянной части массива для отправки
 в COM-порт при записи слова в ПЗУ
 */
	memset(dt,0,DT_BLOCK_SIZE);
	memset(os,0,OS_BLOCK_SIZE);
	memset(os_etal,0,OS_BLOCK_SIZE);

	ULONG m_fadr1=PtoF(m_adr1);
	ULONG m_fadr0=PtoF(m_adr0);

	dt[0]=0x5F;
	_getword(m_fadr1,0xAAAAAAAA,&dt[1]);
	_getword(m_fadr0,0x55555555,&dt[1+DT_SIZE]);
	_getword(m_fadr1,0xA0A0A0A0,&dt[1+DT_SIZE*2]);

	os_etal[0]=0x50;
	for(int i=1;i<OS_BLOCK_SIZE;i+=2)
	{	os_etal[i]=0x20;
	os_etal[i+1]=0x40;	}	
}

ULONG	CRomChip::getSectorCount()
{ 
	return m_sectCount; 
}

ULONG	CRomChip::getSectorSize()
{ 
	return m_sectSize; 
}


int CRomChip::WriteCom(int col, UCHAR* buf)
{
	if (!m_Pko)
		return FALSE;
	return m_Pko->WriteCom(col, buf);
}

int CRomChip::ReadCom(int col, UCHAR* buf)
{
	if (!m_Pko)
		return FALSE;
	return m_Pko->ReadCom(col, buf);
}

CBKPKO_API CRomChip* GetRomChipInstance()
{
	return (new CRomChip());
}

CBKPKO_API void FreeRomChipInstance(CRomChip* ptr)
{
	delete ptr;
	ptr = NULL;
}


