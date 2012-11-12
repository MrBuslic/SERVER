////////////////////////////////////////////////////////////////////////////
// dbginfo.cpp
/////////////////////////////////////////////////////////////////////////////
//#include "stdafx.h"

#include <afxwin.h>
#include <afxmt.h>
                      
#include "defs.h"
#include "dbginfo.h"
#include "Tools.h"

#include <iostream>

const BYTE OBJ_TYPE0[] = {0x00,0x05,0x05};
const BYTE OBJ_TYPE1[] = {0x01,0x05,0x05};

/////////////////////////////////////////////////////////////////////////////
UINT16	START_ADDR=0x2080;
/////////////////////////////////////////////////////////////////////////////
int CEDI::CFDI::fdiLoad(LPCTSTR lpName)
{
	int res = ERROR_NO;
	try
	{	BYTE buf[256],b; 
		CFile f(lpName,CFile::modeRead);
	// test object file type
		f.Read(buf,3);
		if(memcmp(buf,OBJ_TYPE0,3) && memcmp(buf,OBJ_TYPE1,3)) throw (int)ERROR_DBGINFO;
	// get kind of source
		f.Read(&b,1);
		if(b!=0x10 && b!=0x11) throw (int)ERROR_NO;
	// get source file name
		f.Seek(3,CFile::current);
		f.Read(&b,1);
		f.Seek(b+17,CFile::current);
		f.Read(&b,1); f.Read(buf,b); memcpy(name,buf,b);
		f.Close();
	}
	catch( int e )
	{
		res = e;
	}
	catch( ... )
	{
		res = ERROR_DBGINFO;
	}

	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::CFDI::fdiAddr2Name(
						   UINT32 _addr,	// адрес
						   CString& _name	// имя						   
						   )
{
	BOOL res = FALSE;
	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = n2aLst.GetHeadPosition();
	while(pos!= NULL)
	{	DBG_N2A* pN2A = (DBG_N2A*)n2aLst.GetNext(pos);
		UINT32 a = pN2A->a; if(a>0xFFFF) a&=(~0xC000);
		
		if(pN2A && _addr==a)
		{	_name.Format("%s",pN2A->n);
			res = TRUE;
			break;	}
	}
	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::CFDI::fdiName2Addr(
						   LPCTSTR _name,
						   UINT32& _addr
						   )
{	
	BOOL res = FALSE;
	POSITION pos = n2aLst.GetHeadPosition();
	while(pos!= NULL)
	{	DBG_N2A* pN2A = (DBG_N2A*)n2aLst.GetNext(pos);
		if(pN2A && !strcmp(pN2A->n,_name))
		{	_addr = pN2A->a;
			res = TRUE;
			break;	}
	}
	return res;	
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::CFDI::fdiLine2Addr(
						   UINT32 _line,
						   UINT32& _addr
						   )
{	
	BOOL res = FALSE;

	POSITION pos = l2aLst.GetHeadPosition();
	while(pos!= NULL)
	{	DBG_L2A* pL2A = (DBG_L2A*)l2aLst.GetNext(pos);
		if(pL2A && pL2A->l==_line)
		{	_addr = pL2A->a;
			res = TRUE;
			break;	}
	}
	return res;	
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::CFDI::fdiAddr2Line(
						   UINT32 _addr,
						   UINT32& _line
						   )
{	
	BOOL res = FALSE;

	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = l2aLst.GetHeadPosition();
	while(pos!= NULL)
	{	UINT32 aCur;
		
		DBG_L2A* pCur = (DBG_L2A*)l2aLst.GetNext(pos);
		aCur = pCur->a;	if(aCur>0xFFFF) aCur&=(~0xC000);
		
		if(_addr==aCur)
		{	_line = pCur->l;
			res = TRUE;
			break;	}
	}
	return res;	
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::CFDI::fdiAddr2LineExt(
							  UINT32 _addr,
							  UINT32& _line
							  )
{
	BOOL res = FALSE;

	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = l2aLst.GetHeadPosition();
	while(pos!= NULL)
	{	UINT32 aCur,aNext;
		
		DBG_L2A* pCur = (DBG_L2A*)l2aLst.GetNext(pos);
		aCur = pCur->a;	if(aCur>0xFFFF) aCur&=(~0xC000);
		
		aNext = (pos) ? ((DBG_L2A*)(l2aLst.GetAt(pos)))->a : lastAddr;
		if(aNext>0xFFFF) aNext&=(~0xC000);

		if(_addr>=aCur && _addr<aNext)
		{	_line = pCur->l;
			res = TRUE;
			break;	}
	}
	return res;	
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
int CEDI::ediLoad(
			   LPCTSTR lpName,
			   BOOL loadCodes,
			   CStringList* pSrhDirLst
			   )
{
	int res = ERROR_NO;
	try
	{	name  = lpName;
	// get information from exe file	
		CStdioFile f1(lpName,CFile::modeRead|CFile::typeText);
		CString s, sType;
		DWORD pos;
		UINT32 a;
		CFDI*	pCurFDI = NULL;
		while(f1.ReadString(s))
		{	pos = f1.GetPosition();
			sType = s.Left(2);
		//////////////////////////////////////////////
		// name of file
			if(sType=="#0")
			{	UINT8 size = (UINT8)StrToULong(s.Mid(2,2),HEX);
				CString fnm = s.Mid(4,size);
				CFDI* pFDI = new CFDI(); strcpy(pFDI->name,fnm);
		// find FDI source full name
				CString path;
				::MakePath(path,::GetPath(name),"Debug");

				CString objFullName;
				::AddExt(fnm,OBJ_EXT);
				::MakePath(objFullName,path,fnm);

				if(::IsFileExist(objFullName)) pFDI->fdiLoad(objFullName);
				else if(pSrhDirLst)
				{	POSITION pos = pSrhDirLst->GetHeadPosition();
					while(pos)
					{	path = pSrhDirLst->GetNext(pos);
						::MakePath(objFullName,path,fnm);
						if(::IsFileExist(objFullName)){ pFDI->fdiLoad(objFullName); break; }
					}
				}			
		// add FDI to list		
				if(!fdiLst.AddTail(pFDI)){ delete pFDI; pFDI=NULL;}
				else pCurFDI = pFDI;				
			}else
		//////////////////////////////////////////////
			if(sType=="#2" || sType=="#1")
			{	
				UINT8 d = (s[2]=='0')? 0:4;
				UINT32 adr = (UINT32)StrToULong(s.Mid(3,4+d),HEX);
				UINT8 count = (UINT8)StrToULong(s.Mid(7+d,2),HEX);
			// load codes
				for(int i=0; i< count; i++)
				{	UINT8 b = (UINT8)StrToULong(s.Mid(9+d+2*i,2),HEX);
					DWORD p = (pos - (s.GetLength()+2))+(9+d+2*i);
					a = adr+i;
					if(loadCodes) pCurFDI->a2bLst.Add(DBG_A2B(adr+i,b,p));
				}
			// get last address
				if(	pCurFDI->lastAddr==0 ||
					pCurFDI->lastAddr==adr)
				{	a = adr+count;
					pCurFDI->lastAddr = a;	}
			
			}else
		//////////////////////////////////////////////
		// names
			if(	sType=="#3" || sType=="#4" ||
				sType=="#5" || sType=="#6"	)
			{
				if(!pCurFDI) continue;				
			//-----------------------------------------------------
			// names
				if(s.Find("#",2)==-1)
				{	
					UINT8 d = (s[2]=='0')? 0:4;
					DBG_N2A* pN2A = new DBG_N2A;
					a = (UINT32)StrToULong(s.Mid(3,4+d),HEX);
					pN2A->a = a;
											
					UINT8 size = (UINT8)StrToULong(s.Mid(7+d,2),HEX);					
					strcpy(pN2A->n,s.Mid(9+d,size));
					pCurFDI->n2aLst.AddTail(pN2A);
				// get end address
					if(!strcmp(pN2A->n,"?C_EXIT")) endAddr = pN2A->a;
				}else
			//-----------------------------------------------------
			// lines
				{	UINT8 d = (s[2]=='0')? 0:4;
					DBG_L2A* pL2A = new DBG_L2A;
					a = (UINT32)StrToULong(s.Mid(3,4+d),HEX);
					pL2A->a = a;
															
					UINT8 size = (UINT8)StrToULong(s.Mid(7+d,2),HEX)-1;
					pL2A->l = (UINT32)StrToULong(s.Mid(10+d,size),HEX);
					pCurFDI->l2aLst.AddTail(pL2A);
					pCurFDI->type = CFDI::typeC;
				}
			}else
		//////////////////////////////////////////////
		// entry point
			if(sType=="#8")
			{
				UINT8 d = (s[2]=='0')? 0:4;
				a = (UINT32)StrToULong(s.Mid(3,4+d),HEX);
				startAddr = a;
			}else
		//////////////////////////////////////////////
			{
				//throw (int)ERROR_FORMAT;
			}
		}
		f1.Close();
	}
	catch( CFileException *e )
	{
		e->ReportError();
		res = ERROR_REALIZE;		
	}
	return res;
}


/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::ediAddr2Name(
					 UINT32 _addr,
					 CString& _name,
					 CString& _fname
					 )
{
	BOOL res = FALSE;
	
	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = fdiLst.GetHeadPosition();
	while(pos!= NULL)
	{
		CFDI* pFDI = (CFDI*)fdiLst.GetNext(pos);
		if(pFDI!=NULL)
		{	if(!_fname.IsEmpty() && stricmp(_fname,pFDI->name)!=0) continue; 
			if(pFDI->fdiAddr2Name(_addr,_name))
			{ res = TRUE; _fname = pFDI->name; break; }
		}
	}
	
	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::ediName2Addr(
					 LPCTSTR _name,
					 UINT32& _addr,
					 CString& _fname
					 )
{
	BOOL res = FALSE;

	POSITION pos = fdiLst.GetHeadPosition();
	while(pos!= NULL)
	{	
		CFDI* pFDI = (CFDI*)fdiLst.GetNext(pos);
		if(pFDI!=NULL)
		{	if(	!_fname.IsEmpty() && stricmp(_fname,pFDI->name)!=0) continue; 
			if(pFDI->fdiName2Addr(_name,_addr))
			{ res = TRUE; _fname = pFDI->name; break; }
		}
	}

	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::ediLine2Addr(
					 UINT32 _line,
					 UINT32& _addr,
					 CString& _fname
					 )
{
	BOOL res = FALSE;

	POSITION pos = fdiLst.GetHeadPosition();
	while(pos!= NULL)
	{	
		CFDI* pFDI = (CFDI*)fdiLst.GetNext(pos);
		if(pFDI!=NULL)
		{	if(	!_fname.IsEmpty() && (stricmp(_fname,pFDI->name)!=0 ||
				pFDI->type!=CFDI::typeC)) continue; 
			if(pFDI->fdiLine2Addr(_line,_addr))
			{ res = TRUE; _fname = pFDI->name; break; }
		}
	}

	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::ediAddr2Line(
					 UINT32 _addr,
					 UINT32& _line,
					 CString& _fname
					 )
{
	BOOL res = FALSE;

	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = fdiLst.GetHeadPosition();
	while(pos!= NULL)
	{	
		CFDI* pFDI = (CFDI*)fdiLst.GetNext(pos);
		if(pFDI!=NULL)
		{	if(!_fname.IsEmpty() && (pFDI->type!=CFDI::typeC ||
				stricmp(_fname,pFDI->name)!=0)) continue; 
			if(pFDI->fdiAddr2Line(_addr,_line))
			{ res = TRUE; _fname = pFDI->name; break; }
		}
	}

	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CEDI::ediAddr2LineExt(
						UINT32 _addr,
						UINT32& _line,
						CString& _fname
						)
{
	BOOL res = FALSE;
	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = fdiLst.GetHeadPosition();
	while(pos!= NULL)
	{	
		CFDI* pFDI = (CFDI*)fdiLst.GetNext(pos);
		if(pFDI!=NULL)
		{	if(!_fname.IsEmpty() && (pFDI->type!=CFDI::typeC ||
				_fname.CompareNoCase(pFDI->name)!=0)) continue; 
			if(pFDI->fdiAddr2LineExt(_addr,_line))
			{ res = TRUE; _fname = pFDI->name; break; }
		}
	}

	return res;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::diTakeAddr(LPCTSTR lpStr, UINT32 &sa)
{
	BOOL res = FALSE;
//-------------------------------------
	CString enm,fnm,nm;
	char*	c;
	ULONG	v;
//-------------------------------------
	int len;
	if(lpStr && (len=strlen(lpStr)) && len>0)
	{	
	//||||||||||||||||||||||||||||||||||||||||||||||||
		if(lpStr[0]=='*' && len>1)			// is address
		{	CString sAdr(&lpStr[1]);
			int pos = sAdr.ReverseFind(':');
			if(pos==-1)
			{	v = strtoul(sAdr,&c,0);
				if(c==NULL || !strcmp(c,""))
				{	sa = v;
//!!!					if(sa>0xFFFF) sa&=(~0xC000);
					res = TRUE;	}				
			}
			else
			{	CString sbk = sAdr.Left(pos);		// bank
				v = (UINT16)strtoul(sbk,&c,HEX);
				if(c==NULL || !strcmp(c,""))
				{	sa = v;	sa = sa<<16;
					CString sofs = sAdr.Mid(pos+1);	// offset
					v = (UINT16)strtoul(sofs,&c,HEX);
					if(c==NULL || !strcmp(c,""))
					{	sa |= v;
//!!!						if(sa>0xFFFF) sa&=(~0xC000);
						res = TRUE;	}
				}
			}
		}
	//||||||||||||||||||||||||||||||||||||||||||||||||
		else								// is name
		{	CString sAdr(&lpStr[0]);
			int pos = sAdr.ReverseFind(':');
			if(pos!=-1 && pos < sAdr.GetLength() )
			{	nm = sAdr.Mid(pos+1);
				CString s = sAdr.Left(pos);
				if(::GetExt(s).CompareNoCase(EXE_EXT)==0) enm = s;
				else fnm = s;
			}
			else {	nm = sAdr;	}
		
			ULONG ln = strtoul(nm,&c,DEC);
			if(c==NULL || !strcmp(c,"")) // is line number
			{	if(_l2a(ln,v,fnm,enm)){ sa = v; res = TRUE; }	}
			else
				if(_n2a(nm,v,fnm,enm)){ sa = v; res = TRUE; }
		}
	}

	return res;	
}

/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::diIsEOP(UINT32 eAddr)
{
	BOOL res = FALSE;
	if(eAddr>0xFFFF) eAddr&=(~0xC000);

	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{	
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL)
		{	UINT32 e = pEDI->endAddr; if(e>0xFFFF) e&=(~0xC000);
			if(e==eAddr){res = TRUE; break;}
		}
	}
	return res;
}
/////////////////////////////////////////////////////////////////////////////
int CDbgInfo::diLoad(
				   LPCTSTR lpName,
				   BOOL loadCodes,
				   CEDI **p
				   )
{
	int res = ERROR_NO;
	
	CEDI* pedi=NULL;
	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{	
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(	pEDI!=NULL &&
			pEDI->name.CompareNoCase(lpName)==0)
		{ pedi = pEDI; break; }
	}	

	if(!pedi)
	{
//-----------------------------------------------------------------------	
		pedi = new CEDI();
//-----------------------------------------------------------------------	
		res = pedi->ediLoad(lpName,loadCodes,&srhDirLst);
		if(res!=ERROR_NO ||	!AddTail(pedi)){ delete pedi; pedi = NULL; }
	}
	else
	{	pedi->ediClean();
		res = pedi->ediLoad(lpName,loadCodes,&srhDirLst);
	}

	*p = pedi;
	return res;
}

/////////////////////////////////////////////////////////////////////////////
int CDbgInfo::diKill(LPCTSTR lpName)
{
	CString s("ALL");
	if(s.CompareNoCase(lpName)==0) _clean();

	POSITION pos = GetHeadPosition();
	while(pos!= NULL)
	{	CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL && pEDI->name.CompareNoCase(lpName)==0)
		{	pEDI->ediClean();
			break;	}
	}
	return ERROR_NO;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::_a2n(					// get name from address
						 UINT32 _addr,		// (i)address
						 CString& _name,	// (o)name
						 CString& _fname,	// (io)source file name
						 CString& _ename,	// (io)a32 file name
						 BOOL onlyINI		// (i)find ini INI name list only
						 )const
{
	BOOL res = FALSE;
	if(_addr>0xFFFF) _addr&=(~0xC000);

// find in ini list
	if(_fname.IsEmpty() && _ename.IsEmpty()){
	int cnt = n2aIniLst.GetSize();
	for(int i=0; i< cnt; i++)
	{	if(n2aIniLst[i].a==_addr)
		{	_name = n2aIniLst[i].n;  return TRUE;	}
	}}

	if(!onlyINI)
	{
// find in edi list
	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL)
		{	if(	!_ename.IsEmpty() &&
				_ename.CompareNoCase(::GetName(pEDI->name,TRUE))!=0) continue;
			if(pEDI->ediAddr2Name(_addr,_name,_fname))
			{ res = TRUE; _ename = pEDI->name; break; }
		}
	}
	}
	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::_n2a(					// get address from name
						 LPCTSTR _name,		// (i)name
						 UINT32& _addr,		// (o)symbolic address
						 CString& _fname,	// (io)source file name
						 CString& _ename,	// (io)a32 name
						 BOOL onlyINI		// (i)find in INI name list only
						 )const
{
	BOOL res = FALSE;
// find in ini list
	if(_fname.IsEmpty() && _ename.IsEmpty()){
	int cnt = n2aIniLst.GetSize();
	for(int i=0; i< cnt; i++)
	{	if(!stricmp(_name,n2aIniLst[i].n)){ _addr = n2aIniLst[i].a; return TRUE; }
	}}
	
	if(!onlyINI)
	{
// find in edi list
	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{	
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL)
		{	if(	!_ename.IsEmpty() &&
				_ename.CompareNoCase(pEDI->name)!=0) continue;
			if(pEDI->ediName2Addr(_name,_addr,_fname))
			{ res = TRUE; _ename = pEDI->name; break; }
		}
	}
	}
	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::_l2a(					// get address from file line
						 UINT32 _line,		// (i)line in file
						 UINT32& _addr,		// (o)symbolic address
						 CString& _fname,	// (io)source file name
						 CString& _ename	// (io)a32 file name
						 )const
{
	BOOL res = FALSE;

	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{	
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL)
		{	if(!_ename.IsEmpty() && _ename.CompareNoCase(pEDI->name)!=0) continue;
			if(pEDI->ediLine2Addr(_line,_addr,_fname))
			{ res = TRUE; _ename = pEDI->name; break; }
		}
	}
	return res;
}

/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::_a2l(					// get file line from address
						 UINT32 _addr,		// (i)symbolic address
						 UINT32& _line,		// (o)line in file
						 CString& _fname,	// (io)source file name
						 CString& _ename	// (io)a32 file name
						 )const
{
	BOOL res = FALSE;
	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{	
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL)
		{	if(!_ename.IsEmpty() && _ename.CompareNoCase(pEDI->name)!=0) continue;
			if(pEDI->ediAddr2Line(_addr,_line,_fname))
			{ res = TRUE; _ename = pEDI->name; break; }
		}
	}
	return res;
}
/////////////////////////////////////////////////////////////////////////////
BOOL CDbgInfo::_a2l_ext(
							UINT32 _addr,
							UINT32& _line,
							CString& _fname,
							CString& _ename
							)const
{
	BOOL res = FALSE;
	if(_addr>0xFFFF) _addr&=(~0xC000);

	POSITION pos = GetHeadPosition();
	while(pos!=NULL)
	{	
		CEDI* pEDI = (CEDI*)GetNext(pos);
		if(pEDI!=NULL)
		{	if(!_ename.IsEmpty() && _ename.CompareNoCase(pEDI->name)!=0) continue;
			if(pEDI->ediAddr2LineExt(_addr,_line,_fname))
			{ res = TRUE; _ename = pEDI->name; break; }
		}
	}
	return res;
}

