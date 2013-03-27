///////////////////////////////////////////////////////////////////////////////////////////////
// Tools.cpp
#include "stdafx.h"
#include "tools.h"

/// *******************************************************************************************
CString AddExt(CString &fname, const char *ext)
{
	int pos = fname.ReverseFind('.');
	if(pos!=-1)	fname = fname.Left(pos);
	
	if (ext[0] != '.') fname += ".";
	fname+=ext;
	return fname;
}
/// *******************************************************************************************
CString &CorrectDir(CString &dir)  // with ending '\'
{
	int len = dir.GetLength();
	if (len>0 && dir[len-1]!='\\') dir += "\\";
	return dir;
}

/// *******************************************************************************************
CString &UnCorrectDir(CString &dir)  // without ending '\'
{
	int len = dir.GetLength();
	if (len>1 && dir[len-1]=='\\' && dir[len-2]!=':') dir = dir.Left(len-1);
	return dir;
}
/// *******************************************************************************************
char* ExtractFileName(const char * path, char* fname)
{
	int len = strlen(path);
	while(len && path[len-1]!='\\' && path[len-1]!=':') len--;
	strcpy(fname, path+len);
	return fname;
}
/// *******************************************************************************************
CString& MakePath( CString &path, LPCTSTR dir, LPCTSTR fname)
{
	if( dir ) 
	{
		path = dir;
		CorrectDir( path );
	}
	path = path + fname;
	return path;
}
/// *******************************************************************************************

ULONG StrToULong(LPCTSTR str, int base)	//<string, numericl base>
{
	char *s;
	return strtoul( str, &s, base);
}

/// *******************************************************************************************
char* ULongToStr(ULONG value, char *buffer, int base)
{
	switch(base)
	{
		case 8:
			sprintf(buffer,"0%o",value);
			break;
		case 16:
			sprintf(buffer,"0x%.8x",value);
			break;
		default:
			_ultoa( value, buffer, base);

	}
	return buffer; 
}

CString ULongToStr(ULONG value, int base)
{
	CString buffer;
	switch(base)
	{
		case 8:
			buffer.Format("0%o",value);
			break;
		case 16:
			buffer.Format("0x%.8x",value);
			break;
		default:
			buffer.Format("%u", value);

	}
	return buffer; 
}

/// *******************************************************************************************
CString UnixConvert(LPCTSTR str)
{
	CString buf(str);

//приведение к одному виду----------------------
	buf.Replace("\\","/");
	while(buf.Replace("//","/"));
//----------------------------------------------

	return buf;
}

/// *******************************************************************************************
BOOL TestFileType(LPCTSTR fName, const char *mask, CError *err)
{
	BOOL res = TRUE;
	CFile file;
	CFileException exc;
// test file for opening
	if( !file.Open( fName, CFile::modeRead, &exc ))
	{	
		err->SetError(ERR_FILE_OPEN, fName);
		res = FALSE;
	}
	else
	{
	// test file type mask
		int len = strlen(mask);
		char *buf = new char[len+1];
		memset(buf,0x00,len+1);
		file.Read(buf,len);
		if(memcmp(mask,buf,len))
		{	
			err->SetError(ERR_FILE_FORMAT, fName);
			res = FALSE;
		}

		delete [] buf;
		file.Abort();
	}
	return res;
}

/// *******************************************************************************************
BOOL IsFileExist(LPCTSTR fName)
{
	return ::GetFileAttributes(fName)!=DWORD(-1);
} 
/// ****************************************************************************
BOOL smartCreateDirectory(LPCTSTR dir, BOOL *bAlreadyExist)
{
	char* curPos;
	BOOL ok = TRUE;
	curPos = const_cast<char*>(strchr(dir, '\\'));
	if (!curPos) return FALSE;
	curPos++;
	while (curPos = const_cast<char*>(strchr(curPos, '\\')))  {
		*curPos = 0;
		ok = CreateDirectory(dir, NULL);
		*curPos = '\\';
		curPos++;
		if (!ok) {
			if (GetLastError() != ERROR_ALREADY_EXISTS) return FALSE;
		}
	}
	ok = CreateDirectory(dir, NULL);
	if (!ok) {
		if (GetLastError() != ERROR_ALREADY_EXISTS) return FALSE;
		if (bAlreadyExist) *bAlreadyExist = TRUE;
	}
	return TRUE;
}

/////////////////////////////////////////////////////////////////
CString GetPath(LPCTSTR str)
{
	CString path;
	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char ext[_MAX_EXT];
    _splitpath( str, drive, dir, fname, ext );
   
	path.Format("%s%s",drive,dir);

	return path;
}

/////////////////////////////////////////////////////////////////
CString GetName(LPCTSTR str,BOOL ext)
{
	CString name;
	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char extention[_MAX_EXT];
    _splitpath(str, drive, dir, fname, extention );
   
	if(ext)	name.Format("%s%s",fname,extention);
	else	name.Format("%s",fname);

	return name;
}

/////////////////////////////////////////////////////////////////
CString GetPathName(LPCTSTR str,BOOL ext)
{
	CString pathname;
	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char extention[_MAX_EXT];
    _splitpath(str, drive, dir, fname, extention );
   
	if(ext)	pathname.Format("%s%s%s%s",drive,dir,fname,extention);
	else	pathname.Format("%s%s%s",drive,dir,fname);

	return pathname;
}

/////////////////////////////////////////////////////////////////
CString GetExt(LPCTSTR str)
{
	CString ext;
	char drive[_MAX_DRIVE];
	char dir[_MAX_DIR];
	char fname[_MAX_FNAME];
	char extention[_MAX_EXT];
    _splitpath(str, drive, dir, fname, extention );
   
	ext = extention;
	return ext;
}

/////////////////////////////////////////////////////////////////
BOOL IsHex(const CString str)
{
	CString buf("0123456789abcdefABCDEF");
	int len = str.GetLength();
	if(len>2 && str[0]=='0'&&(str[1]=='X'||str[1]=='x'))
	{	
		for(int i=2;i<len;i++)
		{
			if(buf.Find(str[i])==-1) return FALSE;
		}
	}
	else return FALSE;

	return TRUE;
}

/////////////////////////////////////////////////////////////////
BOOL IsBin(const CString str)
{
	CString buf("01");
	int len = str.GetLength();
	for(int i=0;i<len;i++)
	{
		if(buf.Find(str[i])==-1) return FALSE;
	}
	return TRUE;
}

/////////////////////////////////////////////////////////////////
BOOL IsDec(const CString str)
{
	CString buf("0123456789");
	int len = str.GetLength();
	for(int i=0;i<len;i++)
	{
		if(buf.Find(str[i])==-1) return FALSE;
	}
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
UINT PtoF(const UINT adr)
{
	if((adr>=0)&&(adr<=0x7FFFFFFF)) return((adr + 0x40000000)&0xBFFFFFFF);
	if((adr>=0x80000000)&&(adr<=0x9FFFFFFF)) return((adr & 0x3FFFFFFF)&0xBFFFFFFF);
	if((adr>=0xA0000000)&&(adr<=0xBFFFFFFF)) return((adr & 0x1FFFFFFF)&0xBFFFFFFF);
	
	return(adr & 0xBFFFFFFF);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
BOOL GetBlockFromFile(LPCTSTR fName,ULONG begin,ULONG size,
					  BYTE *block, CError *err)
{
	BOOL res = TRUE;
	CFile file;
	CFileException exc;
	
// get block
	try
	{	if( !file.Open( fName, CFile::modeRead, &exc ) )
		{	err->SetError(ERR_FILE_OPEN, fName);
			throw err;	}	
	// test file
		if(file.GetLength()<=begin){ err->SetError(ERR_FILE_NODATA, fName); throw err; }
		file.Seek(begin,CFile::begin);
		file.Read(block,size);
	}
	catch (CError *e)
	{
		res = FALSE; e; //anti warning
	}
	catch (...)
	{
		err->SetError(ERR_FILE_READ, fName);
		res = FALSE;
	}

	return res;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
BOOL GetBlockFromFile(UINT hFile,LPCTSTR fName,ULONG begin,ULONG size,
					  BYTE *block, CError *err)
{
	BOOL res = TRUE;
	CFile file((HANDLE)hFile);
	if(file.GetFilePath()=="" && fName!=NULL) file.SetFilePath(fName);
	CFileException exc;

// get block
	try
	{	// test file
		if(file.GetLength()<=begin)
		{	err->SetError(ERR_FILE_NODATA, file.GetFilePath());
			throw err; }
		file.Seek(begin,CFile::begin);
		file.Read(block,size);
	}
	catch(CError *e)
	{
		res = FALSE; e; //anti warning
	}
	catch (...)
	{
		err->SetError(ERR_FILE_READ, file.GetFilePath());
		res = FALSE;
	}

	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL WriteBlockToFile(LPCTSTR fName,ULONG offset, ULONG size,
					  BYTE *block, CError *err)
{
	BOOL res = TRUE;
//-------------------------------------------------------------
	CFile file;
	CFileException exc;
	UINT flag;
// Does file exist?
	if(!IsFileExist(fName)) flag = CFile::modeCreate|CFile::modeWrite;
	else flag = CFile::modeWrite;
	
	if( !file.Open( fName, flag, &exc ) )
	{	
		err->SetError(ERR_FILE_OPEN, fName);
		return FALSE;
	}
//-------------------------------------------------------------
// write block to model file
// skip model header
	try
	{	
	// write block
		file.Seek(offset, CFile::begin);
		file.Write(block,size);		
	}
	catch (...)
	{
		err->SetError(ERR_FILE_WRITE, fName);
		res = FALSE;
	}
//-------------------------------------------------------------
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL WriteBlockToFile(UINT hFile,LPCTSTR fName,ULONG offset, ULONG size,
					  BYTE *block, CError *err)
{
	BOOL res = TRUE;
//-------------------------------------------------------------
	CFile file((HANDLE)hFile);
	if(file.GetFilePath()=="" && fName!=NULL) file.SetFilePath(fName);
	CFileException exc;
		
//-------------------------------------------------------------
// write block to model file
// skip model header
	try
	{// write block
		file.Seek(offset, CFile::begin);
		file.Write(block,size);		
	}
	catch (...)
	{
		err->SetError(ERR_FILE_WRITE, file.GetFilePath());
		res = FALSE;
	}
//-------------------------------------------------------------
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL WriteCharToFile(LPCTSTR fName,ULONGLONG offset, ULONGLONG size,
					  BYTE ch, CError *err)
{
	BOOL res = TRUE;
	//-------------------------------------------------------------
	CFile file;
	CFileException exc;
	UINT flag;
	// Does file exist?
	if(!IsFileExist(fName)) flag = CFile::modeCreate|CFile::modeWrite;
	else flag = CFile::modeWrite;
	
	if( !file.Open( fName, flag, &exc ) )
	{	
		err->SetError(ERR_FILE_OPEN, fName);
		return FALSE;
	}
	//-------------------------------------------------------------
	// write ch to file
	try
	{	file.Seek(offset, CFile::begin);
		for(ULONGLONG i=0; i< size; i++) file.Write(&ch,sizeof(BYTE));
	}
	catch (...)
	{
		err->SetError(ERR_FILE_WRITE, fName);
		res = FALSE;
	}
	//-------------------------------------------------------------
	file.Abort();
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL WriteCharToFile(UINT hFile,LPCTSTR fName,ULONGLONG offset, ULONGLONG size,
					  BYTE ch, CError *err)
{
	BOOL res = TRUE;
	//-------------------------------------------------------------
	CFile file((HANDLE)hFile);
	if(file.GetFilePath()=="" && fName!=NULL) file.SetFilePath(fName);
	
	//-------------------------------------------------------------
	// write ch to file
	try
	{	file.Seek(offset, CFile::begin);
		for(ULONGLONG i=0; i< size; i++) file.Write(&ch,sizeof(BYTE));
	}
	catch (...)
	{
		err->SetError(ERR_FILE_WRITE, file.GetFilePath());
		res = FALSE;
	}
	//-------------------------------------------------------------
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL WriteCharToFileTillEOF(LPCTSTR fName,ULONGLONG offset,
							BYTE ch, CError *err)
{
	BOOL res = TRUE;
	//-------------------------------------------------------------
	CFile file;
	CFileException exc;
	UINT flag;
	// Does file exist?
	if(!IsFileExist(fName)) flag = CFile::modeCreate|CFile::modeWrite;
	else flag = CFile::modeWrite;

	if( !file.Open( fName, flag, &exc ) )
	{	
		err->SetError(ERR_FILE_OPEN, fName);
		return FALSE;
	}
	//-------------------------------------------------------------
	// write ch to file
	try
	{	ULONGLONG len = file.GetLength();
		if(offset < len)
		{	ULONGLONG size = len - offset;
			file.Seek(offset, CFile::begin);
			for(ULONGLONG i=0; i< size; i++) file.Write(&ch,sizeof(BYTE));
		}
	}
	catch (...)
	{
		err->SetError(ERR_FILE_WRITE, fName);
		res = FALSE;
	}
	//-------------------------------------------------------------
	return res;
}

//////////////////////////////////////////////////////////////////////////////
BOOL WriteCharToFileTillEOF(UINT hFile,LPCTSTR fName,ULONGLONG offset,
							BYTE ch, CError *err)
{
	BOOL res = TRUE;
	CFile file((HANDLE)hFile);
	if(file.GetFilePath()=="" && fName!=NULL) file.SetFilePath(fName);
	
	//-------------------------------------------------------------
	// write ch to file
	try
	{	ULONGLONG len = file.GetLength();
		if(offset < len)
		{	ULONGLONG size = len - offset;
			file.Seek(offset, CFile::begin);
			for(ULONG i=0; i< size; i++) file.Write(&ch,sizeof(BYTE));
		}
	}
	catch (...)
	{
		err->SetError(ERR_FILE_WRITE, file.GetFilePath());
		res = FALSE;
	}
	//-------------------------------------------------------------
	return res;
}



//////////////////////////////////////////////////////////////////////////////
BOOL Intersection(ULONG base_b, ULONG base_e, ULONG b, ULONG e)
{
//	[ begin, end )
	if((base_b==base_e)||(b==e)) return FALSE;

//	base_e--; e--;	
	if( ((b>=base_b)&&(b<base_e)) ||
		((e>base_b)&&(e<=base_e)) ||
		((b<=base_b)&&(e>=base_e)) ) return TRUE;
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
BOOL IsOneOfArray(USHORT val, CArray<USHORT,USHORT> *val_list)
{
	// tries to find <val> element in array <val_list>
	if(val_list==NULL) return FALSE;
	int size = val_list->GetSize();
	for(int i=0; i<size; i++)
	{
		if(val==val_list->GetAt(i)) return TRUE;
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
void RemoveFromArray(USHORT val, CArray<USHORT,USHORT> *val_list)
{
	// removes <val> elements from array <val_list>
	if(val_list==NULL) return;
	for(int i=0; i<val_list->GetSize(); i++)
	{
		if(val==val_list->GetAt(i))	val_list->RemoveAt(i);
	}	
}

/////////////////////////////////////////////////////////////////////////////////////
BOOL ClearFile(LPCTSTR fName, CError *err)
{
	BOOL res = TRUE;
	CFile file;
	CFileException exc;
	//-------------------------------------------------------------
	// Clear file
	try
	{	
		if( !file.Open( fName, CFile::modeCreate|CFile::modeWrite, &exc ) )
		{	if(err!=NULL) err->SetError(ERR_FILE_OPEN, fName);
			return FALSE;	}
		
	}
	catch (...)
	{
		if(err!=NULL) err->SetError(ERR_FILE_WRITE, fName);
		res = FALSE;
	}
	//-------------------------------------------------------------
	file.Abort();
	return res;
}

/////////////////////////////////////////////////////////////////////////////////////
BOOL AppendFile(LPCTSTR dstfName, LPCTSTR srcfName, CError *err)
{
	BOOL res = TRUE;
	//-------------------------------------------------------------
	CFile dst_file;	CFile src_file;
	CFileException exc;
	//-------------------------------------------------------------
	try
	{	UINT flag;
		if(!IsFileExist(dstfName)) flag = CFile::modeCreate|CFile::modeWrite;
		else flag = CFile::modeWrite;
		
		if( !dst_file.Open( dstfName, flag, &exc ) ) throw 0;
		if( !src_file.Open( srcfName, CFile::modeRead, &exc ) ) throw 0;
		
		BYTE ch;
		dst_file.SeekToEnd();
		while( src_file.Read(&ch, sizeof(BYTE)) ) dst_file.Write(&ch,sizeof(BYTE));		
	}
	catch (...)
	{
		if(err!=NULL) err->SetError(ERR_FILE_WRITE, dstfName);
		res = FALSE;
	}
	//-------------------------------------------------------------
	dst_file.Abort();
	src_file.Abort();
	return res;
}

/////////////////////////////////////////////////////////////////////////////////////
CString& GetFirstWordFromString(CString str, const char sep,
								CString &word, CString &residue)
{	int pos,len;
// delete double separator
	CString d_sep; d_sep.Format("%c%c",sep,sep);
	pos = str.Find(d_sep);
	while( pos != -1)
	{	len = str.GetLength();
		str = str.Left(pos) + str.Right(len-pos-1);
		pos = str.Find(d_sep);
	}
// delete first and last separator
	len = str.GetLength(); if(len!=0 && str[0]==sep) str = str.Right(len-1);
	len = str.GetLength(); if(len!=0 && str[len-1]==sep) str = str.Left(len-1);

// get word
	pos = str.Find(sep);
	if(pos!=-1)
	{	word = str.Left(pos);
		residue = str.Right(str.GetLength()-(pos+1)); }
	else
	{	residue = "";
		word = str;	}
	

	return word;	
}

/////////////////////////////////////////////////////////////////////////////////////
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
