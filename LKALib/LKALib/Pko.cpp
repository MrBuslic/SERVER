////////////////////////////////////////////////////////////////////
// Pko.cpp

//#include "stdafx.h"
#include "Pko.h"
#include "serial.h"

#include "dbginfo.h"
#include "symbolic.h"

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
// CPko
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////


int CPkoImpl::WriteA32(const char* imagePath)
{
	CString sNm(imagePath);
  echo("###I   Начало записи образа A32 %s", imagePath);

  UINT8* pBuf=NULL;
	CEDI* pEDI = NULL;
	CPtrList* pfdiLst=NULL;
  CDbgInfo	DbgInfo;

  int res = 0;
  try
	{// load debug information		
		THROW_ERROR(DbgInfo.diLoad(sNm,TRUE,&pEDI));
	
	// write codes into memory
		UINT8 par[4]; THROW_ERROR(pkoGetPAR(&par[0]));

		pfdiLst = pEDI->ediGetFdiLst();
		
		POSITION pos = pfdiLst->GetHeadPosition();
		while(pos!= NULL)
		{	CEDI::CFDI* pFDI = (CEDI::CFDI*)(pfdiLst->GetNext(pos));
			if(pFDI!=NULL && pFDI->a2bLst.GetSize()>0)
			{	
				int cnt = pFDI->a2bLst.GetSize();
				/* побайтовая запись
				for(int i=0;i<cnt;i++)
				{	UINT32 fa;
					THROW_ERROR(CSym::S2F(pFDI->a2bLst[i].a,fa,&par[0]));
					THROW_ERROR(pPko->WriteByte(fa,pFDI->a2bLst[i].b));
				}*/	
								
				if(cnt>1)
				{	pBuf = new UINT8[cnt]; ZeroMemory(pBuf,cnt);

					UINT32 wrAdr;
					THROW_ERROR(CSym::S2F(pFDI->a2bLst[0].a,wrAdr,&par[0]));
					pBuf[0] = pFDI->a2bLst[0].b;
					
					int j=1;
					for(int i=1; i<cnt; i++)
					{
						UINT32 a1,a2;
						THROW_ERROR(CSym::S2F(pFDI->a2bLst[i-1].a,a1,&par[0]));
						THROW_ERROR(CSym::S2F(pFDI->a2bLst[i].a,a2,&par[0]));
						if((a2-a1)==1) 
              pBuf[j++] = pFDI->a2bLst[i].b;
						else
						{
							if(pkoWriteData(wrAdr,j,pBuf)!=0) 
                throw(int)ERROR_REALIZE;
							ZeroMemory(pBuf,cnt);
							wrAdr = a2;
							pBuf[0] = pFDI->a2bLst[i].b; j=1;
						}				
					}
					if(pkoWriteData(wrAdr,j,pBuf)!=0) 
            throw(int)ERROR_REALIZE;
					if(pBuf)
          { 
            delete pBuf; 
            pBuf=NULL;
          }
				}
				else
				{	
          UINT32 fa;
					THROW_ERROR(CSym::S2F(pFDI->a2bLst[0].a,fa,&par[0]));
					THROW_ERROR(pkoWriteByte(fa,pFDI->a2bLst[0].b));
				}							
			}
			pFDI->a2bLst.RemoveAll();
		}
	}
	catch(int ee){res = ee;	}
	catch( CFileException *e )
	{	
    //e->ReportError();
		res = ERROR_COMMAND;		
	}
	if(pfdiLst && pEDI) pEDI->ediReleaseFdiLst();
	if(pBuf!=NULL) delete []pBuf;

//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!	

  echo("###I   Завершение записи образа A32 %s, результат = %i", imagePath, res);
  return res;
}

////////////////////////////////////////////////////////////
void CPkoImpl::echo(LPCTSTR pstrFormat, ...)
{
	va_list args;
	va_start(args, pstrFormat);
	char pmess[1024]; memset(pmess,0,1024);
	vsprintf(pmess,pstrFormat,args);
	va_end(args);
    if (m_pLogProc)
        m_pLogProc(pmess);
    else
      printf(pmess);
      printf("\n");
	//__ECHO(FALSE,pmess);
}

bool CPkoImpl::switchVM(int vmId)
{
    if ((vmId < 0) || (vmId > 3))
        return false;

    if(!m_pSerial || !m_isInitialized) 
        return false;

    echo(" # ПКО: Переключение ВМ (%i)", vmId);
    if (!m_pSerial->SwitchVM(VMs[vmId]))
      return false;

    //return ChangeRate(CBR_115200);
    return true;
}

//////////////////////////////////////////////////////////////////////////////////////

int CPkoImpl::pkoWatchDog(BOOL state)
{
  if(!m_pSerial || !m_isInitialized) return ERROR_INIT;

  PKO_LOCK;

  try
  {
    if(!m_pSerial || !m_isInitialized) throw(int)(-1);

    W2DW data; 
    data.dw = pkoGetRAcCh();
    if (state)
      data.dw |= 0x01;
    else
      data.dw &= (~0x01);

    if (pkoWriteReg(RAcCh,1,&data.b[0])!=0)
      throw (int)ERROR_REALIZE;

    return ERROR_NO;
  }
  catch(...)
  {
    if(state) 
      echo("###E   ПКО: Ошибка при снятии блокировки сторожевого таймера");
    else 
      echo("###E   ПКО: Ошибка при блокировке сторожевого таймера");
    return ERROR_REALIZE;
  }
}

int CPkoImpl::pkoONCE(BOOL	on)
{
	if(!m_pSerial || !m_isInitialized) return ERROR_INIT;

	PKO_LOCK;

	int res = 0;

	try
	{
	
	if(!m_pSerial || !m_isInitialized) throw(int)(-1);

	int rez;
	UCHAR c[4];
	
// выбор RReset
	_selReg(RReset);
//установка вектора для первой записи	
	c[0]=0x54;
	if(WriteCom(1,&c[0])!=1)
	{	echo(" # ПКО:Ошибка при передаче");
		throw(int)(1);
	}
	rez=ReadCom(1,&c[0]);	//read OS
	if(rez==0)
	{	echo(" # ПКО:Команда КЗв: нет ОС");
		throw(int)(1);
	}
	if(c[0]!=0x50)
	{	echo(" # ПКО:Команда КЗв: OC= 0x%.2X",c[0]);
		throw(int)(1);
	}

	c[0] = 0x40; c[1] = (on)? 0x44:0x40;
// запись КЗи
	if(WriteCom(2,&c[0])!=2)
	{	echo(" # ПКО:Ошибка при передаче");
		throw(int)(1);
	}
	rez=ReadCom(1,&c[0]);	//read OS
	if(rez==0)
	{	echo(" # ПКО:Команда КЗи: нет ОС");
		throw(int)(1);
	}
	if(c[0]!=0x40)
	{	echo(" # ПКО:Команда КЗи: OC= 0x%.2X",c[0]);
		throw(int)(1);
	}
	}
	catch(...)
	{
		if(on) echo("###E   ПКО: Ошибка при включении режима ONCE");
		else echo("###E   ПКО: Ошибка при отключении режима ONCE");
		res = 1;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CPkoImpl::pkoInitPko(LPCTSTR comName, int dw, BOOL doRegReset)
{
	PKO_LOCK;

	BOOL res = TRUE;
	try
	{
		if(m_pSerial != NULL){ CloseHandle(m_pSerial); m_pSerial = NULL; }

		echo("###I   Инициализация ПКО");
		if(m_pSerial==NULL)
		{
			echo("###I   ПКО: Выбран канал %s",comName);
		//---------------------------------------------------------------------------
		// open serial communications device
            //m_pSerial = new RS422("VXI0:10::INSTR");
            m_pSerial = new RS422((ViPChar)comName);
            m_pSerial->InitSerialPort();
            m_pSerial->SwitchVM(VM0);
			//m_pSerial=CreateFile(	comName, GENERIC_READ|GENERIC_WRITE,
			//					0, NULL, OPEN_EXISTING,
			//					FILE_ATTRIBUTE_NORMAL, NULL);

			//if(m_pSerial==INVALID_HANDLE_VALUE)
			//{
			//	::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
			//					"Инициализация ПКО",MB_OK|MB_ICONINFORMATION);
			//	m_pSerial=NULL;
			//	throw(int)(1);
			//}
		//---------------------------------------------------------------------------
		// change setting for a serial communications device
		//	DCB dcb;
		//	
		//	if(!GetCommState(m_pSerial,&dcb))
		//	{
		//		::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
		//						"Инициализация ПКО",MB_OK|MB_ICONINFORMATION);
		//		throw(int)(1);
		//	}
		//
		//	dcb.BaudRate	= CBR_9600;
		//	dcb.ByteSize	= 8;
		//	dcb.Parity		= ODDPARITY;
		//	dcb.StopBits	= 2;
		//	dcb.fBinary		= 1;
		//	dcb.fDtrControl = DTR_CONTROL_DISABLE;
		//	dcb.fRtsControl = RTS_CONTROL_DISABLE;
		//	
		//	if(!SetCommState(m_pSerial,&dcb))
		//	{
		//		::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
		//						NULL,MB_OK|MB_ICONINFORMATION);
		//		throw(int)(1);
		//	}
		////---------------------------------------------------------------------------
		//// change the time-out parameters for a communications device
		//	COMMTIMEOUTS tout;
		//	if(!GetCommTimeouts(m_pSerial,&tout))
		//	{
		//		::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
		//						NULL,MB_OK|MB_ICONINFORMATION);
		//		throw(int)(1);
		//	}
		//	tout.ReadIntervalTimeout			= 10;
		//	tout.ReadTotalTimeoutMultiplier		= 10;
		//	tout.ReadTotalTimeoutConstant		= 50;
		//	tout.WriteTotalTimeoutMultiplier	= 0;
		//	tout.WriteTotalTimeoutConstant		= 0;
		//	
		//	if(!SetCommTimeouts(m_pSerial,&tout))
		//	{
		//		::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
		//						NULL,MB_OK|MB_ICONINFORMATION);
		//		throw(int)(1);
		//	}
		////---------------------------------------------------------------------------
			m_isInitialized = TRUE;
			m_dataWidth = dw;
		////---------------------------------------------------------------------------
		//// изменение скорости
      for (int i=0; i<LKA_VM_COUNT; ++i)
      {
        if (!switchVM(i))
          continue;
        if (!ChangeRate(CBR_115200))
          ; //continue;

        pkoClearBuffer();
        echo("==========> STARTING REG RESET");
        if(doRegReset) 
          InitReg();
      };
		//---------------------------------------------------------------------------			
		//	инициализация регистров
		}
	}
	catch(...)
	{
		echo("###E   ПКО: Ошибка инициализации");
		Beep(200,200);
		res = FALSE;
	}

	return res;
}

////////////////////////////////////////////////////////////////////////
void CPkoImpl::pkoDeinitPko()
{
	if(!m_isInitialized) return;
	PKO_LOCK;
  for (int i=0; i<LKA_VM_COUNT; ++i)
  {
    if (!switchVM(i))
      continue;
    ChangeRate(CBR_9600);	//return COM rate back to 9600
  }

	if(m_pSerial != NULL)
    { 
        //CloseHandle(m_pSerial); 
        delete m_pSerial;
        m_pSerial = NULL; 
    }

	m_isInitialized = FALSE;
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
BOOL CPkoImpl::InitReg()
{
	echo("###I   Инициализация регистров ПКО");		

	BOOL res = TRUE;
	try
	{	W2DW data; data.dw = 0x45;
		echo("#I   ПКО: Запись %X на регистр RAcR",data.dw);
		if(Wr(RAcR,3,&data.b[0])!=0) throw(int)(1);

		echo("#I   ПКО: Запись %X на регистр RAcW",data.dw);
		if(Wr(RAcW,3,&data.b[0])!=0) throw(int)(1);


		data.dw = m_dataWidth;
		echo("#I   ПКО: Запись %X на регистр RAMod",data.dw);
		if(Wr(RAMod,3,&data.b[0])!=0)throw(int)(1);
		
		data.dw = 0x00;
		echo("#I   ПКО: Запись %X на регистр RAcCh",data.dw);
		if(Wr(RAcCh,3,&data.b[0])!=0) throw(int)(1);
		echo("#I   ПКО: Запись %X на регистр RRec",data.dw);
		if(Wr(RRec,3,&data.b[0])!=0) throw(int)(1);
		echo("#I   ПКО: Запись %X на регистр REvnt",data.dw);
		if(Wr(REvnt,3,&data.b[0])!=0) throw(int)(1);
	}
	catch(int)
	{
		res = FALSE;
		echo("###E   Ошибка инициализации регистров ПКО");
	}

	return res;
}

BOOL CPkoImpl::ChangeRate(DWORD BaudRate)
{
	if(!m_pSerial || !m_isInitialized) return FALSE;

	if(	_changeRatePko(BaudRate)!=0 ||
		_changeRateCom(BaudRate)!=0)
	{	
		DWORD rateArray[3] = {CBR_9600,CBR_57600,CBR_115200};
		for(int i=0;i<3;++i)
		{	if(_changeRateCom(rateArray[i])==0)
			{	if(	_changeRatePko(BaudRate)==0 &&
					_changeRateCom(BaudRate)==0) return TRUE;
			}
		}	
	}else return TRUE;

	return FALSE;
}
////////////////////////////////////////////////////////////////////////
int CPkoImpl::_changeRateCom(DWORD BaudRate)
{
	int res = 0;
	try
	{	CString speed;
		switch(BaudRate)
		{	case(CBR_9600):	speed = "9600"; break;
			case(CBR_57600): speed = "57600"; break;
			case(CBR_115200): speed = "115200"; break;
			default: speed = "9600"; break;
		}
	//------------------------------------------------------------------
	// change COM rate
		echo("#I   COM: Установка скорости обмена: %s",speed);

		//int r;
		//DCB dcb;
		//r = GetCommState(m_pSerial,&dcb);
		//if(!r)
		//{	::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
		//					NULL,MB_OK|MB_ICONINFORMATION);
		//	throw(int)(1);	}

		//dcb.BaudRate = BaudRate;
		//r = SetCommState(m_pSerial,&dcb);
		//if(!r)
		//{	::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
		//					NULL,MB_OK|MB_ICONINFORMATION);
		//	throw(int)(1);	}	
    if (!m_pSerial->ChangeSerialSpeed(BaudRate))
      throw(int)(1);
	}
	catch(int e)
	{
		echo("###E   COM: Ошибка изменения скорости передачи");
		res = e;
	}

	return res;

}

////////////////////////////////////////////////////////////////////////
int CPkoImpl::_changeRatePko(DWORD BaudRate)
{
	int res=0;
	try
	{
		UCHAR buf[5]; ZeroMemory(buf,5);
		CString speed;
		switch(BaudRate)
		{	case(CBR_9600): buf[0]=0; speed = "9600"; break;
			case(CBR_57600): buf[0]=1; speed = "57600"; break;
			case(CBR_115200): buf[0]=2; speed = "115200"; break;
			default: buf[0]=0x0;	speed = "9600"; break;
		}
	//------------------------------------------------------------------
	// change rate
		echo("#I   ПКО: Установка скорости обмена: %s",speed);
		if(Wr(RRate,1,&buf[0])!=0) throw(int)(1);
		Sleep(30);
	}
	catch(int e)
	{
		echo("###E   ПКО: Ошибка изменения скорости передачи");
		res = e;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::WriteCom(int col,UCHAR* buf)
{

	//DWORD kol;
//	BOOL fSuccess=WriteFile(m_pSerial, buf, col, &kol, NULL);
    BOOL fSuccess = (m_pSerial->WriteData(col, buf) == col);
    if(!fSuccess)
	{
/*		::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
							NULL,MB_OK|MB_ICONINFORMATION);
*/
		return(col);
	}
	

	return((int)col);
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::ReadCom(int col,UCHAR* buf)
{

	//DWORD kol;
	//BOOL fSuccess=ReadFile(m_pSerial, buf, col, &kol, NULL);
    BOOL fSuccess = (m_pSerial->ReadData(col, buf) == col);
	if(!fSuccess)
	{
/*		::MessageBox(	AfxGetMainWnd()->m_hWnd,GetSystemMessage(GetLastError()),
						NULL,MB_OK|MB_ICONINFORMATION);
*/
		return(0);
	}

	return((int)col);
}

//////////////////////////////////////////////////////////////////////////////////////
void CPkoImpl::_inKzi(int byteCnt, UCHAR* pBufIn, UCHAR* pBufOut)
{
	int i,j;
	UCHAR a;

	for(i=0,j=0;i<byteCnt;)
	{
		a=pBufIn[i]; a=(UCHAR)(a&0xF);
		a=(UCHAR)(a|((UCHAR)(0x40)));
		pBufOut[j]=a;
		a=(UCHAR)(pBufIn[i]);
		a=(UCHAR)(a>>4);
		a=(UCHAR)(a&((UCHAR)0xF));
		a=(UCHAR)(a|0x40);
		pBufOut[j+1]=a;
		i++; j+=2;
	}
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::_selReg(UCHAR regAdr)
{
/*	Функция: выбор регистра
	regAdr	- адрес регистра			
*/
	int out = 0;
	

	try
	{
	int rez;
	UCHAR c[4];

	c[0]=(UCHAR)(((ULONG)0x20)|regAdr);
	UINT8 ans = c[0]&0xF0;
	if(WriteCom(1,&c[0])!=1)
	{	echo(" # ПКО:Ошибка при передаче");
		throw(int)(1);
	}
	rez=ReadCom(1,&c[0]);	//read OS
	if(rez==0)
	{	echo("# ПКО:Команда КП: нет ОС");
		throw(int)(1);
	}
	if(c[0]!=ans)
	{	echo(" # ПКО:Команда КП: OC= 0x%.2X ",c[0]);
		throw(int)(1);
	}
	}
	catch(int e)
	{
		out = e;
	}


	return out;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::_sendData(int byteCnt,UCHAR *pBuf, UINT32* pAdr)
{
/*	Функция: передача данных в порт
	Должны быть установлены значения на RA и выбран RD
	byteCnt - количество передаваемых байтов(1-3)
	pBuf	- буфер с данными
	pAdr	- физический адрес
			используется для определения КЗв при передаче байта
			при записи регистра или слова =NULL
*/
	int out = 0;
	
	UCHAR* pBufKzi=NULL;

	try
	{

	int rez;
	UCHAR c[4];

	if(byteCnt==0) return(0);
	
	if(byteCnt==1) c[0] = ((pAdr) && ((*pAdr)&0x01)==0x01)? 0x52:0x51; else
	if(byteCnt==2) c[0] = 0x53; else
	if(byteCnt>=3){ byteCnt=3; c[0] = 0x57;}
	
	if(WriteCom(1,&c[0])!=1)
	{	echo(" # ПКО:Ошибка при передаче");
		throw(int)(1);
	}
	
	rez=ReadCom(1,&c[0]);	//read OS
	if(rez==0)
	{	echo(" # ПКО:Команда КЗв: нет ОС");
		throw(int)(1);
	}
	if(c[0]!=0x50)
	{	echo(" # ПКО:Команда КЗв: OC= 0x%.2X",c[0]);
		throw(int)(1);
	}
//формирование КЗи
	pBufKzi = new UCHAR[byteCnt*2 +1];
	_inKzi(byteCnt,pBuf,pBufKzi);
	
// КЗи
	if(WriteCom((byteCnt*2),&pBufKzi[0])!=(byteCnt*2))
	{
		echo(" # ПКО:Ошибка при передаче");
		throw(int)(1);
	}
	rez=ReadCom(1,&c[0]);	//read OS
	if(rez==0)
	{	echo(" # ПКО:Команда КЗи: нет ОС");
		throw(int)(1);
	}
	if(c[0]!=0x40)
	{	echo(" # ПКО:Команда КЗи: OC= 0x%.2X",c[0]);
		throw(int)(1);
	}
	}
	catch(int e)
	{
		out = e;
	}

	if(pBufKzi!=NULL) 
        delete[] pBufKzi;

	return out;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::_receiveData(int byteCnt,UCHAR *pBuf, UINT32* pAdr)
{
/*	Функция: получение данных из порта
	Должны быть установлены значения на RA и выбран RD
	byteCnt - количество получаемых байтов (1-2) !!!!!
	pBuf	- буфер с данными
	pAdr	- физический адрес
			используется для определения КЧ при приеме байта
			при чтении регистра =NULL
*/
	int out=0;
	try
	{
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
//	if(pAdr) __TRC("#_receiveData(%d,0x%.8X)",byteCnt,*pAdr);
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
	int rez;
	UCHAR c[4];

	if(byteCnt==0) throw(int)(0);
	
	if(byteCnt==1) c[0] = ((pAdr)&&((*pAdr)&0x01)==0x01)? 0x72:0x71; else
	if(byteCnt>=2){ byteCnt=2; c[0] = 0x73;}
	
	if(WriteCom(1,&c[0])!=1)
	{	echo(" # ПКО:Ошибка при передаче");
		throw(int)(1);
	}
	rez=ReadCom(2,&c[0]);	//read OS	!!!!!!!!!!!!!!!!!!!!!
	if(rez!=2)
	{	if(rez==1)
		{	if((c[0]&0xF0)==0x70) //it's OS
			{	echo(" # ПКО:Команда КЧ: OC= 0x%.2X ",c[0]);
				throw(int)(1);
			}
		}
		else
		{	echo(" # ПКО:Команда КЧ: Ошибка");
			throw(int)(1);
		}
	}

	for (int i=0;i<byteCnt;i++)	/* *(pBuf+i)=c[i];*/ pBuf[i] = c[i];
	}
	catch(int e)
	{
		out = e;	
	}
	
	return out;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::Wr(UCHAR regAdr,int byteCnt,UCHAR *pBuf)
{
/*	Функция: запись на регистр ПКО
	byteCnt - количество передаваемых байтов(1-3)
*/
	if(!m_pSerial || !m_isInitialized) return(1);

	int i=byteCnt;
	if(regAdr==RAcCh){ do{ m_RAcCh.b[--i]=pBuf[i]; }while(i>0);  }
	else if(regAdr==RAcW){ do{ m_RAcW.b[--i]=pBuf[i]; }while(i>0); }
	else if(regAdr==RAcR){ do{ m_RAcR.b[--i]=pBuf[i]; }while(i>0); }
	
	int res = 0;
    if(_selReg(regAdr)!=0)
    {	
        echo("###E   ПКО: Ошибка 1 записи регистра %d",regAdr);
        return 1;
    }

    if(_sendData(byteCnt,pBuf)!=0)
    {	
        echo("###E   ПКО: Ошибка 2 записи регистра %d",regAdr);
        return 1;
    }

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::Rr(UCHAR regAdr,int byteCnt,UCHAR *pBuf)
{
/*	Функция: чтение регистра ПКО
	byteCnt - количество передаваемых байтов(1-2)	
*/
	if(!m_pSerial || !m_isInitialized) return(1);

	int res = 0;
	if((_selReg(regAdr)!=0) || (_receiveData(byteCnt,pBuf)!=0))
	{	res = 1;
		echo("###E   ПКО: Ошибка чтения регистра %d",regAdr);
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::WdF(ULONG adr,int byteCnt,UCHAR *pBuf)
{
/*	Функция: запись данных по физическому адресу
	adr		- физический адрес
	byteCnt - количество байт
	pBuf	- буфер байтов
			Передача производится пословно с автоинкрементом
*/
	if(!m_pSerial || !m_isInitialized) return(1);

	int res = 0;                              
	int otv;
	W2DW data;
	BOOL ai=FALSE;	// автоинкремент

	try
	{	
	if(byteCnt==0) throw(int)(0);
		int i=0;
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись первого байта, если массив начинается с нечетного адреса
		if((adr&0x01)==0x01)
		{
		//запись на RA
			data.dw=adr-1;
			otv=Wr(RA,3,&data.b[0]);
			if(otv)
			{	echo(" # ПКО:Ошибка записи на RA");
				throw(int)(1);
			}
		// выбор RD
			if(_selReg(RD)!=0) throw(int)(1);
		// запись байта
			if(_sendData(1,&pBuf[0],&adr)!=0) throw(int)(1);
			if(byteCnt==1) throw(int)(0);
			i++; adr++;			
		}		

	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись на RA
		data.dw=adr;
		otv=Wr(RA,3,&data.b[0]);
		if(otv)
		{	echo(" # ПКО:Ошибка записи на RA");
			throw(int)(1);
		}
	//запись на RAMod (утановка автоинкремента)
		if(byteCnt>2)
		{	data.b[0]=0x01 | m_dataWidth;
			otv=Wr(RAMod,1,&data.b[0]);
			if(otv)
			{	echo(" # ПКО:Ошибка записи на RAMod");
				throw(int)(1);	}
			ai=TRUE;
		}
	// выбор RD
		if(_selReg(RD)!=0) throw(int)(1);
	//===============================================
	//запись слов
		UINT32 ta = adr;

		while((byteCnt-i)>=2)
		{	if(_sendData(2,pBuf+i)!=0) throw(int)(1);
			i+=2;
		//проверка счетчика модификатора адреса
			if(ai && ((ta&0xFF)==0xFE) && (byteCnt-i)>0)
			{//запись на RA	
				data.dw=ta+2;
				otv=Wr(RA,3,&data.b[0]);
				if(otv)
				{	echo(" # ПКО:Ошибка записи на RA");
					throw(int)(1);	}
			// выбор RD
				if(_selReg(RD)!=0) throw(int)(1);
			}
			ta+=2;
		}
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись последнего байта
		if((byteCnt-i)==1)
		{	
			if(_sendData(1,pBuf+i,&ta)!=0) throw(int)(1);
		}
	}
	catch(int e)
	{
		res = e;
	}
//===============================================
//запись на RAMod (сброс автоинкремента)
	if(ai)
	{	data.b[0]=0x00 | m_dataWidth;
		otv=Wr(RAMod,1,&data.b[0]);
		if(otv!=0)
		{	echo(" # ПКО:Ошибка записи на RAMod");
			res = 1;	}
	}
	
	return res;
}

/////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::RdF(ULONG adr,int byteCnt,UCHAR *pBuf)
{
/*	Функция: чтение данных по физическому адресу
	adr		- физический адрес
	byteCnt - количество байт
	pBuf	- буфер байтов
			Чтение производится пословно с автоинкрементом
*/
   // echo(" #In Rd()");
	if(!m_pSerial || !m_isInitialized) return(1);

	int res = 0;
	CString otl;
	int otv;
	W2DW data;

	BOOL ai=FALSE;	// автоинкремент

	try
	{	
		if(byteCnt==0) throw(int)(0);
		int i=0;
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//чтение первого байта, если массив начинается с нечетного адреса
		if((adr&0x01)==0x01)
		{
		//запись на RA
			data.dw=adr-1;
			otv=Wr(RA,3,&data.b[0]);
			if(otv)
			{	echo(" # ПКО:Ошибка записи на RA");
				throw(int)(1);
			}
		// выбор RD
			if(_selReg(RD)!=0) throw(int)(1);
		// запись байта
			if(_receiveData(1,&pBuf[0],&adr)!=0) throw(int)(1);
			if(byteCnt==1) throw(int)(0);
			i++; adr++;			
		}		
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись на RA
		data.dw=adr;
		otv=Wr(RA,3,&data.b[0]);
		if(otv)
		{	echo(" # ПКО:Ошибка записи на RA");
			throw(int)(1);
		}

	//запись на RAMod (утановка автоинкремента)
		if(byteCnt>2)
		{	data.b[0]=0x01 | m_dataWidth;
			otv=Wr(RAMod,1,&data.b[0]);
			if(otv)
			{	echo(" # ПКО:Ошибка записи на RAMod");
				throw(int)(1);	}
			ai=TRUE;
		}
	// выбор RD
		if(_selReg(RD)!=0) throw(int)(1);
	//===============================================
	//чтение слов
		UINT32 ta = adr;
		while((byteCnt-i)>=2)
		{	if(_receiveData(2,pBuf+i)!=0) throw(int)(1);
			i+=2;
		//проверка счетчика модификатора адреса
			if(ai && ((ta&0xFF)==0xFE) && (byteCnt-i)>0)
			{	
				data.dw=ta+2;
				otv=Wr(RA,3,&data.b[0]);
				if(otv)
				{	echo(" # ПКО:Ошибка записи на RA");
					throw(int)(1);	}
			// выбор RD
				if(_selReg(RD)!=0) throw(int)(1);
			}
			ta+=2;
		}
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	// чтение байта
		if((byteCnt-i)==1)
		{	
			if(_receiveData(1,pBuf+i,&ta)!=0) throw(int)(1);
		}
	}
	catch(int e)
	{
		res = e;
	}
//===============================================
//запись на RAMod (сброс автоинкремента)
	if(ai)
	{	data.b[0]=0x00 | m_dataWidth;
		otv=Wr(RAMod,1,&data.b[0]);
		if(otv!=0)
		{	echo(" # ПКО:Ошибка записи на RAMod");
			res = 1;	}
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////////////
int CPkoImpl::FdF(ULONG adr,int byteCnt,UCHAR ch)
{
/*	Функция: запись данных по физическому адресу
	adr		- физический адрес
	byteCnt - количество байт
	ch	- байт
		Передача производится пословно с автоинкрементом
*/
	if(!m_pSerial || !m_isInitialized) return(1);

	int res = 0;
	int otv;
	W2DW data;
	BOOL ai=FALSE;	// автоинкремент
	UCHAR pBuf[2];

	pBuf[0]=ch; pBuf[1]=ch; 

	try
	{	
	if(byteCnt==0) throw(int)(0);
		int i=0;
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись первого байта, если массив начинается с нечетного адреса
		if((adr&0x01)==0x01)
		{
		//запись на RA
			data.dw=adr-1;
			otv=Wr(RA,3,&data.b[0]);
			if(otv)
			{	echo(" # ПКО:Ошибка записи на RA");
				throw(int)(1);
			}
		// выбор RD
			if(_selReg(RD)!=0) throw(int)(1);
		// запись байта
			if(_sendData(1,&pBuf[0],&adr)!=0) throw(int)(1);
			if(byteCnt==1) throw(int)(0);
			i++; adr++;			
		}		

	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись на RA
		data.dw=adr;
		otv=Wr(RA,3,&data.b[0]);
		if(otv)
		{	echo(" # ПКО:Ошибка записи на RA");
			throw(int)(1);
		}
	//запись на RAMod (утановка автоинкремента)
		if(byteCnt>2)
		{	data.b[0]=0x01 | m_dataWidth;
			otv=Wr(RAMod,1,&data.b[0]);
			if(otv)
			{	echo(" # ПКО:Ошибка записи на RAMod");
				throw(int)(1);	}
			ai=TRUE;
		}
	// выбор RD
		if(_selReg(RD)!=0) throw(int)(1);
	//===============================================
	//запись слов
		UINT32 ta = adr;

		while((byteCnt-i)>=2)
		{	if(_sendData(2,&pBuf[0])!=0) throw(int)(1);
			i+=2;
		//проверка счетчика модификатора адреса
			if(ai && ((ta&0xFF)==0xFE) && (byteCnt-i)>0)
			{//запись на RA	
				data.dw=ta+2;
				otv=Wr(RA,3,&data.b[0]);
				if(otv)
				{	echo(" # ПКО:Ошибка записи на RA");
					throw(int)(1);	}
			// выбор RD
				if(_selReg(RD)!=0) throw(int)(1);
			}
			ta+=2;
		}
	//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
	//запись последнего байта
		if((byteCnt-i)==1)
		{	
			if(_sendData(1,&pBuf[0],&ta)!=0) throw(int)(1);
		}
	}
	catch(int e)
	{
		res = e;
	}
//===============================================
//запись на RAMod (сброс автоинкремента)
	if(ai)
	{	data.b[0]=0x00 | m_dataWidth;
		otv=Wr(RAMod,1,&data.b[0]);
		if(otv!=0)
		{	echo(" # ПКО:Ошибка записи на RAMod");
			res = 1;	}
	}
	
	return res;
}

/////////////////////////////////////////////////////////////////
int CPkoImpl::Rb(UINT32 adr, UINT8 &b)
{
	if(!m_pSerial) return(ERROR_INIT);

	int res = ERROR_NO;
	int r = RdF(adr,1,&b);
	if(r!=0)
	{	res = ERROR_READ;
		echo(ERROR_MESSAGE(res));
		echo("###E   ПКО: Чтение байта по физическому адресу 0x%.8X",adr);		
	}

	return res; 
}

/////////////////////////////////////////////////////////////////
int CPkoImpl::Wb(UINT32 adr, UINT8 b)
{	
	if(!m_pSerial) return(ERROR_INIT);

	int res = ERROR_NO;	

	int r = WdF(adr,1,&b);
	if(r!=0)
	{	res = ERROR_WRITE;
		echo(ERROR_MESSAGE(res));
		echo("###E   ПКО: Запись байта по физическому адресу 0x%.8X",adr);		
	}	

	return res; 
}

/////////////////////////////////////////////////////////////////
int CPkoImpl::Rw(UINT32 adr, UINT16 &w)
{	
	if(!m_pSerial) return(ERROR_INIT);

	int res = ERROR_NO;
	B2W data;
	int r = RdF(adr,2,&data.b[0]);
	if(r!=0)
	{	res = ERROR_READ;
		echo(ERROR_MESSAGE(res));
		echo("###E   ПКО: Чтение слова по физическому адресу 0x%.8X",adr);		
	}
	else w = data.w;
	
	return res; 
}

/////////////////////////////////////////////////////////////////
int CPkoImpl::Ww(UINT32 adr, UINT16 w)
{	
	if(!m_pSerial) return(ERROR_INIT);

	int res = ERROR_NO;	
	B2W data; data.w = w;
	int r = WdF(adr,2,&data.b[0]);
	if(r!=0)
	{	res = ERROR_WRITE;
		echo(ERROR_MESSAGE(res));
		echo("###E   ПКО: Запись слова по физическому адресу 0x%.8X",adr);		
	}

	return res; 
}

//////////////////////////////////////////////////////////////////

int CPkoImpl::pkoGetPAR(UINT8* par)
{
  if(!m_pSerial || !m_isInitialized) return ERROR_INIT;

  int res = ERROR_NO;
  try
  {	
    UINT8 b;
    for(int i=0; i<4; i++)
    {	
      b=0;
      THROW_ERROR(Rb(0x83FF0+2*i,b));
      //echo("###E   ПКО: PAR %i: 0x%X\n", i, b);
      par[i] = b;
    }
  }
  catch(int e)
  {
    res = e;
  }

  return res;
}

int CPkoImpl::UpdateParBuffer()
{
  //return pkoGetPAR(m_ParBuf);
  echo("###I   Updating PAR\n");
  pkoGetPAR(m_ParBuf);
  //echo(">PAR: %X %X %X %X\n", m_ParBuf[0], m_ParBuf[1], m_ParBuf[2], m_ParBuf[3]);
  return 0;
}

UINT32 CPkoImpl::s2f(UINT32 sadr) // symbolic -> phys
{
  //echo(">S2F 0x%X @  ", sadr);

  UINT32 fadr = 0;
  W2DW sa; sa.dw = sadr;
  //echo("0: %X 1: %x  = ", sa.w[0], sa.w[1]);

  UINT8 par=0;
  if(sa.w[1]==0)	//is virtual
  {
    if(sa.w[0]<=0x00FF)
    { 
      fadr = sa.w[0]; 
      //echo("p1 = 0x%X\n", fadr);
      return fadr; 
    }
    if(sa.w[0]>=0x3F00 && sa.w[0]<=0x3FFF)
    { 
      fadr = sa.w[0]+0x80000; 
      //echo("p2 = 0x%X\n", fadr);
      return fadr; 
    }

    UINT8 i = (UINT8)((sa.w[0]&0xC000)>>14);
    UpdateParBuffer();
    par = m_ParBuf[i];
  }
  else 
    par = sa.b[2];

  UINT16 ofs2 = sa.w[0] & 0x3FFF;
  UINT8 romFlag = (par & (1 << 6)) >> 6;
  UINT8 bankId = (par & (0x0F));

  UINT32 fadr2 = (romFlag << 18) | (bankId << 14) | ofs2;

  UINT16 ofs = sa.w[0] & 0x3FFF;
  UINT8 b = (par&0x0F) | ((par&0x40)>>2);
  fadr = b; fadr<<=14; fadr |= ofs; // form address
  
  assert(fadr == fadr2);
  //echo("s->f 0x%X = 0x%X\n", sadr, fadr);
  return fadr;
}

UINT32 CPkoImpl::f2s(UINT32 fadr) // physical -> symbolic
{
  UINT32 sadr = 0;
  W2DW sa; sa.dw=0;
  UINT16 ofs = (UINT16)fadr&0x3FFF;
  UINT8 par = (UINT8)(((fadr&0x3C000)>>14)|((fadr&0x40000)>>12));
  sa.w[0] = ofs; sa.w[1] = par;
  sadr = sa.dw;
  return sadr;
}

/////////////////////////////////////////////////////////////////
UINT32 CPkoImpl::p2s(UINT16 padr) // program -> symbolic
{                              
  if(padr<=0x00FF) 
    return padr;
  else if(padr>=0x3F00 && padr<=0x3FFF) 
    return padr + 0x80000;
  else
  {	
    UINT8 par; 
    UINT16 ofs = padr&0x3FFF;
    // get par index
    UINT8 i = (UINT8)((padr&0xC000)>>14);
    UpdateParBuffer();
    par = m_ParBuf[i];
    return ((UINT32)par<<16) | ofs;		
  }
}

/////////////////////////////////////////////////////////////////
UINT16 CPkoImpl::s2p(UINT32 sadr) // symbolic -> program
{
  UINT8 par = (UINT8)((sadr&0x4F0000)>>16);
  int pIndex=0, cnt=0;
  UpdateParBuffer();
  for(int i=0; i<4; i++)
  {	
    UINT8 p = m_ParBuf[i] & 0x4F;
    if(p==par)
    { 
      pIndex = i; 
      cnt++; 
    }	
  }

  if(cnt==1)
    return (UINT16)(pIndex<<14) | (UINT16)(sadr & 0x3FFF);
  else
    throw ERROR_DATA;
}
