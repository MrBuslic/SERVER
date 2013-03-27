////////////////////////////////////////////////////////////////////
// program.cpp

#include "stdafx.h"
#include "AdrForm.cpp"
#include "interval.h"
#include "segment.h"

////////////////////////////////////////////////////////////////////
BOOL CProgram::operator ==(const CProgram& p)
{
	return ((strcmp(this->m_name,p.m_name)==0) &&
			(this->m_opseg==p.m_opseg));
}

////////////////////////////////////////////////////////////////////
BOOL CProgram::IsInIntList(const CIntList *pil, CString &mess,CArray<USHORT,USHORT> *black_list)
{
	// Проверка программных сегментов на попадание в интервалы
	// pil - список интервалов
	
	if(m_opseg.IsReserve()) return TRUE;

	ULONG tbeg,tend,dbeg,dend,bbeg,bend,tdbeg,tdend;
	BOOL tOK,dOK,bOK,tdOK;

	tbeg = PtoF(m_opseg.m_text); tend = PtoF(m_opseg.m_etext);
	dbeg = PtoF(m_opseg.m_data); dend = PtoF(m_opseg.m_edata);
	bbeg = PtoF(m_opseg.m_bss); bend = PtoF(m_opseg.m_ebss);

	tdbeg = PtoF(m_opseg.m_flash); tdend = tdbeg + GetTextDataSize();	//>>

	tOK = dOK = bOK = tdOK = FALSE;
	if(IsBinary()) dOK = bOK = tdOK = TRUE;

	USHORT index = 0;
	POSITION pos = pil->GetHeadPosition();
	while(pos)
	{	
		CInterval *pNode = (CInterval*)pil->GetNext(pos);
		
		if(IsOneOfArray(index, black_list))
		{ index++; continue; }
		
		ULONG b = PtoF(pNode->m_interval.beg);
		ULONG e = PtoF(pNode->m_interval.end);
		
		if(!tOK){	if((b <= tbeg)&&(e >= tend) ) tOK = TRUE;	}
		if(!dOK){	if( (b <= dbeg)&&(e >= dend) ) dOK = TRUE;	}
		if(!bOK){	if( (b <= bbeg)&&(e >= bend) ) bOK = TRUE;	}
		if(!tdOK){	if( (b <= tdbeg)&&(e >= tdend) ) tdOK = TRUE;	}

		if(tOK && dOK && bOK && tdOK) return TRUE;
		index++;
	}

	CString buf;

	buf.Format("   %s Секции: ",ERR_MESS);
	if(!tOK) buf += "Text ";
	if(!dOK) buf += "Data ";
	if(!bOK) buf += "Bss ";
	if(!tdOK) buf += "Text+Data ";
	buf += "не попадают в интервалы\n";
	mess += buf;
	
	return FALSE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgram::IsInProgList(const CProgList *pl)
{
	POSITION pos = pl->GetHeadPosition();
	while(pos)
	{	
		CProgram *prog = (CProgram*)pl->GetNext(pos);
		if((*this)==(*prog)) return TRUE;		
	}
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
BOOL CProgram::IntersectsProgList(const CProgList *pl, CString &mess, CArray<USHORT,USHORT> *black_list)
{
	// TRUE if program intersects program list
	// black_list - список индексов 
	if(m_opseg.IsReserve()) return FALSE;

	BOOL res = FALSE;
	
	USHORT index = 0;
	POSITION pos = pl->GetHeadPosition();
	while(pos)
	{	
		CProgram *prog = (CProgram*)pl->GetNext(pos);
		if(prog == this || prog->m_opseg.IsReserve() || IsOneOfArray(index, black_list))
		{ index++; continue; }
		
		if(IntersectsProgram(prog,mess)) res = TRUE;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////		
		index++;
	}

	return res;
}

////////////////////////////////////////////////////////////////////
BOOL CProgram::IntersectsProgram(const CProgram *prog, CString &mess)
{
	// TRUE if program intersects program list
	// black_list - список индексов 
	if((m_opseg.IsReserve()) || (prog->m_opseg.IsReserve()) ||
		(this==prog) || ((*this)==(*prog))) return FALSE;

	CString buf;
	BOOL res = FALSE;
	
	ULONG begf, endf;
	begf = PtoF(m_opseg.m_flash);
	endf = begf + GetTextDataSize();	//>>
	
	//проверка на пересечение во flash
	ULONG b,e;
	b = PtoF(prog->m_opseg.m_flash);
	e = b + prog->GetTextDataSize();	//>>

	if(Intersection(begf,endf,b,e))
	{
		res = TRUE;
		buf.Format("   %s Пересечение в ПЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
	}		
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//проверка на пересечение text в ОЗУ
	if(Intersection(m_opseg.m_text,m_opseg.m_etext,prog->m_opseg.m_text,prog->m_opseg.m_etext))
	{
		buf.Format("   %s Пересечение text в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_TEXT) != DONT_TEST_TEXT) ||
			((prog->m_opseg.m_flags & DONT_TEST_TEXT) != DONT_TEST_TEXT) )*/ res = TRUE;
	}
	//проверка на пересечение text c data в ОЗУ
	if(Intersection(m_opseg.m_text,m_opseg.m_etext,prog->m_opseg.m_data,prog->m_opseg.m_edata))
	{
		buf.Format("   %s Пересечение text и data в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_TEXT) != DONT_TEST_TEXT) ||
			((prog->m_opseg.m_flags & DONT_TEST_DATA) != DONT_TEST_DATA) )*/ res = TRUE;
	}
	//проверка на пересечение text c bss в ОЗУ
	if(Intersection(m_opseg.m_text,m_opseg.m_etext,prog->m_opseg.m_bss,prog->m_opseg.m_ebss))
	{
		buf.Format("   %s Пересечение text и bss в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_TEXT) != DONT_TEST_TEXT) ||
			((prog->m_opseg.m_flags & DONT_TEST_BSS) != DONT_TEST_BSS) )*/ res = TRUE;
	}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//проверка на пересечение data в ОЗУ
	if(Intersection(m_opseg.m_data,m_opseg.m_edata,prog->m_opseg.m_data,prog->m_opseg.m_edata))
	{
		buf.Format("   %s Пересечение data в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_DATA) != DONT_TEST_DATA) ||
			((prog->m_opseg.m_flags & DONT_TEST_DATA) != DONT_TEST_DATA) )*/ res = TRUE;
	}				
	//проверка на пересечение data с text в ОЗУ
	if(Intersection(m_opseg.m_data,m_opseg.m_edata,prog->m_opseg.m_text,prog->m_opseg.m_etext))
	{
		buf.Format("   %s Пересечение data и text в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_DATA) != DONT_TEST_DATA) ||
			((prog->m_opseg.m_flags & DONT_TEST_TEXT) != DONT_TEST_TEXT) )*/ res = TRUE;
	}
	//проверка на пересечение data с bss в ОЗУ
	if(Intersection(m_opseg.m_data,m_opseg.m_edata,prog->m_opseg.m_bss,prog->m_opseg.m_ebss))
	{
		buf.Format("   %s Пересечение data и bss в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_DATA) != DONT_TEST_DATA) ||
			((prog->m_opseg.m_flags & DONT_TEST_BSS) != DONT_TEST_BSS) )*/ res = TRUE;
	}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//проверка на пересечение bss в ОЗУ
	if(Intersection(m_opseg.m_bss,m_opseg.m_ebss,prog->m_opseg.m_bss,prog->m_opseg.m_ebss))
	{
		buf.Format("   %s Пересечение bss в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_BSS) != DONT_TEST_BSS) ||
			((prog->m_opseg.m_flags & DONT_TEST_BSS) != DONT_TEST_BSS) )*/ res = TRUE;
	}				
	//проверка на пересечение bss с text в ОЗУ
	if(Intersection(m_opseg.m_bss,m_opseg.m_ebss,prog->m_opseg.m_text,prog->m_opseg.m_etext))
	{
		buf.Format("   %s Пересечение bss и text в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_BSS) != DONT_TEST_BSS) ||
			((prog->m_opseg.m_flags & DONT_TEST_TEXT) != DONT_TEST_TEXT) )*/ res = TRUE;
	}
	//проверка на пересечение bss с data в ОЗУ
	if(Intersection(m_opseg.m_bss,m_opseg.m_ebss,prog->m_opseg.m_data,prog->m_opseg.m_edata))
	{
		buf.Format("   %s Пересечение bss и data в ОЗУ с %s\r\n",ERR_MESS,prog->m_name);
		mess += buf;
		/*if( ((m_opseg.m_flags & DONT_TEST_BSS) != DONT_TEST_BSS) ||
			((prog->m_opseg.m_flags & DONT_TEST_DATA) != DONT_TEST_DATA) )*/ res = TRUE;
	}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////		
	
	return res;
}

////////////////////////////////////////////////////////////////////
BOOL CProgram::Load(LPCTSTR fName,ULONG flags, ULONG arg,
					ULONG flash, ULONG res0, ULONG res1, ULONG res2)
{// flash == -1 => m_flash = m_text;

// testing file
	if(TestFileType(fName,ELF_MASK,&m_err))
	{//elf-file
		ULONG pT[9];
		if(!FormAddr (fName,pT,&m_err)) return FALSE;
		
		strcpy(m_name,fName);
		m_opseg.m_text = pT[0]; m_opseg.m_etext = pT[1];	//!!! указывает на следующий байт
		m_opseg.m_data = pT[2]; m_opseg.m_edata = pT[3];
		m_opseg.m_bss	= pT[4]; m_opseg.m_ebss  = pT[5];
		m_opseg.m_enpoint = pT[6];
		m_toffset = pT[7]; m_doffset = pT[8];

		// Подсчет КС секций
		m_opseg.m_cstext = GetCsum(m_name,m_toffset,m_opseg.m_etext - m_opseg.m_text);	//>>
		m_opseg.m_csdata = GetCsum(m_name,m_doffset,m_opseg.m_edata - m_opseg.m_data);	//>>

		// Установка переменных параметров ОПСЕГ
		if(flash==-1) m_opseg.m_flash = m_opseg.m_text;
		else m_opseg.m_flash = flash;

		m_opseg.m_flags = flags; m_opseg.m_arg = arg;
		m_opseg.m_res0 = res0; m_opseg.m_res1 = res1; m_opseg.m_res2 = res2;

		// Подсчет КС ОПСЕГ
		m_opseg.m_csopseg = m_opseg.GetCSum();
	}
	else
	{//bin-file
		CFile binFile;
		if(!binFile.Open(fName,CFile::modeRead)) return FALSE;
		ULONGLONG size =  binFile.SeekToEnd();
		binFile.Close();
		
		strcpy(m_name,fName);
		// Установка переменных параметров ОПСЕГ
		if(flash==-1) m_opseg.m_flash = 0;
		else m_opseg.m_flash = flash;
		m_opseg.m_text = m_opseg.m_flash;
		m_opseg.m_etext = m_opseg.m_text+size-1;
		
		m_opseg.m_data = 0; m_opseg.m_edata = 0;
		m_opseg.m_bss = 0; m_opseg.m_ebss = 0;
		m_opseg.m_enpoint = 0;
		
		// Подсчет КС секций
		m_opseg.m_cstext = GetCsum(m_name,0,size);
		m_opseg.m_csdata = 0;		

		m_opseg.m_flags = flags; m_opseg.m_arg = arg;
		m_opseg.m_res0 = res0; m_opseg.m_res1 = res1; m_opseg.m_res2 = res2;

		// Подсчет КС ОПСЕГ
		m_opseg.m_csopseg = m_opseg.GetCSum();
	}


	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgram::Copy(const CProgram *prog)
{
	if(prog==NULL) return FALSE;

	strcpy(m_name,prog->m_name);
	m_opseg.Copy(&prog->m_opseg);
		
	m_toffset = prog->m_toffset;
	m_doffset = prog->m_doffset;

	return TRUE;
}

////////////////////////////////////////////////////////////////////
void CProgram::Fill(CString name, ULONG fillValue)
{
	strcpy(m_name,name);
	m_opseg.Fill(fillValue);
	m_toffset = fillValue;	m_doffset = fillValue;
}

////////////////////////////////////////////////////////////////////
CString CProgram::ToStr()
{
	CString str;
	str.Format( "   %s\n%s",m_name, m_opseg.ToStr());

	return str;
}
////////////////////////////////////////////////////////////////////
CString CProgram::Compare(CProgram *prog)
{
	CString str, buf;
	if(stricmp(m_name, prog->m_name)!=0)
	{	buf.Format("   %s ---> %s\n", prog->m_name, m_name);
		str += buf;	}
	m_opseg.Compare(&prog->m_opseg, str);
	return str;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::AddSegment(CProgram *program)
{
	if(m_count>=SEGMENT_MAX_COUNT) return FALSE;
	if(AddTail(program)==NULL) return FALSE;
	m_count++;

	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::DelSegment(int index)
{ 
	POSITION pos = FindIndex(index);
	if(pos == NULL) return FALSE;
	CProgram *pprog = (CProgram*)GetAt(pos);
	RemoveAt(pos);
	delete pprog;
	m_count--;

	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::DelSegment(CProgram *pprog)
{ 
	POSITION pos = Find(pprog);
	if(pos == NULL) return FALSE;
	RemoveAt(pos);
	delete pprog;
	m_count--;
	
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::EditSegment(CProgram* pprog, CProgram *new_prog)
{
	POSITION pos = Find(pprog);
	if(pos == NULL) return FALSE;

	pprog->Copy(new_prog);
	
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::EditSegment(int index, CProgram *new_prog)
{
	POSITION pos = FindIndex(index);
	if(pos == NULL) return FALSE;
	
	CProgram *pprog = (CProgram*)GetAt(pos);
	pprog->Copy(new_prog);

	return TRUE;
}

////////////////////////////////////////////////////////////////////
CProgram* CProgList::GetSegment(int index)
{	
	POSITION pos = FindIndex(index);
	if(pos == NULL) return NULL;
	return ((CProgram*)GetAt(pos));
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::MoveUp(int index)
{
	if(index !=0)
	{
		//delete at old position
		POSITION pos = FindIndex(index);
		if(pos == NULL) return FALSE;
		CProgram *pprog = (CProgram*)GetAt(pos);
		RemoveAt(pos);
		//insert to new position
		pos = FindIndex(index-1);
		if(pos == NULL) return FALSE;
		InsertBefore(pos ,pprog);
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::MoveDown(int index)
{
	if(index != (GetCount()-1))
	{
		//delete at old position
		POSITION pos = FindIndex(index);
		if(pos == NULL) return FALSE;
		CProgram *pprog = (CProgram*)GetAt(pos);
		RemoveAt(pos);
		//insert to new position
		pos = FindIndex(index);
		if(pos == NULL) return FALSE;
		InsertAfter(pos ,pprog);
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CProgList::IsInIntList(CIntList *pil, CString &mess,
							CArray<USHORT,USHORT> *prog_bl,
							CArray<USHORT,USHORT> *int_bl)
{
	BOOL ok = TRUE;
	int index = 0;
	POSITION pos = GetHeadPosition();
	while(pos)
	{	
		CProgram *prog = (CProgram*)GetNext(pos);
		if(prog->m_opseg.IsReserve() || IsOneOfArray(index, prog_bl))
		{ index++; continue; }
		
		CString buf; buf.Format("Проверка сегмента %s\r\n",prog->m_name);	mess += buf;
		if(!prog->IsInIntList(pil,mess,int_bl))	ok = FALSE;

		index++;
	}

	return ok;
}


