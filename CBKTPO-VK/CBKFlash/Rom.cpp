////////////////////////////////////////////////////////////////////////////////
// Rom.cpp

#include "stdafx.h"
#include "Rom.h"

void CRom::MessageOut(LPCTSTR pstrFormat, ...)
{
	//if(!m_pOutWnd || m_pOutWnd->m_hWnd==NULL) return;
	if(!m_LogProc) return;

	static char pmess[0x20000]; 
	memset(pmess,0,0x20000);
	va_list args;
	va_start(args, pstrFormat);
	vsprintf(pmess,pstrFormat,args);
	va_end(args);
	if (m_LogProc)
		m_LogProc(pmess);
	//::SendMessage(m_pOutWnd->m_hWnd,WM_ECHO,(WPARAM)(&pmess[0]),0);
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelOpen(LPCSTR mName)
{
	BOOL res = FALSE;
	pRomChip->clearOsBuf();
// close model if it's opened
	if(IsModelOpened()) ModelClose();
// open model
	m_pModel = new CModel(m_LogProc,CModel::modeView);
	if(m_pModel->ModelOpen(mName)) res=TRUE;
	else{ delete m_pModel; m_pModel = NULL; }

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelClose()
{
	if(m_pModel!=NULL)
	{
	//-------------------------------------------------------------	
		m_pModel->MessageOut("------------------------------------------------\n"
							 "Закрытие модели ПЗУ: %s",m_pModel->GetModelName());
	//-------------------------------------------------------------	
		delete m_pModel; m_pModel = NULL;
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ChipClean()
{
//-------------------------------------------------------------		
	MessageOut("Стирание ПЗУ . . . . .");
//-------------------------------------------------------------	
	BOOL res = pRomChip->chipClean();

//------------
	if(!res)
	{	MessageOut("  #I> Невозможно стереть ПЗУ");
		m_errCnt++;	}
	else
		MessageOut("  #I> Стирание ПЗУ окончено");
//------------

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::WordRead(ULONG &word, ULONG adr)
{
	BOOL res = pRomChip->wordRead(word, adr);	
	if(!res)
	{	MessageOut("  #E> Ошибка чтения слова по адресу %.8X",adr);
		m_errCnt++;	}

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::WordWrite(ULONG word, ULONG adr)
{
	BOOL res = pRomChip->wordWrite(word, adr);	
	if(!res)
	{	MessageOut("  #E> Ошибка записи слова по адресу %.8X",adr);
		m_errCnt++;	}

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::BlockRead(ULONG *block, ULONG adr, ULONG sizeW)
{
	ULONG i=0;
	
	while(sizeW>0)
	{	
		if(m_pStopPressed && (*m_pStopPressed)) return FALSE;
		if(!WordRead(block[i], adr)) return FALSE;
		i++;
		adr+=4;
		sizeW--;
	}
		
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::BlockWrite(ULONG *block, ULONG adr, ULONG sizeW)
{
	ULONG i=0;
	ULONG origSize = sizeW, prevSize = sizeW;
	time_t prevTime = time(NULL);
	MessageOut("Начало записи блока");
	while(sizeW>0)
	{
		if(m_pStopPressed && (*m_pStopPressed)) return FALSE;
		if(!WordWrite(block[i], adr)) return FALSE;
		i++;
		adr+=4;
		sizeW--;
		if ((sizeW % 100) == 0)
		{
			MessageOut("Выполнено %i%%, %i слов/сек", 
				(origSize - sizeW) * 100 / (origSize + 1),
				(prevSize - sizeW) / (time(NULL) - prevTime + 1)
			);

			prevTime = time(NULL);
			prevSize = sizeW;
		}
	}
		
	MessageOut("Завершено 100%%");
	return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SectorClean(ULONG index)
{
//-------------------------------------------------------------	
	MessageOut("Стирание сектора %lu . . . . .",index);
//-------------------------------------------------------------	
	pRomChip->clearOsBuf();
	BOOL res = pRomChip->sectorClean(index);
	pRomChip->clearOsBuf();
//------------
	if(!res)
	{	MessageOut("  #I> Невозможно стереть сектор %d",index);
		m_errCnt++;	}
	
//------------

	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SectorWrite(ULONG index)
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	MessageOut("Запись сектора %lu . . . . .",index);
//-------------------------------------------------------------	
	pRomChip->clearOsBuf();
	
	BOOL res = TRUE;
	CError err;
	BYTE* block=NULL;
	try
	{
// write data from model file to rom
	UINT hFile = m_pModel->GetModelHandle();
	ULONG sectAdr = GetSectorAdr(index);
	ULONG sectSizeB = GetSectorSize();	//size in bytes
	ULONG sectSizeW = sectSizeB/4;		//size in words

	CSettings set = m_pModel->GetSettings();
	ULONG offset = MODEL_HEADER_SIZE + sectAdr - set.RomGlobalBegin;

	block = new BYTE[sectSizeB]; memset(block,0,sectSizeB);

_THROW_STOP_PRESSED(1);
// get data from model file
	if(GetBlockFromFile(hFile,m_pModel->GetModelName(),
		offset,sectSizeB,block,&err))
	{
_THROW_STOP_PRESSED(1);
	// write data to rom
		if(!BlockWrite((ULONG*)block,sectAdr,sectSizeW))
		{	res = FALSE; }
	}
	else
	{	MessageOut("%s",err.GetErrStr());
		res = FALSE;	}
//------------
	if(!res)
		MessageOut("  #I> Невозможно записать сектор %d",index);
	
	}
	catch(int)
	{
		MessageOut("  #I> Запись модели ПРЕРВАНА пользователем");
	}

// clean data block		
	delete []block;
//------------
	pRomChip->clearOsBuf();
	return res;
}

////////////////////////////////////////////////////////////////////////////////
ULONG CRom::SectorRead(ULONG index, ULONG* &block)
{
//-------------------------------------------------------------	
//	MessageOut("Чтение сектора %lu . . . . .",index);
//-------------------------------------------------------------	

	ULONG size = 0;
// read sector data from rom
	ULONG sectAdr = GetSectorAdr(index);
	ULONG sectSizeW = GetSectorSize()/4;

	block = new ULONG[sectSizeW]; memset(block,0,4*sectSizeW);
	if(BlockRead((ULONG*)block,sectAdr,sectSizeW)) size = sectSizeW;
	else { delete []block; block = NULL; }

	return size;
}

////////////////////////////////////////////////////////////////////////////////
ULONG CRom::SegmentRead(int i, ULONG* &block)
{
	if(m_pModel==NULL) return 0;
//-------------------------------------------------------------	
//	MessageOut("Чтение сегмента %lu . . . . .",i);
//-------------------------------------------------------------	
	ULONG size = 0;

// read segment
	ULONG segCount = m_pModel->GetSegmentCount();
	if(i>=0 && i<(int)segCount)
	{
	// get segment codes from rom
		ULONG segAdr = m_pModel->GetSegmentAdr(i);
		ULONG segSizeW = m_pModel->GetSegmentSize(i)/4;

		block = new ULONG[segSizeW]; memset(block,0,4*segSizeW);
		if(BlockRead(block, segAdr, segSizeW)) size = segSizeW;
		else { delete [segSizeW]block; block = NULL; }
	}
	
	return size;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SegmentWrite(int i)
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------
	MessageOut("Запись сегмента %lu . . . . .",i);
//-------------------------------------------------------------
	pRomChip->clearOsBuf();

	BOOL res = FALSE;
	BYTE* segCodes = NULL;

	try
	{
// write segment
	ULONG segCount = m_pModel->GetSegmentCount();
	if(i>=0 && i<(int)segCount)
	{
		ULONG segAdr = m_pModel->GetSegmentAdr(i);

_THROW_STOP_PRESSED(1);
	// get codes from model		
		ULONG segSizeW = m_pModel->GetSegmentCodes(i, segCodes)/4;

_THROW_STOP_PRESSED(1);
	// write codes to rom
		if(BlockWrite((ULONG*)segCodes, segAdr, segSizeW)) res = TRUE;
	}
//------------
	if(!res)
		MessageOut("  #I> Невозможно записать сегмент %d",i);
		
	}
	catch(int)
	{
		MessageOut("  #I> Запись сегмента ПРЕРВАНА пользователем");
	}

//------------
	if(segCodes!=NULL) delete []segCodes;

	pRomChip->clearOsBuf();
	return res;
}

/*
////////////////////////////////////////////////////////////////////////////////
BOOL CRom::SegmentReWrite(int i)
{
	if(m_pModel==NULL) return TRUE;

//-------------------------------------------------------------	
	ULONG segCount = m_pModel->GetSegmentCount();
	if(i<0 || i>=(int)segCount) return FALSE;

	if((m_pModel->GetSegment(i)).m_opseg.IsReserve()) return TRUE;

	CString mess;
//-------------------------------------------------------------	
	MessageOut("Перезапись сегмента %lu . . . . .",i);
//-------------------------------------------------------------	
	pRomChip->clearOsBuf();

	BOOL res = FALSE;
	CArray<int,int> sectList;
	ULONG* fb = NULL;	// first block
	ULONG* lb = NULL;	// last block
	BYTE* segCodes = NULL;

	try
	{
//------------------------------------
// 1. Get sectors, where segment is situated
	GetSegmentSectors(i,sectList);
	if(sectList.GetSize()==0) throw 1;	// TRUE

//------------------------------------
// 2. Get data from sectors
	ULONG segAdr = m_pModel->GetSegmentAdr(i)&(0x1FFFFFFF);
	ULONG segEnd = segAdr + m_pModel->GetSegmentSize(i) -1;

	ULONG fsectAdr = GetSectorAdr(sectList[0])&(0x1FFFFFFF);
	ULONG lsectAdr = GetSectorAdr(sectList[sectList.GetSize()-1])&(0x1FFFFFFF);
	
	ULONG fbSizeW =	(segAdr - fsectAdr)/4;
	ULONG lbSizeW =	(GetSectorSize() - segEnd + lsectAdr -1)/4;
		
	fb = new ULONG[fbSizeW];	// first block
	lb = new ULONG[lbSizeW];	// last block
//------------
	if(sectList[0]!=sectList[sectList.GetSize()-1])
		mess.Format("   Чтение старых данных из секторов: %lu, %lu",
					sectList[0],sectList[sectList.GetSize()-1]);
	else
		mess.Format("   Чтение старых данных из сектора: %lu",sectList[0]);

	MessageOut(mess);
//------------
	if(	!BlockRead(fb,fsectAdr,fbSizeW)||
		!BlockRead(lb,segEnd+1,lbSizeW)	) throw 0;	//FALSE


//------------------------------------	
// 3. Clean sectors
	for(int j=0; j<sectList.GetSize(); j++)
	{
	//------------
		MessageOut("   Стирание сектора: %lu",sectList[j]);
	//------------
		if(!pSectorClean(sectList[j])) throw 0;
	}
	
//------------------------------------
// 4. Write data
// write first and last block
//------------
	if(sectList[0]!=sectList[sectList.GetSize()-1])
		mess.Format("   Запись старых данных из секторов: %lu, %lu",
					sectList[0],sectList[sectList.GetSize()-1]);
	else
		mess.Format("   Запись старых данных из сектора: %lu", sectList[0]);

	MessageOut(mess);
//------------

	if(	!BlockWrite(fb,fsectAdr,fbSizeW)||
		!BlockWrite(lb,segEnd+1,lbSizeW) ) throw 0;

// write segment
// get codes from model
	ULONG segSizeW = m_pModel->GetSegmentCodes(i, segCodes)/4;

// write codes to rom
//------------
	MessageOut("   Запись сегмента %d",i);
//------------

	if(!BlockWrite((ULONG*)segCodes, segAdr, segSizeW))  throw 0;
	else throw 1;
	
	}
	catch(int r)
	{
		res = (BOOL)r;
	}

//------------------------------------
// 5. Delete blocks
	if(segCodes!=NULL) delete []segCodes;
	if(fb!=NULL) delete []fb; if(lb!=NULL) delete []lb;
	sectList.RemoveAll();		

//------------
	if(!res)
		MessageOut("   %s Невозможно перезаписать сегмент %d",ERR_MESS,i);
//------------	
	pRomChip->clearOsBuf();
	return res;
}
*/
////////////////////////////////////////////////////////////////////////////////
void CRom::GetSegmentSectors(int index, CArray<int,int> &sectList)
{
	if(m_pModel==NULL) return;
	if(m_pModel->GetSegment(index).m_opseg.IsReserve()) return;	//резерв

// 1. Get segment address and size
	ULONG segAdr = (m_pModel->GetSegmentAdr(index))&(0x1FFFFFFF) - GetSectorAdr(0)&(0x1FFFFFFF);
	ULONG segSize = m_pModel->GetSegmentSize(index);

// 2. Get sector size
	ULONG sectSize = GetSectorSize();

// 3. Get sectors
	int fi = segAdr/sectSize;				// first index
	int li = (segAdr+segSize-1)/sectSize;	// last index

	while(li>=fi) sectList.InsertAt(0,li--);
}

////////////////////////////////////////////////////////////////////////////////
void CRom::GetTopSegSectors(CArray<int,int> &sectList)
{
	if(m_pModel==NULL) return;

// 1. Get segment address and size
	ULONG tsAdr = (m_pModel->GetTopSegAdr())&(0x1FFFFFFF) - GetSectorAdr(0)&(0x1FFFFFFF);
	ULONG tsSize = m_pModel->GetTopSegSize();

// 2. Get sector size
	ULONG sectSize = GetSectorSize();

// 3. Get sectors
	int fi = tsAdr/sectSize;				// first index
	int li = (tsAdr+tsSize-1)/sectSize;		// last index

	while(li>=fi) sectList.InsertAt(0,li--);
}


////////////////////////////////////////////////////////////////////////////////
void CRom::GetModelSectors(int *sectors)
{
	MessageOut("Определение секторов модели");

	if(m_pModel==NULL || sectors==NULL) return;

//segments
	CArray<int,int> sectLst;
	int cntSeg = m_pModel->GetSegmentCount();
	for(int i=0;i<cntSeg;i++)
	{	sectLst.RemoveAll();
		GetSegmentSectors(i,sectLst);
		int cntSect = sectLst.GetSize();
		for(int j=0;j<cntSect;j++) sectors[sectLst[j]]=1;
	}
//topseg
	sectLst.RemoveAll();
	GetTopSegSectors(sectLst);
	int cntSect = sectLst.GetSize();
	for(int j=0;j<cntSect;j++) sectors[sectLst[j]]=1;
}

////////////////////////////////////////////////////////////////////////////////
ULONG CRom::TopSegRead(ULONG* &block)
{
	if(m_pModel==NULL) return 0;
//-------------------------------------------------------------	
//	MessageOut("Чтение ТОПСЕГ . . . . .");
//-------------------------------------------------------------	

	ULONG size = 0;
	ULONG tsBlockSizeW = ((m_pModel->GetSegmentCount() + 1)*sizeof(OPSEG))/4; 

	block = new ULONG[tsBlockSizeW]; memset(block,0,4*tsBlockSizeW);
	if(BlockRead(block, m_pModel->GetTopSegAdr(), tsBlockSizeW)) size = tsBlockSizeW;
	else { delete [tsBlockSizeW]block; block = NULL; }

	return size;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::TopSegWrite()
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	MessageOut("Запись ТОПСЕГ . . . . .");
//-------------------------------------------------------------
	pRomChip->clearOsBuf();

	BOOL res = FALSE;
	BYTE* tsCodes = NULL;

	try
	{
_THROW_STOP_PRESSED(1);
// get codes	
	ULONG tsBlockSizeW = m_pModel->GetTopSegCodes(tsCodes)/4;

_THROW_STOP_PRESSED(1);
// write codes
	if(BlockWrite((ULONG*)tsCodes, m_pModel->GetTopSegAdr(), tsBlockSizeW)) res = TRUE;	
//------------
	if(!res)
		MessageOut("  #I> Невозможно записать ТОПСЕГ");
	
//------------	
	}
	catch(int)
	{
		MessageOut("  #I> Запись ТопСег ПРЕРВАНА пользователем");
	}

	if(tsCodes!=NULL) delete []tsCodes;
	pRomChip->clearOsBuf();
	return res;
//-------------------------------------------------------------	
	MessageOut("Запись ТОПСЕГ завершена");
//-------------------------------------------------------------
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelWrite()
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	MessageOut("Запись модели . . . . .");
//-------------------------------------------------------------	
	pRomChip->clearOsBuf();
	
	BOOL res = TRUE;
	try
	{
// write segments
	ULONG segCount = m_pModel->GetSegmentCount();
	for(ULONG i=0; i<segCount; i++)
	{
_THROW_STOP_PRESSED(1);
		CProgram cp = m_pModel->GetSegment(i);
		BOOL wasW=FALSE;
		for(ULONG j=0;j<i;j++)
			if(cp==m_pModel->GetSegment(j))
			{	wasW=TRUE; break;	}
		if(wasW)
		{	MessageOut("Запись сегмента %lu (уже был записан)",i);
			continue;	}
		
		if(!SegmentWrite(i)) res = FALSE;
	}

_THROW_STOP_PRESSED(1);
// write TopSeg
	if(!TopSegWrite()) res = FALSE;
//------------
	if(!res)
		MessageOut("  #I> Невозможно записать модель");	
//------------
	}
	catch(int)
	{
		MessageOut("  #I> Запись модели ПРЕРВАНА пользователем");
	}	

	pRomChip->clearOsBuf();
	MessageOut("  #I> Запись модели завершена");	
	return res;
}

////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelCompare(bool fast)
{
	if(m_pModel==NULL) return TRUE;
//-------------------------------------------------------------	
	MessageOut("Сравнение модели и содержимого ПЗУ . . . . .");
//-------------------------------------------------------------
	pRomChip->clearOsBuf();
	
	BOOL res = TRUE;
	BYTE* tsBlockInModel = NULL;
	ULONG* tsBlockInRom = NULL;
	BYTE* segCodesInModel = NULL;
	ULONG* segCodesInRom = NULL;
	
	try
	{
// Check TopSeg
//------------
	MessageOut("Сравнение ТОПСЕГ");
//------------

_THROW_STOP_PRESSED(1);
// get topseg data and control sum from model
	ULONG tsInModelSizeW = m_pModel->GetTopSegCodes(tsBlockInModel)/4;
	ULONG tsBlockInModelCS = GetCsum(tsBlockInModel,tsInModelSizeW*4);

_THROW_STOP_PRESSED(1);
// get topseg data and control sum from rom
	ULONG tsInRomSizeW = TopSegRead(tsBlockInRom);
	ULONG tsBlockInRomCS = GetCsum((BYTE*)tsBlockInRom,tsInRomSizeW*4);

_THROW_STOP_PRESSED(1);
// compare CS
	if(tsBlockInModelCS != tsBlockInRomCS)
	{
		MessageOut("  #I> ТОПСЕГ: Не совпадают");
		res = FALSE;

	// Compare word with word
		ULONG stopCount = 0xFFFFFFFF;
		ULONG* pBlockInModel = (ULONG*)(&tsBlockInModel[0]);
		ULONG tsAdr = m_pModel->GetTopSegAdr();
		ULONG count = (tsInModelSizeW<tsInRomSizeW) ? tsInModelSizeW:tsInRomSizeW;
		for(ULONG j=0; j<count; j++)
		{
_THROW_STOP_PRESSED(1);
			if(pBlockInModel[j]!=tsBlockInRom[j])
			{
				CString str;
				str.Format( "   Отличие по адресу 0x%.8X Модель: 0x%.8X\n"
							"                                   ПЗУ: 0x%.8X"
										,tsAdr + j*4,pBlockInModel[j],tsBlockInRom[j]);
				MessageOut(str);
				if((--stopCount)==0)
				{	MessageOut("   . . . . . . . . . . . . . . . . ."); break; }
			}				
		}
	}

// delete blocks
	if(tsBlockInRom!=NULL){ delete []tsBlockInRom; tsBlockInRom=NULL;}
	if(tsBlockInModel!=NULL){ delete []tsBlockInModel; tsBlockInModel=NULL;}

_THROW_STOP_PRESSED(1);
//------------------------------------
// Check Segments
	if(res && !fast)	// if TopSeg is good
	{
		ULONG segCount = m_pModel->GetSegmentCount();
		for(ULONG i=0; i<segCount; i++)
		{
_THROW_STOP_PRESSED(1);
		//------------
			CProgram cp = m_pModel->GetSegment(i);
			BOOL wasC=FALSE;
			for(ULONG j=0;j<i;j++)
			{	if(cp==m_pModel->GetSegment(j))
				{	wasC=TRUE; break;	}}
			if(wasC)
			{	MessageOut("Сравнение сегмента %lu (уже был проверен)",i);
				continue;	}

		//------------
			MessageOut("Сравнение сегмента(%lu)",i);

		// get segment codes and CS from model
			ULONG segInModelSizeW = m_pModel->GetSegmentCodes(i, segCodesInModel)/4;
			ULONG segCodesInModelCS = GetCsum(segCodesInModel,segInModelSizeW*4);

		// get segment codes and CS from rom
			ULONG segInRomSizeW = SegmentRead(i,segCodesInRom);
			ULONG segCodesInRomCS = GetCsum((BYTE*)segCodesInRom,segInRomSizeW*4);
		
		// compare CS
			if(segCodesInModelCS != segCodesInRomCS)
			{
				MessageOut("  #I> Сегменты(%lu): Не совпадают",i);
				res = FALSE;
				
			// Compare word with word
				ULONG stopCount = 50;
				ULONG* psegCodesInModel = (ULONG*)(&segCodesInModel[0]);
				ULONG segAdr = m_pModel->GetSegmentAdr(i);
				ULONG count = (segInModelSizeW<segInRomSizeW) ? segInModelSizeW:segInRomSizeW;
				for(ULONG j=0; j<count; j++)
				{
					if(psegCodesInModel[j]!=segCodesInRom[j])
					{
						CString str;
						str.Format( "   Отличие по адресу 0x%.8X Модель: 0x%.8X\n"
									"                                   ПЗУ: 0x%.8X",
									segAdr + j*4,
									psegCodesInModel[j],segCodesInRom[j]);
						MessageOut(str);
						if((--stopCount)==0)
						{	MessageOut("   . . . . . . . . . . . . . . . . ."); break; }
					}				
				}				
			}

		// delete code blocks
			if(segCodesInModel!=NULL){ delete[]segCodesInModel; segCodesInModel=NULL;}
			if(segCodesInRom!=NULL){ delete[]segCodesInRom; segCodesInRom=NULL;}
		// выход из цикла сравнения сегментов
			if(!res) break;
		}
	}
//---------------------
	if(!res) MessageOut("  #I> Модель и содержимое ПЗУ не совпадают.");
	else MessageOut("  #I> Модель и содержимое ПЗУ совпадают.");
//---------------------
	}
	catch(int)
	{
		MessageOut("  #I> Сравнение модели ПРЕРВАНО пользователем");
	}
	pRomChip->clearOsBuf();

	return res;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
BOOL CRom::ModelSectorsClean()
{
	if(m_pModel==NULL) return TRUE;

	BOOL res = TRUE;
//-------------------------------------------------------------	
	MessageOut("Стирание секторов занятых моделью");
//-------------------------------------------------------------
	pRomChip->clearOsBuf();

	int cnt = GetSectorCount();
	int* sect = new int[cnt]; memset(sect,0,cnt*sizeof(int));
	
	GetModelSectors(sect);
	for(int i=0;i<cnt;i++)
	{	if(sect[i]!=0)
			if(!SectorClean(i)) res = FALSE;
	}
	if(sect) delete sect;
	pRomChip->clearOsBuf();
	return res;
}

/*BOOL CRom::LoadLibAndGetPtrs()
{
	HINSTANCE hInstDll = LoadLibrary(RomDllName);
	if(!hInstDll)
	{
		CString mess; mess.Format("Невозможно загрузить %s",RomDllName);
		MessageBox(NULL,mess,"Ошибка инициализации",MB_OK|MB_ICONEXCLAMATION);
		return FALSE;
	}
	//инициализация функций
	(FARPROC &)pInitializeRomChip = GetProcAddress(hInstDll,"InitializeRomChip");
	(FARPROC &)pChipClean = GetProcAddress(hInstDll,"ChipClean");
	(FARPROC &)pResetPKO = GetProcAddress(hInstDll,"ResetPKO");
	(FARPROC &)pSectorClean = GetProcAddress(hInstDll,"SectorClean");
	(FARPROC &)pWordRead = GetProcAddress(hInstDll,"WordRead");
	(FARPROC &)pWordWrite = GetProcAddress(hInstDll,"WordWrite");
	(FARPROC &)pGetInfo = GetProcAddress(hInstDll,"GetInfo");
	(FARPROC &)pGetName = GetProcAddress(hInstDll,"GetName");
	(FARPROC &)pGetSectorCount = GetProcAddress(hInstDll,"GetSectorCount");
	(FARPROC &)pGetSectorSize = GetProcAddress(hInstDll,"GetSectorSize");
	(FARPROC &)pGetSectorAdr = GetProcAddress(hInstDll,"GetSectorAdr");
	(FARPROC &)pRomChip->clearOsBuf = GetProcAddress(hInstDll,"ClearOsBuf");
	return TRUE;
}*/

BOOL	CRom::Init(CPko* pkoIf)
{
	//-------------------------------------------------------------	
	//MessageOut("Инициализация канала обмена %s",port->GetPortName());
	MessageOut("Выбор нового канала обмена");
	//-------------------------------------------------------------	
	//LoadLibAndGetPtrs();
	BOOL res = pRomChip->Init(pkoIf, m_LogProc); //m_pOutWnd

	//------------
	if(!res)
	{	MessageOut("  #I> Невозможно инициализировать канал обмена");
	m_errCnt++;	}

	//------------
	return res;
}

BOOL	CRom::IsModelOpened()
{ 
	return (m_pModel==NULL) ? FALSE: TRUE; 
}


CRom::CRom(LogProc pLogProc, BOOL* pStopPressed)
{
	//CWnd* pOutWnd = (CWnd*)pvOutWnd;
	//m_pOutWnd = pOutWnd;
	m_LogProc = pLogProc;
	m_pModel = NULL;
	m_pStopPressed=pStopPressed;
	m_errCnt=0;
	pRomChip = GetRomChipInstance();//new CRomChip();
}

CRom::~CRom()
{
	if(m_pModel!=NULL) 
		delete m_pModel;
	//if (pRomChip->resetPKO)
	pRomChip->PkoDeInit();
	//delete pRomChip;
	FreeRomChipInstance(pRomChip);
}


CBKFLASH_API CRom* GetRomInstance(LogProc pLogProc)
{
	//static CRom rom(pLogProc, NULL);
	//return &rom;

	return (new CRom(pLogProc, NULL));
}

CBKFLASH_API void FreeRomInstance(CRom* ptr)
{
	delete ptr;
	ptr = NULL;
}


int CRom::WriteCom(int col,UCHAR* buf)
{
	return pRomChip->WriteCom(col, buf);
}

int CRom::ReadCom(int col,UCHAR* buf)
{
	return pRomChip->ReadCom(col, buf);
}

