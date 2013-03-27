//////////////////////////////////////////////////////////////////////////////
// Model.cpp
#include "stdafx.h"
#include "model.h"

//////////////////////////////////////////////////////////////////////////////
CModel::CModel(LogProc pLogProc, UINT mode)
{
	if(mode==CModel::modeEdit) m_mode = CModel::modeEdit;
	else m_mode = CModel::modeView;
	
	m_name = "";
	m_modified = FALSE;

	m_LogProc = pLogProc;
	//m_pOutWnd = pOutWnd;	
}

//////////////////////////////////////////////////////////////////////////////
void CModel::MessageOut(LPCTSTR pstrFormat, ...)
{
	static char pmess[0x20000]; memset(pmess,0,0x20000);
	va_list args;
	va_start(args, pstrFormat);
	vsprintf(pmess,pstrFormat,args);
	va_end(args);
	m_LogProc(pmess);
	//::SendMessage(m_pOutWnd->m_hWnd,WM_ECHO,(WPARAM)(&pmess[0]),0);
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::MessageToMag(LPCTSTR mess, BOOL writeTime)
{
	if(m_mode==CModel::modeView) return FALSE;

	CString str(mess);

	if(str.IsEmpty()) return TRUE;
	str.Replace("\r\n","\n");

	CError err;
	BOOL res = TRUE;

	try
	{	m_fMagFile.SeekToEnd(); m_fMagFile.WriteString("\n");

		if(writeTime)
		{	CTime t = CTime::GetCurrentTime();
			m_fMagFile.WriteString(t.Format("\n%d.%m.%Y ( %H:%M )\n"));	}

		m_fMagFile.WriteString(str);
		m_fMagFile.Flush();
	}
	catch (...)
	{
		err.SetError(ERR_FILE_WRITE, m_fMagFile.GetFilePath());
		err.Out();
		res = FALSE;
	}
	
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::ModelNew(LPCTSTR pFullName)
{
	CError err;
	BOOL res = TRUE;
	CString fName(pFullName);
	try
	{	
	// test pFullName extention
		if(GetExt(fName)!=ROM_EXT)
		{	err.SetError(ERR_FILE_FORMAT, fName);
			throw err;	}
	// create & open trom file
		if(	!m_fModFile.Open(AddExt(fName,TMPROM_EXT),CFile::modeCreate|
						CFile::modeReadWrite|CFile::shareDenyWrite)) throw 0;
	// create & open tmag file
		if(	!m_fMagFile.Open(AddExt(fName,TMPMAG_EXT),CFile::modeCreate|
						CFile::modeWrite|CFile::shareDenyWrite)) throw 0;
	//-------------------------------------
		m_name = pFullName;
	//------------------------------------------------------------------------------
	// write to magazine
		CString mess;
		mess.Format( "------------------------------------------------"
					"\nСоздание модели ПЗУ");
		MessageToMag(mess);
		MessageOut(mess);
	//------------------------------------------------------------------------------
		m_modified = TRUE;		
	}
	catch (CError &err)
	{
		res = FALSE;
		err.Out();
	}
	catch (...)
	{
		res = FALSE;
		err.SetError(ERR_FILE_OPEN,pFullName);
		err.Out();
	}
	
	return res;
}

static int LastPathDelim(LPCTSTR fullpath)
{
	//...
};

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::ModelOpen(LPCTSTR pFullName)
{
	CError err;
	BOOL res = TRUE;
	CString fName(pFullName);
	try
	{	
	// test pFullName extention
		if(GetExt(fName)!=ROM_EXT)
		{	err.SetError(ERR_FILE_FORMAT, fName);
			throw err;	}
	// test file type
		if(!TestFileType(fName,ROM_MASK,&err)) throw err;
		
		if(m_mode == CModel::modeEdit)
		{
		// copy rom->trom, mag->tmag
			if(!CopyFile(AddExt(fName,ROM_EXT),AddExt(fName,TMPROM_EXT),FALSE)) throw 0;
			CopyFile(AddExt(fName,MAG_EXT),AddExt(fName,TMPMAG_EXT),FALSE); 
		// open trom file for edit
			if(!m_fModFile.Open(AddExt(fName,TMPROM_EXT),
							CFile::modeReadWrite|CFile::shareDenyWrite)	) throw 0;
		// open tmag file for edit
			if(!m_fMagFile.Open(AddExt(fName,TMPMAG_EXT),
							CFile::modeCreate|CFile::modeNoTruncate| 
							CFile::modeWrite|CFile::shareDenyWrite)	) throw 0;
		}
		else
		{
		// open rom file for view
			if(!m_fModFile.Open(AddExt(fName,ROM_EXT),
							CFile::modeRead|CFile::shareDenyWrite))	throw 0;
		}

	//------------------------------------------------------
	// read data
		m_fModFile.Seek(ROM_MASK_SIZE, CFile::begin);

		m_fModFile.Read(&(m_set.AdrTsInRom),sizeof(ULONG));
		UINT iCount; m_fModFile.Read(&iCount,sizeof(ULONG));
		UINT pCount; m_fModFile.Read(&pCount,sizeof(ULONG));

	// read interval list
		for(UINT i=0; i<iCount; i++)
		{
			CInterval *pint = new CInterval();
			m_fModFile.Read(pint->m_name,INTERVAL_NAME_SIZE);
			m_fModFile.Read(&pint->m_interval,sizeof(INTERVAL));
			if(!m_intList.AddInterval(pint)) delete pint;
		}
	// read program list
		for(UINT  i=0; i<pCount; i++)
		{
			CProgram *pprog = new CProgram();
			m_fModFile.Read(pprog->m_name,SEGMENT_NAME_SIZE);
			m_fModFile.Read(&pprog->m_opseg,sizeof(OPSEG));

			pprog->m_toffset = 0;
			pprog->m_doffset = 0;
			
			if(!m_progList.AddSegment(pprog)) delete pprog;
		}
	//------------------------------------------------------
		m_name = pFullName;
	//------------------------------------------------------------------------------
	// write to magazine
		CString mess;
		mess.Format( "------------------------------------------------"
					"\nОткрытие модели ПЗУ: %s ",m_name);
		MessageToMag(mess);
		MessageOut(mess);
	//------------------------------------------------------------------------------
		m_modified = FALSE;
	}
	catch (CError &err)
	{
		res = FALSE;
		err.Out();		
	}
	catch (...)
	{
		res = FALSE;
		err.SetError(ERR_FILE_OPEN,pFullName);
		err.Out();
	}
	
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::ModelSave()
{
	if( m_mode == CModel::modeView) return FALSE;
	
//----------------------------------------------------------------------------
	CString mess;
	if(!CheckTopSeg(mess)){ MessageOut(mess); return FALSE; }
//----------------------------------------------------------------------------
	CString fName(m_name);
	CError err;
	BOOL res = TRUE;
	try
	{	
	//save model	
		m_fModFile.SeekToBegin();
		m_fModFile.Write(ROM_MASK,ROM_MASK_SIZE);			// mask			(4)
		m_fModFile.Write(&m_set.AdrTsInRom,sizeof(ULONG));	// adr in rom	(4)
		
		m_fModFile.Write(&m_intList.m_count,sizeof(ULONG));	// int count	(4)
		m_fModFile.Write(&m_progList.m_count,sizeof(ULONG));// prog count	(4)
	//interval list save		
		POSITION pos;
		pos = m_intList.GetHeadPosition();				// int list
		while(pos!=NULL)
		{	
			CInterval *pint = (CInterval*)m_intList.GetNext(pos);
			m_fModFile.Write(&pint->m_name,INTERVAL_NAME_SIZE);
			m_fModFile.Write(&pint->m_interval,sizeof(INTERVAL));			
		}
	//program list save		
		pos = m_progList.GetHeadPosition();				//prog list
		while(pos!=NULL)
		{
			CProgram *pProg = (CProgram*)m_progList.GetNext(pos);
			m_fModFile.Write(pProg->m_name,SEGMENT_NAME_SIZE);
			m_fModFile.Write(&pProg->m_opseg,sizeof(OPSEG));
		}

	// write TopSeg
		m_fModFile.Seek(MODEL_HEADER_SIZE,CFile::begin);
		LONG off = PtoF(m_set.AdrTsInRom) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw 0;	// error flash address
		m_fModFile.Seek(off, CFile::current);

		pos = m_progList.GetHeadPosition();
		while(pos!=NULL)
		{
			CProgram *pProg = (CProgram*)m_progList.GetNext(pos);
			m_fModFile.Write(&pProg->m_opseg,sizeof(OPSEG));			
		}
		
	// write null block
		OPSEG nullOpseg(LAST_OPSEG_FILL_VAL);
		m_fModFile.Write(&nullOpseg,sizeof(OPSEG));
		m_fModFile.Flush();

	// clean model
		CString str;
		str.Format("Заполнить байтами фона пустоты в модели ПЗУ\n%s?",m_name);
		if(MessageBox(NULL,str,"Сообщение",MB_ICONQUESTION|MB_YESNO)==IDYES) ModelClean();
			
	//------------------------------------------------------------------------------
	// write to magazine
		mess.Format("Сохранение модели ПЗУ");
		MessageToMag(mess);
		MessageOut(mess);
	//------------------------------------------------------------------------------
	// copy trom->rom, tmag->mag
		if(	!CopyFile(AddExt(fName,TMPROM_EXT),AddExt(fName,ROM_EXT),FALSE)||
			!CopyFile(AddExt(fName,TMPMAG_EXT),AddExt(fName,MAG_EXT),FALSE)) throw 0;

		m_modified = FALSE;
	}
	catch (CError &err)
	{
		res = FALSE;
		err.Out();
	}
	catch (...)
	{
		res = FALSE;
		err.SetError(ERR_FILE_WRITE,m_name);
		err.Out();
	}
	
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::ModelSaveAs(LPCTSTR pFullName)
{
	if(m_mode == CModel::modeView) return FALSE;

//----------------------------------------------------------------------------
	CString mess;
	if(!CheckTopSeg(mess)){ MessageOut(mess); return FALSE; }
//----------------------------------------------------------------------------
	CString fName(pFullName);
	CString fOldName(m_name);
	CError err;
	BOOL res = TRUE;
	try
	{	
	// test pFullName extention
		if(GetExt(pFullName)!=ROM_EXT)
		{	err.SetError(ERR_FILE_FORMAT, pFullName);
			throw err;	}
	// save model
		m_fModFile.SeekToBegin();
		m_fModFile.Write(ROM_MASK,ROM_MASK_SIZE);			// mask			(4)
		m_fModFile.Write(&m_set.AdrTsInRom,sizeof(ULONG));	// adr in rom	(4)
		
		m_fModFile.Write(&m_intList.m_count,sizeof(ULONG));	// int count	(4)
		m_fModFile.Write(&m_progList.m_count,sizeof(ULONG));// prog count	(4)
	//interval list save		
		POSITION pos;
		pos = m_intList.GetHeadPosition();					// int list
		while(pos!=NULL)
		{
			CInterval *pint = (CInterval*)m_intList.GetNext(pos);
			m_fModFile.Write(&pint->m_name,INTERVAL_NAME_SIZE);
			m_fModFile.Write(&pint->m_interval,sizeof(INTERVAL));			
		}
	//program list save		
		pos = m_progList.GetHeadPosition();					//prog list
		while(pos!=NULL)
		{
			CProgram *pProg = (CProgram*)m_progList.GetNext(pos);
			m_fModFile.Write(pProg->m_name,SEGMENT_NAME_SIZE);
			m_fModFile.Write(&pProg->m_opseg,sizeof(OPSEG));
		}

	// write TopSeg
		m_fModFile.Seek(MODEL_HEADER_SIZE,CFile::begin);
		LONG off = PtoF(m_set.AdrTsInRom) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw 0;	// error flash address
		m_fModFile.Seek(off, CFile::current);

		pos = m_progList.GetHeadPosition();
		while(pos!=NULL)
		{
			CProgram *pProg = (CProgram*)m_progList.GetNext(pos);
			m_fModFile.Write(&pProg->m_opseg,sizeof(OPSEG));			
		}
		
	// write null block
		OPSEG nullOpseg(LAST_OPSEG_FILL_VAL);
		m_fModFile.Write(&nullOpseg,sizeof(OPSEG));
		m_fModFile.Flush();
	
	// clean model
		CString str;
		str.Format("Заполнить байтами фона пустоты в модели ПЗУ\n%s?",m_name);
		if(MessageBox(NULL,str,"Сообщение",MB_ICONQUESTION|MB_YESNO)==IDYES) ModelClean();
	//------------------------------------------------------------------------------
	// write to magazine
		mess.Format("Сохранение модели ПЗУ");
		MessageToMag(mess);
		MessageOut(mess);
	//------------------------------------------------------------------------------
	// close files
		m_fModFile.Close();	m_fMagFile.Close();

	// rename trom->new trom, tmag->new tmag
		if(	!MoveFileEx(AddExt(fOldName,TMPROM_EXT),
						AddExt(fName,TMPROM_EXT),MOVEFILE_REPLACE_EXISTING) ||
			!MoveFileEx(AddExt(fOldName,TMPMAG_EXT),
						AddExt(fName,TMPMAG_EXT),MOVEFILE_REPLACE_EXISTING)	) throw 0;
	// copy trom->rom, tmag->mag
		if(	!CopyFile(AddExt(fName,TMPROM_EXT),AddExt(fName,ROM_EXT),FALSE)||
			!CopyFile(AddExt(fName,TMPMAG_EXT),AddExt(fName,MAG_EXT),FALSE)	) throw 0;
	// open trom file for edit
		if(!m_fModFile.Open(AddExt(fName,TMPROM_EXT),
						CFile::modeReadWrite|CFile::shareDenyWrite)) throw 0;
	// open tmag file for edit
		if(!m_fMagFile.Open(AddExt(fName,TMPMAG_EXT),
						CFile::modeWrite|CFile::shareDenyWrite)) throw 0;
		
		m_name = pFullName;
		m_modified = FALSE;
	}
	catch (CError &err)
	{
		res = FALSE;
		err.Out();
	}
	catch (...)
	{
		res = FALSE;
		err.SetError(ERR_FILE_WRITE,pFullName);
		err.Out();
	}
	
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::ModelClean()
{
/*	//----------------------	GLOBAL_BEGIN
	// 000000000000000000000
	////////////////////////	segment 0
	// 000000000000000000000
	////////////////////////	segment n
	// 000000000000000000000
	//----------------------	GLOBAL_END
*/
	if( m_mode == CModel::modeView) return FALSE;

	BOOL res = TRUE;
	CArray<INTERVAL,INTERVAL> int_array;	// array of intervals

// Load programs to array
	POSITION pos = m_progList.GetHeadPosition();
	while(pos!=NULL)
	{	CProgram *pProg = (CProgram*)m_progList.GetNext(pos);
		if(pProg->m_opseg.IsReserve()) continue;
		INTERVAL val(	PtoF(pProg->m_opseg.m_flash),
						PtoF(pProg->m_opseg.m_flash) + pProg->GetTextDataSize());	//>>
		int_array.Add(val);
	}
// Add	topseg to array
	ULONG tsSize = (m_progList.m_count+1)*sizeof(OPSEG);
	INTERVAL val(	PtoF(m_set.AdrTsInRom),
					PtoF(m_set.AdrTsInRom) + tsSize);								//>>
	int_array.Add(val);
// Sort array
	SortArrayOfIntervals(int_array);
// Clean model file
	CError err;
	try
	{	ULONGLONG  size = 0;
		int count = int_array.GetSize();
		ULONGLONG off = MODEL_HEADER_SIZE;
		if(PtoF(int_array[0].beg) > PtoF(m_set.RomGlobalBegin))
		{	size = PtoF(int_array[0].beg) - PtoF(m_set.RomGlobalBegin);
			if(!WriteCharToFile(UINT(m_fModFile.m_hFile),NULL,off,size,m_set.NullByte,&err)) throw err;
		}
		
		for(int i=0; i<count-1; i++)
		{
			off = MODEL_HEADER_SIZE + PtoF(int_array[i].end) - PtoF(m_set.RomGlobalBegin);	//>>
			if(PtoF(int_array[i+1].beg) > PtoF(int_array[i].end))
			{	size = PtoF(int_array[i+1].beg) - PtoF(int_array[i].end);					//>>
				if(!WriteCharToFile(UINT(m_fModFile.m_hFile),NULL,off,size,m_set.NullByte,&err)) throw err;
			}
		}

		off = MODEL_HEADER_SIZE + PtoF(int_array[count-1].end) - PtoF(m_set.RomGlobalBegin);	//>>
		if(!WriteCharToFileTillEOF(UINT(m_fModFile.m_hFile),NULL,off,m_set.NullByte,&err)) throw err;
	}
	catch(CError &e)
	{
		e.Out();
		res = FALSE;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::ModelForPrint(LPCTSTR pFullName)
{
	BOOL res = TRUE;
	CString fName(pFullName);

	CError err;
	CStdioFile file;
	CFileException e;
	try
	{
	// open file
		if(!file.Open(fName,CFile::modeCreate|CFile::modeWrite,&e))
		{
			err.SetError(ERR_FILE_OPEN, fName);
			throw err;
		}
	// write header
		CString str;
		CTime t = CTime::GetCurrentTime();
		str.Format("%.2d.%.2d.%.4d ( %.2d:%.2d ) %s",t.GetDay(),t.GetMonth(),
					t.GetYear(),t.GetHour(),t.GetMinute(),m_name);
		file.WriteString(str);
	// write address in rom
		file.WriteString("\n\n--------------------------------------------------------------");
		str.Format("\n0x%.8X (Адрес ТОПСЕГ в ПЗУ)",m_set.AdrTsInRom);
		file.WriteString(str);

	// write intervals
		file.WriteString("\n\n--------------------------------------------------------------");
		file.WriteString("\nИнтервалы\n");
				
		UINT count = m_intList.m_count;
		UINT i;
		for(i=0; i<count; i++)
		{
			CInterval *pint = m_intList.GetInterval(i);
			if(pint==NULL) continue;
			str.Format("\n%s",pint->ToStr());
			file.WriteString(str);
		}

	// write opsegs
		file.WriteString("\n\n--------------------------------------------------------------");
		file.WriteString("\nПрограммы");
		
		count = m_progList.m_count;
		for(i=0; i<count; i++)
		{
			CProgram *pprog = m_progList.GetSegment(i);
			if(pprog==NULL) continue;
			str.Format("\n\n %d)#0x%.8X#%s",i,
						(m_set.AdrTsInRom+i*sizeof(OPSEG)),pprog->ToStr());
			file.WriteString(str);
		}				
	}
	catch (CError &err)
	{
		res = FALSE;
		err.Out();
	}
	catch (...)
	{
		res = FALSE;
		CError err(ERR_FILE_WRITE, fName);
		err.Out();
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::IntervalAdd(CInterval *pint)
{
	if( m_mode == CModel::modeView) return FALSE;

// test interval
	if(!pint->Test()){ CError err(ERR_BAD_BORDERS); err.Out(); return FALSE; }
// add interval to list
	if(m_intList.AddInterval(pint))
	{
	//------------------------------------------------------------------------------
	// write to magazine
		CString mess;
		mess.Format("Добавление интервала:\n%s",pint->ToStr());
		MessageToMag(mess);
		MessageOut(mess);
	//------------------------------------------------------------------------------
		m_modified = TRUE;

		return TRUE;
	}

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::IntervalDel(int index)
{
	if( m_mode == CModel::modeView) return FALSE;
	
	CInterval *pint = (CInterval*)m_intList.GetInterval(index);
	if(pint==NULL) return FALSE;
	
	CString s_int = pint->ToStr();	//interval at string form
		
// test program list
	CArray <USHORT,USHORT> int_bl; int_bl.Add(index);
	CString mess_out;
	if(!m_progList.IsInIntList(&m_intList,mess_out,NULL,&int_bl))
	{
		MessageOut(mess_out);		
		return FALSE;
	}
			
// delete interval from list
	if(m_intList.DelInterval(index))
	{
	//------------------------------------------------------------------------------
	// write to magazine
		CString mess;
		mess.Format("Удаление интервала:\n%s", s_int);
		MessageToMag(mess);
		mess_out += mess; MessageOut(mess_out);
	//------------------------------------------------------------------------------
		m_modified = TRUE;

		return TRUE;
	}

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::IntervalEdit(int index, CInterval *pint)
{
	if( m_mode == CModel::modeView) return FALSE;

	CInterval old_int(m_intList.GetInterval(index));

	if(m_intList.EditInterval(index,pint))
	{	// test program list
		CString mess_out;
		if(!m_progList.IsInIntList(&m_intList,mess_out,NULL,NULL))
		{	
			MessageOut(mess_out);
			m_intList.EditInterval(index,&old_int);
			return FALSE;
		}
	//------------------------------------------------------------------------------
	// write to magazine
		CString mess;
		mess.Format( "Редактирование интервала:\n"
				 "%s\n   -->\n%s", old_int.ToStr(),pint->ToStr());
		MessageToMag(mess);
		mess_out += mess; MessageOut(mess_out);
	//------------------------------------------------------------------------------		
		m_modified = TRUE;

		return TRUE;
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentWriteToMod(CProgram *prog)
{
	if( m_mode == CModel::modeView) return FALSE;
	
	CError err;
	BOOL res = TRUE;

	if(prog->m_opseg.IsReserve()) return TRUE;

	//-------------------------------------------------------------
	// get blocks from program
	ULONG tsize,dsize;
	tsize = prog->GetTextSize(); BYTE *tblock = new BYTE[tsize+1];
	dsize = prog->GetDataSize(); BYTE *dblock = new BYTE[dsize+1];
	//-------------------------------------------------------------
	// write blocks to model file
	// skip model header
	CString fName; 
	try
	{	
		fName.Format("%s",prog->m_name);
		if( !GetBlockFromFile(fName, prog->m_toffset, tsize, tblock, &err)||
			!GetBlockFromFile(fName, prog->m_doffset, dsize, dblock, &err))	throw err;
		
		
		m_fModFile.Seek(MODEL_HEADER_SIZE,CFile::begin);
		// write text and data sections
		ULONG off = PtoF(prog->m_opseg.m_flash) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw 0;	// error flash address
		m_fModFile.Seek(off, CFile::current);
		m_fModFile.Write(tblock,tsize);
		m_fModFile.Write(dblock,dsize);
		m_fModFile.Flush();
	}
	catch (CError &e)
	{
		e.Out();
		res = FALSE;
	}
	catch (...)
	{
		CError err(ERR_FILE_WRITE, m_name);
		err.Out();
		res = FALSE;
	}
	
	if(tblock!=NULL) delete [] tblock;
	if(dblock!=NULL) delete [] dblock;
	//-------------------------------------------------------------
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentMoveInMod(CProgram *old_prog, ULONG new_flash)
{
	if( m_mode == CModel::modeView) return FALSE;
	
	CError err;
	BOOL res = TRUE;
	if(	(old_prog->m_opseg.IsReserve())||
		(old_prog->m_opseg.m_flash == new_flash)) return TRUE;

// get block from model
	ULONG size = old_prog->GetTextDataSize();
	BYTE *block = new BYTE[size]; memset(block,0x00,size);

	try
	{			
	// read program block from model file
		ULONG off = PtoF(old_prog->m_opseg.m_flash) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw ERR;	// error flash address
		m_fModFile.Seek(MODEL_HEADER_SIZE+off, CFile::begin);
		m_fModFile.Read(block, size);
	// write program block to model file
		off = PtoF(new_flash) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw ERR;	// error flash address
		m_fModFile.Seek(MODEL_HEADER_SIZE+off, CFile::begin);
		m_fModFile.Write(block, size);
		m_fModFile.Flush();
	}
	catch (...)
	{
		err.SetError(ERR_FILE_WRITE, m_name);
		err.Out();
		res = FALSE;
	}
	
	if(block!=NULL) delete [] block;
	
	//-------------------------------------------------------------
	return res;	
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentAdd(CProgram *pprog)
{
	if( m_mode == CModel::modeView) return FALSE;

	CString mess;

	if(!pprog->IsInProgList(&m_progList))
	{

	// test program
		mess.Format("Проверка сегмента %s\n",pprog->m_name);

	// test address in ROM with global rom borders	
		ULONG ph_adr, ph_beg, ph_end;
		ph_adr = PtoF(pprog->m_opseg.m_flash);
		ph_beg = PtoF(m_set.RomGlobalBegin);
		ph_end = PtoF(m_set.RomGlobalEnd);
		
		if((ph_adr < ph_beg) || (ph_adr >= ph_end))
		{	
			CString str;
			str.Format("   %s Адрес в ПЗУ выходит за границы ПЗУ\n",ERR_MESS);
			mess += str;

			MessageOut( mess);
			return FALSE;
		}

	// test program with intervals
		if(!pprog->IsInIntList(&m_intList, mess))
		{
			MessageOut(mess);
			return FALSE;
		}

	// test pprog with programs
		if(pprog->IntersectsProgList(&m_progList,mess))
		{
			MessageOut(mess);
			return FALSE;
		}
	// add segment
		if(!SegmentWriteToMod(pprog)) return FALSE;
	}

	if(!m_progList.AddSegment(pprog)) return FALSE;
		
//-----------------------------------------------------------------
// write to magazine
	CString str = pprog->ToStr();
	str = "Добавление сегмента:\n" + str;
	MessageToMag(str);
	mess += str;
	MessageOut(mess);
//-----------------------------------------------------------------
	m_modified = TRUE;

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentDown(int index)
{
	if( m_mode == CModel::modeView) return FALSE;

	if((UINT)index < m_progList.m_count-1)
	{	
		CProgram prog(m_progList.GetSegment(index));
		if(m_progList.MoveDown(index))
		{
		//------------------------------------------------------------------------------
		// write to magazine
			CString str;
			str.Format( "Перемещение сегмента %s\n"
						"   из позиции %d ---> %d\n",
						prog.m_name, index, index+1);
			MessageToMag(str);
			MessageOut(str);
		//------------------------------------------------------------------------------
			m_modified = TRUE;
			return TRUE;
		}		
	}

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentUp(int index)
{
	if( m_mode == CModel::modeView) return FALSE;

	if(index != 0)
	{	
		CProgram prog(m_progList.GetSegment(index));
		if(m_progList.MoveUp(index))
		{
		//------------------------------------------------------------------------------
		// write to magazine
			CString str;
			str.Format( "Перемещение сегмента %s\n"
						"   из позиции %d ---> %d\n",
						prog.m_name, index, index-1);
			MessageToMag(str);
			MessageOut(str);
		//------------------------------------------------------------------------------
			m_modified = TRUE;
			return TRUE;
		}		
	}

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentAddRes()
{
	if( m_mode == CModel::modeView) return FALSE;

// prepare reserve
	CProgram *resProg = new CProgram();
	resProg->Fill(RES_NAME,RES_FILL_VAL);
	if(m_progList.AddSegment(resProg))
	{
	//-----------------------------------------------------------------
	// write to magazine
		CString str("Добавление резерва");
		MessageToMag(str);
		MessageOut(str);
	//-----------------------------------------------------------------
		m_modified = TRUE;
		return TRUE;
	}
	else delete resProg;
	
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentDel(int index)
{
	if( m_mode == CModel::modeView) return FALSE;

	CProgram *pprog = (CProgram*)m_progList.GetSegment(index);
	if(pprog==NULL) return FALSE;
	
	CString s_prog = pprog->ToStr();	//interval at string form
		
// delete program from list
	if(m_progList.DelSegment(index))
	{
	//------------------------------------------------------------------------------
	// write to magazine
		CString mess;
		mess.Format("Удаление сегмента:\n%s", s_prog);
		MessageToMag(mess);
		MessageOut(mess);
	//------------------------------------------------------------------------------
		m_modified = TRUE;

		return TRUE;
	}

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentEdit(int index, CProgram *pprog)
{
	if( m_mode == CModel::modeView) return FALSE;

// test program
	CString mess;
	mess.Format("Проверка сегмента %s\n",pprog->m_name);

// test address in ROM with global rom borders	
	ULONG ph_adr, ph_beg, ph_end;
	ph_adr = PtoF(pprog->m_opseg.m_flash);
	ph_beg = PtoF(m_set.RomGlobalBegin);
	ph_end = PtoF(m_set.RomGlobalEnd);
	
	if((ph_adr < ph_beg) || (ph_adr >= ph_end))
	{	
		CString str;
		str.Format("   %s Адрес в ПЗУ выходит за границы ПЗУ\n",ERR_MESS);
		mess += str;
		MessageOut(mess);
		return FALSE;
	}

// test program with intervals
	if(!pprog->IsInIntList(&m_intList, mess))
	{
		MessageOut(mess);
		return FALSE;
	}

// test pprog with programs
	CArray <USHORT,USHORT> black_list;
	black_list.Add(index);
	BOOL res = pprog->IntersectsProgList(&m_progList,mess,&black_list);
	black_list.RemoveAll();

	if(res)
	{
		MessageOut(mess);
		return FALSE;
	}

// edit segment
	CProgram old_prog(m_progList.GetSegment(index));	//edited element
	
	if(old_prog.m_opseg.m_csopseg == pprog->m_opseg.m_csopseg)	// nothing changed
	{	CString str; str.Format("Сегмент %s не изменился\n",old_prog.m_name);
		mess += str;
		MessageOut(mess);
		return TRUE;
	}
	if(SegmentMoveInMod(&old_prog, pprog->m_opseg.m_flash))
	{
		if(m_progList.EditSegment(index, pprog))
		{
		//------------------------------------------------------------------------------
		// write to magazine
			CString str;
			str.Format("Редактирование сегмента:\n   %s\n",old_prog.m_name);
			str += pprog->Compare(&old_prog);					
			MessageToMag(str);
			mess += str;
			MessageOut(mess);
		//------------------------------------------------------------------------------
			m_modified = TRUE;
			return TRUE;
		}
	}
	
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentChange(int index, CProgram *pprog)
{
	if( m_mode == CModel::modeView) return FALSE;

// test program
	CString mess;
	mess.Format("Проверка сегмента %s\n",pprog->m_name);

// test address in ROM with global rom borders	
	ULONG ph_adr, ph_beg, ph_end;
	ph_adr = PtoF(pprog->m_opseg.m_flash);
	ph_beg = PtoF(m_set.RomGlobalBegin);
	ph_end = PtoF(m_set.RomGlobalEnd);
	
	if((ph_adr < ph_beg) || (ph_adr >= ph_end))
	{	
		CString str;
		str.Format("   %s Адрес в ПЗУ выходит за границы ПЗУ\n",ERR_MESS);
		mess += str;
		MessageOut(mess);
		return FALSE;
	}

// test program with intervals
	if(!pprog->IsInIntList(&m_intList, mess))
	{
		MessageOut(mess);
		return FALSE;
	}

// test pprog with programs
	CArray <USHORT,USHORT> black_list;
	black_list.Add(index);
	BOOL res = pprog->IntersectsProgList(&m_progList,mess,&black_list);
	black_list.RemoveAll();

	if(res)
	{
		MessageOut(mess);
		return FALSE;
	}

	CProgram old_prog(m_progList.GetSegment(index));	// edited element
	
// change segment
	if(SegmentWriteToMod(pprog))
	{	
		if(m_progList.EditSegment(index,pprog))
		{
		//------------------------------------------------------------------------------
		// write to magazine
			CString str;
			str.Format("Замена сегмента:\n%s\nна\n%s",old_prog.ToStr(), pprog->ToStr());
			MessageToMag(str);
			mess += str;
			MessageOut(mess);
		//------------------------------------------------------------------------------		
			m_modified = TRUE;
			return TRUE;
		}
	}

	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SegmentListRefresh(CPtrList *refPrList)
{
	if( m_mode == CModel::modeView) return FALSE;

	BOOL res = TRUE;
	CString mess_out;
	CArray<USHORT,USHORT> black_list;
	POSITION pos = refPrList->GetHeadPosition();
	while(pos!=NULL)
	{	
		CTmpSegment *pprog = (CTmpSegment*)refPrList->GetNext(pos);		// pprog - temp program for testing
		if(pprog==NULL) continue;
		black_list.Add(pprog->index);
	}

// test programs
Test:
	pos = refPrList->GetHeadPosition();
	while(pos!=NULL)
	{	
		BOOL ok = TRUE;
		CTmpSegment *pprog = (CTmpSegment*)refPrList->GetNext(pos);		// pprog - temp program for testing
		if(pprog==NULL) continue;
		
		CString buf;
		buf.Format("Проверка сегмента %s\r\n",pprog->m_name);
		mess_out += buf;
		
		//------------------------------------------------------------------------------------------
		// Is it in intervals ?
		if(!pprog->IsInIntList(&m_intList, mess_out)) ok = FALSE;
		
		//------------------------------------------------------------------------------------------
		// Does it intersect refPrList ?
		POSITION p = refPrList->GetHeadPosition();
		while(p!=NULL)
		{	
			CTmpSegment *tmpProg = (CTmpSegment*)refPrList->GetNext(p);
			if(tmpProg==NULL) continue;
			if(pprog->IntersectsProgram(tmpProg, mess_out))	ok = FALSE;
		}

		//------------------------------------------------------------------------------------------
		// Does it intersect ProgList without black list ?
		if(pprog->IntersectsProgList(&m_progList, mess_out, &black_list))	ok = FALSE;

		if(!ok)
		{
			res = FALSE;
			CString buf;
			buf.Format("   Удаление сегмента %s из списка обновляемых\r\n",pprog->m_name);
			mess_out += buf;
		// correct black list
			RemoveFromArray( pprog->index,&black_list);
		// correct refresh list
			refPrList->RemoveAt( refPrList->Find(pprog));
			delete pprog;
			goto Test;
		}
	}

	black_list.RemoveAll();

// refresh programs
	CString mess;
	pos = 	refPrList->GetHeadPosition();
	while(pos)
	{
		CTmpSegment *pNode = (CTmpSegment*)refPrList->GetNext(pos);
		if(!SegmentWriteToMod(pNode)) continue;
			
		CProgram old_prog(m_progList.GetSegment(pNode->index));
		CString buf;
		buf.Format( "Обновление сегмента:\n   %s\n",pNode->m_name);
		buf += pNode->Compare(&old_prog);
		mess += buf;
		
		m_progList.EditSegment(pNode->index, pNode );

		m_modified = TRUE;
	}
//------------------------------------------------------------------------------
// write to magazine
	MessageToMag(mess);
	mess_out += mess; MessageOut(mess_out);
//------------------------------------------------------------------------------

	return res;
}

//////////////////////////////////////////////////////////////////////////////
ULONG CModel::GetSegmentCodes(int index, BYTE* &pBlock)
{
	CError err;
	
	CProgram *prog = (CProgram*)m_progList.GetSegment(index);
	if( prog==NULL || prog->m_opseg.IsReserve()) return 0;

// get block from model
	ULONG size = prog->GetTextDataSize();
	pBlock = new BYTE[size]; memset(pBlock,0x00,size);

	try
	{			
	// read program block from model file
		ULONG off = PtoF(prog->m_opseg.m_flash) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw ERR;	// error flash address
		m_fModFile.Seek(MODEL_HEADER_SIZE+off, CFile::begin);
		m_fModFile.Read(pBlock, size);
	}
	catch (...)
	{
		delete [] pBlock;
		err.SetError(ERR_FILE_READ, m_name);
		err.Out();
		size = 0;
	}
	
	return size;
}

//////////////////////////////////////////////////////////////////////////////
ULONG CModel::GetTopSegCodes(BYTE* &block)
{
	if(m_mode==modeEdit) return 0;

	CError err;
	ULONG count = GetSegmentCount() + 1;
	ULONG size = count* sizeof(OPSEG); 
			
	try
	{
	// read TopSeg
		m_fModFile.Seek(MODEL_HEADER_SIZE,CFile::begin);
		LONG off = PtoF(m_set.AdrTsInRom) - PtoF(m_set.RomGlobalBegin);
		if( off < 0 ) throw 0;	// error flash address
		m_fModFile.Seek(off, CFile::current);

		block = new BYTE[size]; memset(block,0x00,size);
		m_fModFile.Read(block,size);
	}
	catch (...)
	{
		delete []block;
		err.SetError(ERR_FILE_READ, m_name);
		err.Out();
		return 0;
	}	
	
	return size;
}

//////////////////////////////////////////////////////////////////////////////
BOOL CModel::SettingsEdit(CSettings *pset)
{
	if( m_mode == CModel::modeView) return FALSE;
	
	CString mess("Редактирование настроек:\n");
	if(pset->Compare(&m_set, mess))
	{
		return TRUE;
	}

	m_set.Copy(pset);
//------------------------------------------------------------------------------
// write to magazine
	MessageToMag(mess);
	MessageOut(mess);
//------------------------------------------------------------------------------
	m_modified = TRUE;

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////
BOOL CModel::CheckTopSeg(CString &mess)
{
	ULONG tsSize = (m_progList.m_count+1)*sizeof(OPSEG);
	ULONG tsBeg = PtoF(m_set.AdrTsInRom);
	ULONG tsEnd = tsBeg + tsSize;	//>>
//----------------------------------------------------------
	// проверка на попадание в интервалы
	BOOL ok = FALSE;
	POSITION pos = m_intList.GetHeadPosition();
	while(pos)
	{	CInterval *pNode = (CInterval*)m_intList.GetNext(pos);
		ULONG b = PtoF(pNode->m_interval.beg);
		ULONG e = PtoF(pNode->m_interval.end);
		if(!ok){ if((b <= tsBeg)&&(e >= tsEnd) ) ok = TRUE;}
		else break;
	}
	if(!ok)
	{
		mess.Format("   %s ТОПСЕГ не попадает ни в один интервал",ERR_MESS);
		return FALSE;
	}
//----------------------------------------------------------
	ok = TRUE;
	// проверка на пересечение с программами
	pos = m_progList.GetHeadPosition();
	while(pos)
	{	CProgram *pNode = (CProgram*)m_progList.GetNext(pos);
		ULONG prog_beg = PtoF(pNode->m_opseg.m_flash);
		ULONG prog_end = prog_beg + pNode->GetTextDataSize();	//>>
		//проверка на пересечение
		if(Intersection(tsBeg,tsEnd,prog_beg,prog_end))
		{	CString str;
			str.Format("   %s Пересечение ТОПСЕГ с %s\r\n",ERR_MESS,pNode->m_name);
			mess += str;
			ok = FALSE;
		}
	}

	return ok;
}

