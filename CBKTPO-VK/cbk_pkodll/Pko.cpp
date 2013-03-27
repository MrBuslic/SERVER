////////////////////////////////////////////////////////////////////
// Pko.cpp

#include "stdafx.h"
#include "Pko.h"

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// CPko
//////////////////////////////////////////////////////////////////////////////

CString GetSystemMessage(DWORD dwError)
{
	LPVOID lpMsgBuf;
	FormatMessage(	FORMAT_MESSAGE_ALLOCATE_BUFFER|
					FORMAT_MESSAGE_FROM_SYSTEM|
					FORMAT_MESSAGE_IGNORE_INSERTS,
					NULL,dwError,
					MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
					(LPTSTR) &lpMsgBuf,0,NULL );

	CString mess((LPCTSTR)lpMsgBuf);
// Free the buffer.
	LocalFree( lpMsgBuf );
	
	return mess;
}

/////////////////////////////////////////////////////////////////////////////
UINT PtoF(const UINT adr)
{
	if((adr>=0)&&(adr<=0x7FFFFFFF)) return((adr + 0x40000000)&0xBFFFFFFF);
	if((adr>=0x80000000)&&(adr<=0x9FFFFFFF)) return((adr & 0x3FFFFFFF)&0xBFFFFFFF);
	if((adr>=0xA0000000)&&(adr<=0xBFFFFFFF)) return((adr & 0x1FFFFFFF)&0xBFFFFFFF);
	
	return(adr & 0xBFFFFFFF);
}
/////////////////////////////////////////////////////////////////////////////

BOOL CPko::SwitchVM(eCBK_VM vm)
{
	MessageOut("#ПКО> Переключение ВМ (0x%i)", vm);
	if (!RS422Int->SwitchVM(vm))
		return FALSE;
	if (!m_ActiveVMs[VmToArrayIdx(vm)] && !m_bNoSpeedSwitch)
		return InitVM(vm);
	return TRUE; //FIXME
}

BOOL CPko::InitVM(eCBK_VM vm)
{
	MessageOut("#ПКО> Инициализация ВМ (0x%i)", vm);
	RS422Int->ClearQueue();
	if(!ChangeRate(CBR_115200))
		return FALSE;
	union W2DW
	{	UCHAR	c[4];
	USHORT	w[2];
	ULONG	dw; 
	}data;

	data.dw = 0x800044;	PkoWr(RAcCh,4,&data.c[0]);		// остановка программы, блокировка ВД
	data.dw = 0x25; PkoWr(RReset,4,&data.c[0]);			// остановка ПРЦ и ФУ
	Sleep(10);
	data.dw = 0x2A; PkoWr(RReset,4,&data.c[0]);			//возврат ПРЦ и ФУ в исходное состояние
	Sleep(10);
	data.dw = 0x800044;	PkoWr(RAcCh,4,&data.c[0]);

	m_ActiveVMs[VmToArrayIdx(vm)] = TRUE;	
	return TRUE;
}

BOOL CPko::InitPko(const char* portname)
{
	MessageOut("#ПКО> Инициализация порта %s", portname);
	//m_pOutWnd = pOutWnd;
	RS422Int = new RS422((ViPChar)portname);

	RS422Int->SetCallback(m_LogProc);
	//if(m_hCom2==NULL)
	if(RS422Int->IsInitialized())
	{
		DeInit();
	}
	if(!RS422Int->IsInitialized())
	{
		if (!RS422Int->InitSerialPort())
		{
			RS422Int->ShowErrorDesc();
			return FALSE;
		}
		//RS422Int->ReadDataToQueue();
		RS422Int->ClearQueue();
		RS422Int->SwitchVM(VM0);
	}
	else
	{
		MessageOut("ПКО: неудачная переинициализация интерфейса");
		return FALSE;
	}

	return TRUE;
}

////////////////////////////////////////////////////////////////////////
BOOL CPko::ChangeRate(DWORD BaudRate)
{
	//BOOL res;
	MessageOut("#ПКО> Установка скорости %i бод", BaudRate);

	UCHAR buf[5]; ZeroMemory(buf,sizeof(buf));
	
	CString speed;

	switch(BaudRate)
	{
		case(9600):
			buf[0]=0x0;
			buf[1]=0x0;
	#if !defined(_NEWPKO)	
			buf[2]=0x70;
			buf[3]=0x02;
	#else
			buf[2]=0xE1;
			buf[3]=0x04;
	#endif
			speed = "9600";
			break;

		case(115200):
			buf[0]=0;
			buf[1]=0;
	#if !defined(_NEWPKO)
			buf[2]=0x33;		//правильно
	#else
			buf[2]=0x67;
	#endif
			buf[3]=0;
			speed = "115200";
			break;
		
		default:
			buf[0]=0x0;
			buf[1]=0x0;
		#if !defined(_NEWPKO)	
			buf[2]=0x70;
			buf[3]=0x02;
		#else
			buf[2]=0xE1;
			buf[3]=0x04;
		#endif
			speed = "9600";
			break;
	}

// change rate
	/*if (PkoWr(RRate,4,&buf[0])==2) ///dirty fix for failed deinit
	{
		RS422Int->ClearQueue();
	}
	else */if(PkoWr(RRate,4,&buf[0])!=0)
	{
		return FALSE;
	}
	RS422Int->ChangeSerialSpeed(ViReal64(BaudRate));		
	Sleep(30);

// change COM rate
	/*
	DCB dcb;
	res = GetCommState(m_hCom2,&dcb);
	if(!res)
	{
		::MessageBox(	NULL,GetSystemMessage(GetLastError()),
						NULL,MB_OK|MB_ICONINFORMATION);
		return FALSE;
	}

	dcb.BaudRate = BaudRate;
 
	res = SetCommState(m_hCom2,&dcb);
	if(!res)
	{
		::MessageBox(	NULL,GetSystemMessage(GetLastError()),
						NULL,MB_OK|MB_ICONINFORMATION);
		return FALSE;
	}
	*/

	MessageOut("   Установка скорости обмена: " + speed);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::WriteCom(int col, UCHAR* buf)
{
	/*
	DWORD kol;
	BOOL fSuccess=WriteFile(m_hCom2, buf, col, &kol, NULL);
	if(!fSuccess)
	{
		::MessageBox(	NULL,GetSystemMessage(GetLastError()),
							NULL,MB_OK|MB_ICONINFORMATION);
		return 0;
	}
	
	return((int)kol);
	*/
	return RS422Int->WriteData(col, buf);
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::ReadCom(int col, UCHAR* buf)
{
	/*
	DWORD kol;
	BOOL fSuccess=ReadFile(m_hCom2, buf, col, &kol, NULL);
	if(!fSuccess)
	{
		::MessageBox(	NULL,GetSystemMessage(GetLastError()),
							NULL,MB_OK|MB_ICONINFORMATION);
		return(0);
	}

	return((int)kol);
	*/
	return RS422Int->ReadData(col, buf);
}

//////////////////////////////////////////////////////////////////////////////////////
//запись на регистр ПКО  (кроме RD)
int CPko::PkoWrFast(ULONG nom,int kol,UCHAR *per,UINT &os2Read)
{
	int res=0;

	int rez=0;
	UCHAR bufper[10],bufpr[10];
	ZeroMemory(bufper,10); ZeroMemory(bufpr,10); ZeroMemory(bufkzi,20);
	
	try
	{	bufper[0]=(UCHAR)(((ULONG)0x20)|nom);
		rez=WriteCom(1,&bufper[0]);
		if(rez!=1)
		{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
			throw(1);
		}
		
	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>		
		os2Read+=1;
	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		InKzi(kol,per,bufkzi);

	// vektor
		if (kol==1) bufper[0]=0x51;
		if (kol==2) bufper[0]=0x53;
		if (kol==3) bufper[0]=0x57;
		if (kol>=4) bufper[0]=0x5F;

		rez=WriteCom(1,&bufper[0]);
		if(rez!=1)
		{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
			throw(1);
		}

	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		os2Read+=1;
	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

		rez=WriteCom((int)(2*kol),&bufkzi[0]);
		if(rez!=(2*kol))
		{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
			throw(1);
		}
		
	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		os2Read+=1;
	//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	}
	catch(int e)
	{
		res = e;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
//запись на регистр ПКО  (кроме RD)
int CPko::PkoWr(ULONG nom,int kol,UCHAR *per)
{
	//MessageOut("#ПКО> Запись в регистр %i (%i байт)", nom, kol);

	int res=0;

	int rez=0;
	CString otl;
	UCHAR bufper[10],bufpr[10],bufkzi[20];
	ZeroMemory(bufper,10); ZeroMemory(bufpr,10); ZeroMemory(bufkzi,20);
	
	UINT b2Read=0;
	try
	{
//КП
	bufper[0]=(UCHAR)(((ULONG)0x20)|nom);
	rez=WriteCom(1,&bufper[0]);
	if(rez!=1)
	{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
		RS422Int->ShowErrorDesc();
		throw(1);
	}
	rez=ReadCom(1,&bufpr[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
		RS422Int->ShowErrorDesc();
		throw(1);
	}
	if(bufpr[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КП- ОС=%.2x",bufpr[0]);
		RS422Int->ShowErrorDesc();
		throw(2);
	}

	InKzi(kol,per,bufkzi);

// КЗВ
	if (kol==1) bufper[0]=0x51;
	if (kol==2) bufper[0]=0x53;
	if (kol==3) bufper[0]=0x57;
	if (kol>=4) bufper[0]=0x5F;

	rez=WriteCom(1,&bufper[0]);
	if(rez!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		RS422Int->ShowErrorDesc();
		throw(3);
	}
	rez=ReadCom(1,&bufpr[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет ОС");
		RS422Int->ShowErrorDesc();
		throw(3);
	}
	if(bufpr[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗв- ОС=%.2x",bufpr[0]);
		RS422Int->ShowErrorDesc();
		throw(4);
	}

//#define PKO_SEND_SPLIT_BUFFER
//КЗИ
#ifdef PKO_SEND_SPLIT_BUFFER
	for (int tmp=0; tmp<(2*kol); tmp++)
	{
		rez = WriteCom(1, &bufkzi[tmp]);
		if(rez!=1)
		{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи (побайтово)");
			RS422Int->ShowErrorDesc();
			throw(5);
		}
	}
#else
	rez=WriteCom((int)(2*kol),&bufkzi[0]);
	if(rez!=(2*kol))
	{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
		RS422Int->ShowErrorDesc();
		throw(5);
	}
#endif
	rez=ReadCom(1,&bufper[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗи- нет ОС");
		RS422Int->ShowErrorDesc();
		throw(5);
	}
	if(bufper[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗи ОС=%.2x",bufpr[0]);
		RS422Int->ShowErrorDesc();
		throw(6);
	}

	}
	catch(int e)
	{
		res = e;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::ReadOsFast(UINT &os2Read)
{
	int res=0;
	BYTE *pOsBuf=new BYTE[os2Read];	memset(pOsBuf,0,os2Read);
	UINT cnt1 = ReadCom(os2Read,pOsBuf);	//read OS
	UINT cnt2=0;
	if(cnt1<os2Read) cnt2 = ReadCom(os2Read-cnt1,&pOsBuf[cnt1]);
	if((cnt1+cnt2)<os2Read) res = 1;

	if(pOsBuf) delete[]pOsBuf;
	os2Read=0;
	return res;	
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::WdatAdrFast(ULONG prog_adr, ULONG word,UINT& os2Read)
{
	union
	{	ULONG num;
		UCHAR ch[4];
	}w;
	w.num = word;

	//Sleep(1000);
	return PkoWmpFast(prog_adr,4,&w.ch[0],os2Read);	
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::WdatAdr(ULONG prog_adr, ULONG word)
{
	union
 	{	ULONG num;
 		UCHAR ch[4];
	}w;
 	w.num = word;
 
 	return PkoWmp(prog_adr,4,&w.ch[0]);	
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::RdatAdr(ULONG prog_adr, ULONG &word)
{
	union
	{	ULONG num;
		UCHAR ch[4];
	}w;

	int i = PkoRmp(prog_adr,4,&w.ch[0]);
	if(i!=0) return i;
	
	word = w.num;
	return(0);	
}

//////////////////////////////////////////////////////////////////////////////////////
//	запись по программному адресу
int CPko::PkoWmpFast(ULONG adr,int kol,UCHAR *per,UINT &os2Read)
{
	ULONG adrf=PtoF(adr);

	return PkoWmfFast(adrf,kol,per,os2Read);
}

//////////////////////////////////////////////////////////////////////////////////////
int CPko::PkoWmp(ULONG adr,int kol,UCHAR *per)
{
	ULONG adrf=PtoF(adr);

	return PkoWmf(adrf,kol,per);	
}

//////////////////////////////////////////////////////////////////////////////////////
//	запись по физическому адресу
int CPko::PkoWmfFast(ULONG adr,int kol,UCHAR *per,UINT &os2Read)
{
	int res=0;

	UCHAR bufper[70],*pert,c;
	int rez=0, a,b,kolt;
	CString otl;
	ULONG adrt;
	union 
	{	ULONG adrt;
		UCHAR c[4];	}adu;

	try
	{	
	adrt=adr; kolt=kol; pert=per;

//запись на RA
	adu.adrt=adr;
	if(PkoWrFast(RA,4,&adu.c[0],os2Read)!=0) throw(1);

// КП для RD-----------------------
	adu.c[0]=0x20;

	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	

//===============================================
//установка вектора для первой записи-----------------
	b=adrt&3; a=4-b; if(kol<a) a=kol;

	if(b==0) c=tabn0zap[a];
	if(b==1) c=tabn1zap[a];
	if(b==2) c=tabn2zap[a];
	if(b==3) c=tabn3zap[a];

	adu.c[0]=(UCHAR)(0x50|c);
	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	InKzi(a,pert,m_bufkzi);
	pert=pert+a; kolt=kolt-a;

// write first КЗи-------------------------------
	if(WriteCom((2*a),&m_bufkzi[0])!=(2*a))
	{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	if(kolt==0) throw(0);
//проверка необходимости записи адреса
	adrt=adrt+4;
	if((adrt&0xFC)==0)
	{
	// переустановка RA
		adu.adrt=adrt;
		if(PkoWrFast(RA,4,&adu.c[0],os2Read)!=0) throw(1);
		
//===================================
	// КП для RD
		adu.c[0]=0x20;

		if(WriteCom(1,&adu.c[0])!=1)
		{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
			throw(1);
		}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	}

//установка вектора для массовой записи----------------------
	bufper[0]=0x5F;
	if(WriteCom(1,&bufper[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	for(;kolt>=4;kolt-=4)
	{
	//запись средней части массива данных
		InKzi(4,pert,m_bufkzi);
	//запись----------------------------------------
		if(WriteCom(8,m_bufkzi)!=8)
		{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
			throw(1);
		}

//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

		adrt+=4; pert+=4;
	//провека необхoдимости перезаписи адреса
		if((adrt&0xFC)==0)
		{
			adu.adrt=adrt;
			if(PkoWrFast(RA,4,&adu.c[0],os2Read)!=0) throw(1);
			// КП для RD
			adu.c[0]=0x20;
			if(WriteCom(1,&adu.c[0])!=1)
			{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
				throw(1);
			}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
			os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		}
	}
// дозапись остатка массива
	if(kolt==0) throw(0);
	a=tabkzap[kolt];	// вектор для записи остатка
	bufper[0]=(UCHAR)(0x50|a);
	if(WriteCom(1,bufper)!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		throw(1);
	}

//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>

	InKzi(kolt,pert,m_bufkzi);

	if(WriteCom(2*kolt,m_bufkzi)!=(2*kolt))
	{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	os2Read+=1;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	}
	catch(int e)
	{	res = e;
	}

	return res;
}
//////////////////////////////////////////////////////////////////////////////////////
int CPko::PkoWmf(ULONG adr,int kol,UCHAR *per)
{
	int res=0;

	UCHAR bufper[70],*pert,c;
	int rez=0, a,b,kolt;
//	CString otl;
	ULONG adrt;
	union 
	{	ULONG adrt;
		UCHAR c[4];	}adu;

	try
	{	
	adrt=adr; kolt=kol; pert=per;

//запись на RA
	adu.adrt=adr;
	if(PkoWr(RA,4,&adu.c[0])!=0) throw(1);
	
// КП для RD-----------------------
	adu.c[0]=0x20;
	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
		throw(1);
	}

	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КП ОС=%.2x",adu.c[0]);
		throw(1);
	}

//===============================================
//установка вектора для первой записи-----------------
	b=adrt&3; a=4-b; if (kol<a) a=kol;

	if(b==0) c=tabn0zap[a];
	if(b==1) c=tabn1zap[a];
	if(b==2) c=tabn2zap[a];
	if(b==3) c=tabn3zap[a];

	adu.c[0]=(UCHAR)(0x50|c);
	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		throw(1);
	}
	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗв ОС=%.2x",adu.c[0]);
		throw(1);
	}

	InKzi(a,pert,m_bufkzi);
	pert=pert+a; kolt=kolt-a;

// write first КЗи-------------------------------
	if(WriteCom((2*a),&m_bufkzi[0])!=(2*a))
	{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
		throw(1);
	}

	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗи- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗи ОС=%.2x",adu.c[0]);
		throw(1);
	}

	if(kolt==0) throw(0);
//проверка необходимости записи адреса
	adrt=adrt+4;
	if((adrt&0xFC)==0)
	{
	// переустановка RA
		adu.adrt=adrt;
		if(PkoWr(RA,4,&adu.c[0])!=0) throw(1);
//===================================
	// КП для RD
		adu.c[0]=0x20;
		if(WriteCom(1,&adu.c[0])!=1)
		{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
			throw(1);
		}
		rez=ReadCom(1,&adu.c[0]);	//read OS
		if(rez==0)
		{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
			throw(1);
		}
		if(adu.c[0]&0xf)
		{	MessageOut("     #ПКО: Ошибка КП ОС=%.2x",adu.c[0]);
			throw(1);
		}
	}

//установка вектора для массовой записи----------------------
	bufper[0]=0x5F;
	if(WriteCom(1,&bufper[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		throw(1);
	}
	rez=ReadCom(1,&bufper[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет ОС");
		throw(1);
	}
	if(bufper[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗв ОС=%.2x",bufper[0]);
		throw(1);
	}

	for(;kolt>=4;kolt-=4)
	{
	//запись средней части массива данных
		InKzi(4,pert,m_bufkzi);
	//запись----------------------------------------
		if(WriteCom(8,m_bufkzi)!=8)
		{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
			throw(1);
		}
		rez=ReadCom(1,&bufper[0]);	//read OS
		if(rez==0)
		{	MessageOut("     #ПКО: Ошибка КЗи- нет ОС");
			throw(1);
		}
		if(((UCHAR)bufper[0])&((UCHAR)0xf))
		{	MessageOut("     #ПКО: Ошибка КЗи ОС=%.2x",bufper[0]);
			throw(1);
		}

		adrt+=4; pert+=4;
	//провека необхoдимости перезаписи адреса
		if((adrt&0xFC)==0)
		{
			adu.adrt=adrt;
			if(PkoWr(RA,4,&adu.c[0])!=0) throw(1);

			// КП для RD
			adu.c[0]=0x20;
			if(WriteCom(1,&adu.c[0])!=1)
			{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
				throw(1);
			}
			rez=ReadCom(1,&adu.c[0]);	//read OS
			if(rez==0)
			{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
				throw(1);
			}
			if(adu.c[0]&0xf)
			{	MessageOut("     #ПКО: Ошибка КЗи ОС=%.2x",adu.c[0]);
				throw(1);
			}
		}
	}
// дозапись остатка массива
	if(kolt==0) throw(0);
	a=tabkzap[kolt];	// вектор для записи остатка
	bufper[0]=(UCHAR)(0x50|a);
	if(WriteCom(1,bufper)!=1)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет передачи");
		throw(1);
	}

	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗв- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗв ОС=%.2x",adu.c[0]);
		throw(1);
	}

	InKzi(kolt,pert,m_bufkzi);

	if(WriteCom(2*kolt,m_bufkzi)!=(2*kolt))
	{	MessageOut("     #ПКО: Ошибка КЗи- нет передачи");
		throw(1);
	}
	rez=ReadCom(1,bufper);
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЗи- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЗи ОС=%.2x",bufper[0]);
		throw(1);
	}

	}
	catch(int e)
	{	res = e;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
void CPko::InKzi(int col,UCHAR* per,UCHAR* bufkzi)
{
	int i,j;
	UCHAR a;

	for(i=0,j=0;i<col;)
	{
		a=per[i]; a=(UCHAR)(a&0xF);
		a=(UCHAR)(a|((UCHAR)(0x40)));
		bufkzi[j]=a;
		a=(UCHAR)(per[i]);
		a=(UCHAR)(a>>4);
		a=(UCHAR)(a&((UCHAR)0xF));
		a=(UCHAR)(a|0x40);
		bufkzi[j+1]=a;
		i++; j+=2;
	}
}

//////////////////////////////////////////////////////////////////////////////////////
//	Чтение регистра
int CPko::PkoRr(UINT nom,int kol,UCHAR *pr)
{
	//MessageOut("#ПКО> Чтение регистра %i (%i байт)", nom, kol);
	int res=0;

	UCHAR bufper[4],bufpr[256];
	int i,rez;
	CString otl;
	
	try
	{	bufper[0]=(UCHAR)(((UCHAR)0x20)|(UCHAR)nom);
		rez=WriteCom(1,&bufper[0]);
		if(rez!=1)
		{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
			throw(1);
		}
		rez=ReadCom(1,&bufper[0]);	//read OS
		if(rez==0)
		{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
			throw(1);
		}
		if(bufper[0]&0xf)
		{	MessageOut("     #ПКО: Ошибка КП ОС=%.2x",bufper[0]);
			throw(1);
		}
//КЧ
		if (kol==1) bufper[0]=0x70|0x01;
		if (kol==2) bufper[0]=0x70|0x03;
		if (kol==3) bufper[0]=0x70|0x07;
		if (kol==4) bufper[0]=0x70|0x0F;

		if(WriteCom(1,&bufper[0])!=1)
		{	MessageOut("     #ПКО: Ошибка КЧ- нет передачи");
			throw(1);
		}
		rez=ReadCom(kol+1,&bufpr[0]);	//read OS
		if(rez!=kol+1)
		{	MessageOut("     #ПКО: Ошибка КЧ- ошибка приема");
			MessageOut(otl);
			throw(1);
		}
		if(bufpr[0]&0xf) //if(bufper[0]&0xf)
		{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",bufpr[0]); //bufper[0]
			throw(1);
		}
		for (i=0;i<kol;i++) *(pr+i)=bufpr[i+1];
	}
	catch(int e)
	{
		res = e;
	}
	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
//	чтение по программному адресу
int CPko::PkoRmp(UINT adr,int kol,UCHAR *per)
{
	UINT adrf=PtoF(adr);
	return(PkoRmf(adrf,kol,per));
}

//////////////////////////////////////////////////////////////////////////////////////
//	Чтение по физическому адресу
int CPko::PkoRmf(UINT adr,int kol,UCHAR *pr)
{
	int res=0;

	UCHAR bufpr[256],*prt,bufper[4],c;
	int kolt,i,a,b,rez;
	UINT adrt;
//	CString otl;
	union
	{
		UINT adrt;
		UCHAR c[4];
	}adu;

	try
	{
//запись на RA
	adrt=adr; kolt=kol; prt=pr;
//RA
	adu.adrt=adr;
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	if(PkoWr(RA,4,&adu.c[0])!=0) throw(1);
//===================================
// КП для RD
	adu.c[0]=0x20;
	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КП ОС=%.2x",adu.c[0]);
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
//установка вектора для первого чтения и чтение
	b=adrt&3; a=4-b; if (kol<a) a=kol;

	if(b==0) c=tabn0zap[a];
	if(b==1) c=tabn1zap[a];
	if(b==2) c=tabn2zap[a];
	if(b==3) c=tabn3zap[a];
	adu.c[0]=(UCHAR)(0x70|c);	//КЧ
	
	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КЧ- нет передачи");
		throw(1);
	}
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	rez=ReadCom((int)(1+a),&bufpr[0]);	//read
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЧ- нет ОС");
		throw(1);
	}
	if(bufpr[0]==0x78)
	{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",adu.c[0]);
		throw(1);
	}
	if(bufpr[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",adu.c[0]);
		throw(1);
	}
	for(i=0;i<a;i++) *(prt+i)=bufpr[1+i];

//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>	
	prt=prt+a; kolt=kolt-a;

	if(kolt==0) throw(0);
	adrt=adrt+4;	//перезапись адреса
	if((adrt&0xFC)==0)
	{
	// переустановка RA
		adu.adrt=adrt;
		if(PkoWr(RA,4,&adu.c[0])!=0) throw(1);
	}
// КП для RD
	adu.c[0]=0x20;
	if(WriteCom(1,&adu.c[0])!=1)
	{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
		throw(1);
	}

	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
		throw(1);
	}
	if(adu.c[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КП ОС=%.2x",adu.c[0]);
		throw(1);
	}

	for(;kolt>=4;kolt-=4)
	{
	//чтение средней части массива данных
		adu.c[0]=0x70|0xF;	//КЧ
		if(WriteCom(1,&adu.c[0])!=1)
		{	MessageOut("     #ПКО: Ошибка КЧ- нет передачи");
			throw(1);
		}
		rez=ReadCom(5,&bufpr[0]);	//read
		if(rez==0)
		{	MessageOut("     #ПКО: Ошибка КЧ- нет ОС");
			throw(1);
		}
		if(bufpr[0]==0x78)
		{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",bufpr[0]);
			throw(1);
		}
		if(bufpr[0]&0xf)
		{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",bufpr[0]);
			throw(1);
		}

		for(i=0;i<4;i++) *(prt+i)=bufpr[1+i];
		
		prt=prt+4;// kolt=kolt-4;
		adrt+=4;
		if((adrt&0xFC)==0)
		{
			adu.adrt=adrt;
			if (PkoWr(RA,4,&adu.c[0])!=0) throw(1);			
			adu.c[0]=0x20;
			if(WriteCom(1,&adu.c[0])!=1)
			{	MessageOut("     #ПКО: Ошибка КП- нет передачи");
				throw(1);
			}
			rez=ReadCom(1,&bufpr[0]);	//read OS
			if(rez==0)
			{	MessageOut("     #ПКО: Ошибка КП- нет ОС");
				throw(1);
			}			
			if(bufpr[0]&0xf)
			{	MessageOut("     #ПКО: Ошибка КП ОС=%.2x",bufpr[0]);
				throw(1);
			}
		}
	}
// чтение остатка массива
	if(kolt==0) throw(0);
	a=tabkzap[kolt];	// вектор для чтения остатка
	bufper[0]=(UCHAR)(0x70|a);


	if(WriteCom(1,bufper)!=1)
	{	MessageOut("     #ПКО: Ошибка КЧ- нет передачи");
		throw(1);
	}
	rez=ReadCom(kolt+1,&bufpr[0]);	//read
	if(rez==0)
	{	MessageOut("     #ПКО: Ошибка КЧ- нет ОС");
		throw(1);
	}
	if(bufpr[0]==0x78)
	{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",bufpr[0]);
		throw(1);
	}
	if(bufpr[0]&0xf)
	{	MessageOut("     #ПКО: Ошибка КЧ ОС=%.2x",bufpr[0]);
		throw(1);
	}

	for(i=0;i<kolt;i++)	*(prt+i)=bufpr[i+1];
	}
	
	catch(int e)
	{
		res=e;
	}

	return res;
}


// Moved
void CPko::MessageOut(LPCTSTR pstrFormat, ...)
{
	//if(!m_pOutWnd || m_pOutWnd->m_hWnd==NULL) return;

	static char pmess[16000]; memset(pmess,0,16000);
	va_list args;
	va_start(args, pstrFormat);
	vsprintf(pmess,pstrFormat,args);
	va_end(args);


	//static char pmess[16000]; memset(pmess,0,16000);
	//wchar_t* fmt = (wchar_t*)pstrFormat;
	//va_list args;
	//va_start(args, fmt);
	//vswprintf((wchar_t*)pmess, fmt, args);
	//va_end(args);


	//MessageBeep(0xFFFFFFFF);
	m_LogProc(pmess);
	//::SendMessage(m_pOutWnd->m_hWnd,WM_ECHO,(WPARAM)(&pmess[0]),0);
}

CPko::~CPko()
{
	DeInit();
	if (RS422Int->IsInitialized())
	{
		//MessageBox(NULL, "RS422 still active!", "Warning", 32);
		RS422Int->SetError("RS422 still active!");
	}
	delete RS422Int;
}

bool CPko::DeInit()
{
	MessageOut("#ПКО> Деинициализация");

	if (RS422Int->IsInitialized())
	{
		for (int vmI=0; vmI<RS422Int->s_iMaxVMs; vmI++)
		{
			if (m_ActiveVMs[vmI])
			{
				RS422Int->SwitchVM(VMs[vmI]);
				ChangeRate(9600);	//return COM rate back to 9600 FIXME! 
			}
		}
		return RS422Int->DeInitSerialPort();
	}	
	return true;
}

eCBK_VM CPko::GetCurrentVM() const
{
	return RS422Int->GetCurrentVM();
};

CPko::CPko(LogProc pLogProc, bool noSwitch) : m_bNoSpeedSwitch(noSwitch)
{ 
	m_LogProc = pLogProc;
	for (int vmI=0; vmI<RS422Int->s_iMaxVMs; vmI++)
	{
		m_ActiveVMs[vmI] = FALSE;
	}
	//InitPko(portname);
}


CBKPKO_API CPko* GetPkoInstance(LogProc pLogProc, bool noSwitch)
{
	//static CRom rom(pLogProc, NULL);
	//return &rom;

	return (new CPko(pLogProc, noSwitch));
}

CBKPKO_API void FreePkoInstance(CPko* ptr)
{
	delete ptr;
	ptr = NULL;
}


//// Backported from SOPDBG

int CPko::PkoWr26(UINT nom,int kol,UCHAR *per)
{
	UCHAR bufper[10],bufkzi[20];
	int rez;
	CString otl;
	bufper[0]=(UCHAR)(((UINT)0x20)|nom);
	rez=WriteCom(1,&bufper[0]);
	if(rez!=1)
	{
		MessageOut("#Команда КП");
	otl.Format("#Ошибка при передаче одного байта, передано %d байт",rez);
	MessageOut(otl); 
	}
	InKzi(kol,per,bufkzi);
	// vektor

	if (kol==1) bufper[0]=0x51;
	if (kol==2) bufper[0]=0x53;
	if (kol==3) bufper[0]=0x57;
	if (kol>=4) bufper[0]=0x5F;
	rez=WriteCom(1,&bufper[0]);
	rez=WriteCom((int)(2*kol),&bufkzi[0]);
	if(rez!=(2*kol))
	{
		MessageOut("#Команда КЗи");
	otl.Format("#Ошибка при передаче %d КЗи, передано %d КЗи",2*kol,rez);
	MessageOut(otl);
	}
	return(0);
}


int CPko::PkoWmf26(UINT adr,int kol,UCHAR *per)
{
	UCHAR bufper[2000],*pert,c;
	int  a,b,kolt;
	CString otl;
	UINT adrt;
	int otv;
	union 
	{
		UINT adrt;
		UCHAR c[4];
	}adu;
	int kz=0;

	kz=0;

	adrt=adr; kolt=kol; pert=per;
	//запись на RA
	//
	adu.adrt=adr;kz+=3;
	otv=PkoWr26(RA,4,&adu.c[0]);
	if (otv)
	{
		MessageOut("#Ошибка записи на RA");
		MessageOut("# ");
	otv=ReadCom(kz,bufper);
		return(1);
	}

	// КП для RD-----------------------
	adu.c[0]=0x20;
	kz+=1;
	if(WriteCom(1,&adu.c[0])!=1)
	{
		MessageOut("#Ошибка  при установке подадреса=0 ");
		MessageOut("# ");
		
	otv=ReadCom(kz,bufper);
	if(otv==0) MessageOut("# Нет ОС");
if(otv<kz)
{
	Sleep(10);
	otv+=ReadCom(kz,&bufper[otv-1]);
	if(otv<kz)
    { 
        MessageOut("# Нет ОС");
		return(1); 
    }
}
if(bufper[0]&0xF)
{ 
	MessageOut("#Ошибка в ОС");	return(1);
}

	}
	//===============================================
	//установка вектора для первой записи-----------------
	b=adrt&3; a=4-b; if (kol<a) a=kol;

	if(b==0) c=tabn0zap[a];
	if(b==1) c=tabn1zap[a];
	if(b==2) c=tabn2zap[a];
	if(b==3) c=tabn3zap[a];

	adu.c[0]=(UCHAR)(0x50|c);
	kz+=1;
	if(WriteCom(1,&adu.c[0])!=1)
	{
		MessageOut("#Ошибка DMA при установке RVI");
			MessageOut("# ");
	ReadCom(kz,bufper);
	return(1);
	}
	//========================================
	InKzi(a,pert,bufkzi);

	pert=pert+a; kolt=kolt-a;
	// write first КЗи-------------------------------
	kz+=1;
	if(WriteCom((2*a),&bufkzi[0])!=(2*a))
	{
		MessageOut("#Ошибка КЗи");
			MessageOut("# ");
	ReadCom(kz,bufper);
	}
	//===============================================
	if(kolt==0)
	{
	otv=ReadCom(kz,bufper); return(0);}
	//проверка необходимости записи адреса----------
	adrt=adrt+4;
	if((adrt&0xFC)==0)
	{
		// переустановка RA
	adu.adrt=adrt;
	kz+=3;
		if (PkoWr26(RA,4,&adu.c[0]))
	{
		MessageOut("#Ошибка записи на RA");
			MessageOut("# ");
	return(1);
	}
	//===================================
		// КП для RD-----------------------
		adu.c[0]=0x20;
	kz+=1;
		if(WriteCom(1,&adu.c[0])!=1)
		{
		MessageOut("#Ошибка  при установке подадреса=0 ");
		MessageOut("# ");
	ReadCom(kz,bufper);
		return(1);
		}
		//===============================================

	}
	//установка вектора для массовой записи----------------------
	bufper[0]=0x5F;
	kz+=1;
	WriteCom(1,&bufper[0]);
	//===================================================
	for(;kolt>=4;kolt-=4)
	{
		//запись средней части массива данных
	
	InKzi(4,pert,bufkzi);
	//запись----------------------------------------
	kz+=1;
	WriteCom(8,bufkzi);
	//=================================================
	adrt+=4; pert+=4;
	//провека необхoдимости перезаписи адреса--------------
	if((adrt&0xFC)==0)
	{
		adu.adrt=adrt;
		kz+=3;
	if (PkoWr26(RA,4,&adu.c[0]))
	{

		MessageOut("#Ошибка записи на RA");
			MessageOut("# ");
	ReadCom(kz,bufper);
		return(1);
	}
		// КП для RD-----------------------
		adu.c[0]=0x20;
	kz+=1;
		if(WriteCom(1,&adu.c[0])!=1)
		{
		MessageOut("#Ошибка  при установке подадреса=0 ");
		MessageOut("# ");
	otv=ReadCom(kz,bufper);
		return(1);
		}
	

	}

	}

	// дозапись остатка массива
	if(kolt==0)
	{
	otv=ReadCom(kz,bufper);
	if(otv==0) {
		MessageOut("# Нет ОС");return 1;
	}
if(otv<kz)
{
	Sleep(10);
	otv+=ReadCom(kz,&bufper[otv-1]);
	if(otv<kz)
    {
    MessageOut("# Нет ОС");
	return(1);
    }
}
if(bufper[0]&0xF){ 
	MessageOut("#Ошибка в ОС");	return(1);
}
//			otv=ReadCom(kz,bufper);
		return(0);
	}
	a=tabkzap[kolt];	// вектор для записи остатка
	bufper[0]=(UCHAR)(0x50|a);
	kz+=1;
	WriteCom(1,bufper);
	InKzi(kolt,pert,bufkzi);
	kz+=1;
	WriteCom(2*kolt,bufkzi);
	otv=ReadCom(kz,bufper);
	if(otv==0)  {
		MessageOut("# Нет ОС");return 1;
	}
	if(otv<kz)
	{
	Sleep(10);
	otv+=ReadCom(kz,&bufper[otv-1]);
	if(otv<kz) 
    {
     MessageOut("# Нет ОС");
	 return(1);
    }			    
	}
	if(bufper[0]&0xF){
		MessageOut("#Ошибка в ОС");	return(1);
	}
	return(0);
}


int CPko::PkoReset()
{
	MessageOut("#ПКО> Сброс машины");

				union {
			UINT w;
		UCHAR ch[4];
		}buf;

	buf.w=0x025;
	PkoWr(RReset,1,&buf.ch[0]);//break;
  Sleep(2);
	return(0);
}
////////////////////////////////////////////////////
int CPko::PkoInter()
{
	MessageOut("#ПКО> Останов машины");

			union {
			UINT w;
		UCHAR ch[4];
		}buf;
///////////////////////////// снять маску в RFM
	PkoWr(RAcCh,4,&buf.ch[0]);	// стоп

	buf.w=0;
		
	PkoWmf(0x08000048,4,&buf.ch[0]);

	buf.w=0x0400000;
	int otv=PkoWr(RAcCh,4,&buf.ch[0]);

	Sleep(3);
	return(otv);
}

int CPko::PkoWmpS(UINT adr,int kol,UCHAR *per)
{
	UINT adrf;
	

	adrf=PtoF(adr);
	if(PkoWmf(adrf,kol,per)) return(1);
	 return(0);
}

int CPko::PkoRmfast(UINT adr,int kol,UCHAR *pr)
{
	UCHAR *prt,bufper[4],c;
	int kolt,i,a,b,rez,kz=0;
	UINT adrt;
	CString otl;
	union
	{
		UINT adrt;
		UCHAR c[4];
	}adu;
	//запись на RA
	adrt=adr; kolt=kol; prt=pr;
	for(i=0;i<2047;i++) mask[i]=0;
	//RA---------------------------------------
	adu.adrt=adr;
	if (PkoWr(RA,4,&adu.c[0]))
	{

		MessageOut("#Ошибка записи на RA");
		MessageOut("# ");
		return(1);
	}
	//===================================
	// КП для RD---------------------------
	adu.c[0]=0x20;
	if(WriteCom(1,&adu.c[0])!=1)
	{
		MessageOut("#Ошибка  при установке подадреса=0 в ПДП при чтении");
		MessageOut("# ");
		return(1);
	}

	rez=ReadCom(1,&adu.c[0]);	//read OS
	if(rez==0)
	{
		MessageOut("#Команда КП, нет ОС");
		MessageOut("# ");
		return(1);
	}

	if(adu.c[0]&0xf)
	{

		otl.Format("#Команда КП,Ошибка OC= %02X ",adu.c[0]);
		MessageOut(otl);		MessageOut("# ");
		return(1);
	}
	//==================================================
	//установка вектора для первого чтения и чтение--------------
	b=adrt&3; a=4-b; if (kol<a) a=kol;

	if(b==0) 
	{
		mask[kz]=2; kz++;mask[kz]=1; kz++;mask[kz]=1; kz++;mask[kz]=1; kz++;mask[kz]=1; kz++;c=tabn0zap[a];}

	if(b==1){
		mask[kz]=2; kz++;mask[kz]=1; kz++;mask[kz]=1; kz++;mask[kz]=1; kz++;c=tabn1zap[a];}

	if(b==2){
		mask[kz]=2; kz++;mask[kz]=1; kz++;mask[kz]=1; kz++;c=tabn2zap[a];}

	if(b==3) {
		mask[kz]=2; kz++;mask[kz]=1; kz++;c=tabn3zap[a];}

	adu.c[0]=(UCHAR)(0x70|c);	//КЧ
	if(WriteCom(1,&adu.c[0])!=1)
	{
		MessageOut("#Ошибка DMA при выполнении команды КЧ");
		MessageOut("# ");
		return(1);
	}
	kolt=kolt-a;
	//------------------------------------------
	if(kolt==0)
	{
		rez=ReadCom(kz,&dan[0]);
		if(rez!=kz)
		{
			Sleep(8);//read
			rez+=ReadCom(kz-rez,&dan[rez]);
			if(rez!=kz)
			{
				otl.Format("#Мал массив прочитанных данных %d %d",kz,rez);
				MessageOut(otl);
				return 1;
			}
			for(i=0;i<kz;i++)
			{
				if(mask[i]==1)
				{
					*(prt)=dan[i];
					prt++;
				}
				if(mask[i]==2)
					if(dan[i]&0x0f)
					{
						otl.Format("#Ошибка в ОС 0x%X",dan[i]);
						return 1;
					}

			}
		}	return(0);
		//перепись данных
		return(0);
	}
	//-----------------------------------------
	adrt=adrt+4; 	mask[kz]=2;kz++;//перезапись адреса--------------------
	if((adrt&0xFC)==0)
	{
		// переустановка RA
		adu.adrt=adrt;
		mask[kz]=2;kz++;mask[kz]=2;kz++;mask[kz]=2;kz++;
		if (PkoWrfast(RA,4,&adu.c[0]))
		{
			MessageOut("#Ошибка записи на RA");
			MessageOut("# ");
			return(1);
		}
	}
	// КП для RD
	adu.c[0]=0x20;mask[kz]=2;kz++;
	if(WriteCom(1,&adu.c[0])!=1)
	{
		MessageOut("#Ошибка  при установке подадреса=0 в ПДП при чтении");
		MessageOut("# ");
		return(1);
	}

	//===================================================
	for(;kolt>=4;kolt-=4)
	{
		//чтение средней части массива данных
		adu.c[0]=0x70|0xF;	//КЧ
		mask[kz]=2;kz++;mask[kz]=1;kz++;mask[kz]=1;kz++;mask[kz]=1;kz++;mask[kz]=1;kz++;
		if(WriteCom(1,&adu.c[0])!=1)
		{
			MessageOut("#Ошибка DMA при выполнении команды КЧ");
			MessageOut("# ");
			return(1);
		}

		adrt+=4; 
		//////////_________________________________________
		if((adrt&0xFC)==0)
		{
			adu.adrt=adrt;
			mask[kz]=2;kz++;mask[kz]=2;kz++;mask[kz]=2;kz++;
			if (PkoWrfast(RA,4,&adu.c[0]))
			{
				MessageOut("#Ошибка записи на RA");
				MessageOut("# ");
				return(1);
			}
			mask[kz]=2;kz++;
			adu.c[0]=0x20;

			if(WriteCom(1,&adu.c[0])!=1)
			{
				MessageOut("#Ошибка  при установке подадреса=0 в ПДП");
				MessageOut("# ");
				return(1);
			}
			mask[kz]=2;kz++;	
		}
	}
	//----------------------------------------------
	// чтение остатка массива
	if(kolt==0) 
	{
		rez=ReadCom(kz,&dan[0]);
		if(rez!=kz)
		{
			Sleep(8);//read
			rez+=ReadCom(kz-rez,&dan[rez]);
			if(rez!=kz)
			{
				otl.Format("#Мал массив прочитанных данных %d %d",kz,rez);
				MessageOut(otl);
				return 1;
			}
			for(i=0;i<kz;i++)
			{
				if(mask[i]==1)
				{
					*(prt)=dan[i];
					prt++;
				}
				if(mask[i]==2)
					if(dan[i]&0x0f)
					{
						otl.Format("#Ошибка в ОС 0x%X",dan[i]);
						return 1;
					}

			}
		}	return(0);
		return(0);
	}
	//-----------------------------------------
	if(kolt==0)
	{
		mask[kz]=2;kz++;	
	}
	if(kolt==1)
	{
		mask[kz]=2;kz++;	mask[kz]=1;kz++;	
	}
	if(kolt==2)
	{
		mask[kz]=2;kz++;	mask[kz]=1;kz++;	
		mask[kz]=1;kz++;	
	}
	if(kolt==3)
	{
		mask[kz]=2;kz++;	mask[kz]=1;kz++;	
		mask[kz]=1;kz++;	
		mask[kz]=1;kz++;	
	}

	a=tabkzap[kolt];	// вектор для чтения остатка
	bufper[0]=(UCHAR)(0x70|a);

	WriteCom(1,bufper);	//КЧ

	//	rez=ReadCom(kolt+1,&bufpr[0]);	//read
	//	if(rez==0)
	//	{
	//		MessageOut("#Команда КЧ, нет ответа от ЦВМ, чтение массива");
	//		MessageOut("# ");
	//	return(1);
	//	}
	//	if(bufpr[0]==0x78)
	//	{
	//	otl.Format("#Команда КЧ,Ошибка OC= %02X ",bufpr[0]);
	//	MessageOut(otl);		MessageOut("# ");
	//	return(1);
	//	}
	//	if(bufpr[0]&0xf)
	//	{
	//	otl.Format("#Команда КЧ,Ошибка OC= %02X ",bufpr[0]);
	//	MessageOut(otl);		MessageOut("# ");
	//	return(1);
	//	}
	//	for(i=0;i<kolt;i++)
	//	{
	//		*(prt+i)=bufpr[i+1];
	//	}
	rez=ReadCom(kz,&dan[0]);
	if(rez!=kz)
	{
		Sleep(8);//read
		rez+=ReadCom(kz-rez,&dan[rez]);
		if(rez!=kz)
		{
			otl.Format("#Мал массив прочитанных данных %d %d",kz,rez);
			MessageOut(otl);
			return 1;
		}
		for(i=0;i<kz;i++)
		{
			if(mask[i]==1)
			{
				*(prt)=dan[i];
				prt++;
			}
			if(mask[i]==2)
				if(dan[i]&0x0f)
				{
					otl.Format("#Ошибка в ОС 0x%X",dan[i]);
					MessageOut(otl);
					return 1;
				}

		}
	}	return(0);
}

int CPko::PkoWrfast(UINT nom,int kol,UCHAR *per)
{
	UCHAR bufper[70],bufkzi[20];
	int rez;
	CString otl;
	bufper[0]=(UCHAR)(((UINT)0x20)|nom);
	rez=WriteCom(1,&bufper[0]);
	if(rez!=1)
	{
		MessageOut("#Команда КП");
	otl.Format("#Ошибка при передаче одного байта, передано %d байт",rez);
	MessageOut(otl); 
	}
	InKzi(kol,per,bufkzi);
	// vektor

	if (kol==1) bufper[0]=0x51;
	if (kol==2) bufper[0]=0x53;
	if (kol==3) bufper[0]=0x57;
	if (kol>=4) bufper[0]=0x5F;
	rez=WriteCom(1,&bufper[0]);
	rez=WriteCom((int)(2*kol),&bufkzi[0]);
	if(rez!=(2*kol))
	{
		MessageOut("#Команда КЗи");
	otl.Format("#Ошибка при передаче %d КЗи, передано %d КЗи",2*kol,rez);
	MessageOut(otl);
	}
	return(0);
}


int CPko::PkoWr1(UINT nom,int kol,UCHAR *per)
{
	UCHAR bufper[10],bufpr[10],bufkzi[20];
	int rez;
	CString otl;
	bufper[0]=(UCHAR)(((UINT)0x20)|nom);
	rez=WriteCom(1,&bufper[0]);
	if(rez!=1)
	{
	//	prmdier("#Команда КП");
	//otl.Format("#Ошибка при передаче одного байта, передано %d байт",rez);
	//prmdier(otl); 
	}
	rez=ReadCom(1,&bufpr[0]);	//read OS
	if(rez==0)
	{
		//prmdier("#Команда КП, нет ОС");
	return(1);
	}
	if(bufpr[0]&0xf)
	{
		//otl.Format("# Команда КП=%02X",bufper[0]);
	//prmdier(otl);
	//otl.Format("#Ошибка, OC= %02X ",bufpr[0]);
	//prmdier(otl);
		return(2);
	}
	InKzi(kol,per,bufkzi);
	// vektor

	if (kol==1) bufper[0]=0x51;
	if (kol==2) bufper[0]=0x53;
	if (kol==3) bufper[0]=0x57;
	if (kol>=4) bufper[0]=0x5F;
	rez=WriteCom(1,&bufper[0]);
	rez=ReadCom(1,&bufpr[0]);	//read OS
	if(rez==0)
	{
	//	prmdier("#Команда КЗв, нет ОС");
	return(3);
	}
	if(bufpr[0]&0xf)
	{
	// otl.Format("# Команда КЗв=%02X",bufper[0]);
	// prmdier(otl);
	// otl.Format("#Ошибка, OC= %02X ",bufpr[0]);
	// prmdier(otl);
		return(4);
	}
	rez=WriteCom((int)(2*kol),&bufkzi[0]);
	if(rez!=(2*kol))
	{
	//	prmdier("#Команда КЗи");
	//otl.Format("#Ошибка при передаче %d КЗи, передано %d КЗи",2*kol,rez);
	//prmdier(otl);
	}
	rez=ReadCom(1,&bufper[0]);	//read OS
	if(rez==0)
	{
	//	prmdier("#Команда КЗи, нет ОС");
	return(5);
	}
	if(bufper[0]&0xf)
	{
	//prmdier("#Команда КЗи");
	//otl.Format("#Ошибка, OC= %02X ",bufper[0]);
	//prmdier(otl);
		return(6);
	}
	return(0);
}


int CPko::PkoWmpSet(UINT adr,int kol,UCHAR *per)
{
	UINT contact,adrf,adrrab;
	int i;
	CString otl;
	union
	{
		UINT adr;
		UCHAR c[4];
	}d;

	adrf=PtoF(adr);
	if(PkoWmf(adrf,kol,per)) return(1);
	if((0xA0000000<=adr)&&(0xBFFFFFFF>=adr)) return(0);
	// запись адреса
	
	adrrab=PtoF(adr_mail+adr_contact);
	PkoRmf(adrrab,4,&d.c[0]);
	contact=d.adr;

	if( (contact!=TYPMES_OK)&&(contact!=TYPMES_SPOK)&&
		(contact!=TYPMES_SPGO)&&(contact!=TYPMES_ER)&&
		(contact!=TYPMES_BADEXC)&&(contact!=TYPMES_SPER)&&
		(contact!=TYPMES_TMW2))
	{
		MessageOut("# Процессор не в динамическом останове, инвалидизация кеша не произведена");
		return(0);
	}

	adrrab=PtoF(adr_mail+adr_maila);
	d.adr=adr; 
	
	if(PkoWmf(adrrab,4,&d.c[0]))

	{
		MessageOut("# Ошибка при записи слова в ЭЦМ");
		return(1);
	}
	//  запись размера области
	adrrab=PtoF(adr_mail+adr_maill);
	d.adr=(UINT)kol; 
	if(PkoWmf(adrrab,4,&d.c[0]))
	{
		MessageOut("# Ошибка при записи слова в ЭЦМ");
		return(1);
	}
	//  запись CONTACT
	
	adrrab=PtoF(adr_mail+adr_contact);
	d.adr=0xD000CACE; 
	if(PkoWmf(adrrab,4,&d.c[0]))
	{
		MessageOut("# Ошибка при записи слова в ЭЦМ");
		d.adr=contact;
		PkoWmf(adrrab,4,&d.c[0]);
		return(1);
///////!!!!!!!!!!!!!!!!!!!!!!!
	}

	Sleep(1);
	if(!((0xA0000000<=adr)&&(0xBFFFFFFF>=adr))) //return(0);
	{
		int k=0;
		for(;;)
		{
			if(k==200)
			{
				MessageOut("# Ошибка инвалидизации кеша, при динамическом останове");
				return 1;
			}

			Sleep(2);
			adrrab=PtoF(adr_mail+adr_contact);
			PkoRmf(adrrab,4,&d.c[0]);
			if(d.adr!=0xD000CACE) break;

			k++;
		}

		Sleep(3);

		for(i=0;i<200;i++)
		{
			Sleep(2);
			PkoRmf(adrrab,4,&d.c[0]);
			if(d.adr==0x1234)	break;
		}

		if(i>190)
		{
			MessageOut("# Ошибка инвалидизации кеша");
			return 1;
		}

		Sleep(5);
		d.adr=contact;
		PkoWmf(adrrab,4,&d.c[0]);
	}

	return(0);
}

bool CPko::ClearBuffer()
{
	MessageOut("#ПКО> Очистка буфера");

	RS422Int->ClearQueue();
	return true;
}