///////////////////////////////////////////////////////////////////////////////////////////////
// Tools.cpp
#include <afxwin.h>
#include <afxmt.h>

#include <stdio.h>
#include <string.h>

#include "tools.h"
#include "Shlwapi.h"
#include <math.h>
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
CString	GetRelativePath(LPCTSTR fromPath, LPCTSTR toPath)
{
  CString resStr(toPath);

  if(PathGetDriveNumber(fromPath)==PathGetDriveNumber(toPath))
  {
    // change path of file to relative
    char relPath[MAX_PATH] = "";
    PathRelativePathTo(	relPath, fromPath,
      FILE_ATTRIBUTE_DIRECTORY,
      toPath,
      FILE_ATTRIBUTE_NORMAL);
    resStr = relPath;

    // delete first '\' or '/'
    if(resStr.Find("\\")==0 || resStr.Find("/")==0) resStr.Delete(0);// delete first '\'
  }

  return resStr;
}

/// *******************************************************************************************
CString	GetAbsolutePath(LPCTSTR lpszDir, LPCTSTR lpszFile)
{
  CString resStr(lpszFile);

  // Function concatinates lpszDir and relative path lpszFile
  if(PathIsRelative(lpszFile))
  {
    char absPath[MAX_PATH] = "";
    PathCombine(absPath,lpszDir,lpszFile);
    resStr = absPath;
  }

  return resStr;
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
ULONG StrToULong(LPCTSTR str, int base)	//<string, numerical base>
{
  if(!str) return 0;
  char* s;
  return strtoul( str, &s, base);
}

/// *******************************************************************************************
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
BOOL StrTok(LPCTSTR string, CString& token,
  char delimiter, int& startIndex)
{
  CString s(string);
  int sLen = s.GetLength();
  if(startIndex>=sLen) return FALSE;

  int pos = s.Find(delimiter, startIndex);
  if(pos!=-1)
  {	if(pos==startIndex) return StrTok(string,token,delimiter,++startIndex);
  token = s.Mid(startIndex,pos-startIndex);
  startIndex = pos+1;		
  }else
  {	
    token=s.Mid(startIndex);
    startIndex = sLen;		
  }

  return TRUE;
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
BOOL IsFileExist(LPCTSTR fName)
{
  return ::GetFileAttributes(fName)!=DWORD(-1);
}

/// ****************************************************************************
BOOL FileCreate(LPCTSTR fullName)
{
  try
  {	
    CFile pf(fullName, CFile::modeCreate|CFile::modeNoTruncate);
  }
  catch(CFileException* e)
  {
    e->ReportError();
    return FALSE;
  }

  return TRUE;
}

/// ****************************************************************************
BOOL smartCreateDirectory(LPCTSTR dir, BOOL *bAlreadyExist)
{
  char* curPos;
  BOOL ok = TRUE;
  curPos = strchr((char*)dir, '\\');
  if (!curPos) return FALSE;
  curPos++;
  while (curPos = strchr(curPos, '\\'))  {
    *curPos = 0;
    ok = CreateDirectory(dir, NULL);
    *curPos = '\\';
    curPos++;
    if (!ok) {
      if (GetLastError() != ERROR_ALREADY_EXISTS) return FALSE;
    }
  }
  ok = CreateDirectory(dir, NULL); DWORD e = GetLastError();
  if (!ok) {
    if (e != ERROR_ALREADY_EXISTS && e != ERROR_ACCESS_DENIED) return FALSE;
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
BOOL IsHex(LPCTSTR pstr)
{
  CString str(pstr);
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
BOOL IsBin(LPCTSTR pstr)
{
  CString str(pstr);
  CString buf("01");
  int len = str.GetLength();
  for(int i=0;i<len;i++)
  {
    if(buf.Find(str[i])==-1) return FALSE;
  }
  return TRUE;
}

/////////////////////////////////////////////////////////////////
BOOL IsDec(LPCTSTR pstr)
{
  CString str(pstr);
  CString buf("0123456789");
  int len = str.GetLength();
  for(int i=0;i<len;i++)
  {
    if(buf.Find(str[i])==-1) return FALSE;
  }
  return TRUE;
}

/////////////////////////////////////////////////////////////////
BOOL IsOct(LPCTSTR pstr)
{
  CString str(pstr);
  CString buf("01234567");
  int len = str.GetLength();

  if(len>=1 && str[0]!='0') return FALSE;
  for(int i=1;i<len;i++)
  {
    if(buf.Find(str[i])==-1) return FALSE;
  }

  return TRUE;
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
/////////////////////////////////////////////////////////////////////////////////////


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

/////////////////////////////////////////////////////////////////////////////////////
int PatMat(char *raw,char *pat)
{  int  i, slraw;

if ((*pat == '\0') && (*raw == '\0'))    /* если конец строки и шаблона,   */
  return( 1 ) ;                          /* возвращаем 1                   */
if (*pat == '\0')                        /* если конец шаблона             */
  return( 0 ) ;                          /* возвращаем 0                   */
if (*pat == '*')                         /* если текущий символ - '*'      */
{ if (*(pat+1) == '\0')                 /* если после этого конец шаблона */
return( 1 ) ;                      /* то возвращаем 1                */
for(i=0,slraw=strlen(raw);i<=slraw;i++)/* обрабатываем оставшуюся часть */
  if ((*(raw+i) == *(pat+1)) ||       /*      строки и шаблона          */
    (*(pat+1) == '?'))
    if (PatMat(raw+i+1,pat+2) == 1)  /* Если строка соответствует шаблону*/
      return( 1 ) ;                 /*     возвращаем 1               */
}
else
{ if (*raw == '\0')                     /* Если конец строки              */
return( 0 ) ;                      /*    возвращаем 0                */
if ((*pat == '?') || (*pat == *raw))  /* Если символы совпадают         */
  if (PatMat(raw+1,pat+1) == 1)       /* сравниваем оставшиеся части    */
    return( 1 ) ;
}  
return( 0 ) ;                            /*  возвращаем 0                  */
}

/////////////////////////////////////////////////////////////////////////////
int CheckBit(BYTE Param,BYTE BitNum)
{
  //BitNum = (BYTE)pow(2 ,BitNum);
  //if((Param & BitNum)==BitNum) return 1;
  //else return 0;
  return ((Param & (1 << BitNum)) != 0);
}

void ConvertCodeSystem(CString &str, int type)
{
  CString s1=str;

  if(type==_ANSI_)
  {	s1.OemToAnsi(); s1.AnsiToOem();
  if(s1==str) str.OemToAnsi();
  }
  else if(type==_OEM_)
  {	s1.AnsiToOem(); s1.OemToAnsi();
  if(s1==str) str.AnsiToOem();
  }
}

CString Env2Str(LPCTSTR s)
{
  // 	Подстановка в строку значений переменных среды
  // 	заданных $(var)

  CString res(s);
  CString par(s);
  CString envname;
  CString envval;

  int p1 = par.Find("$(",0);
  while(p1!=-1 && p1<(par.GetLength()-2))
  {
    int p2 = par.Find(")",p1+2);
    if(p2!=-1) envname = par.Mid(p1+2,p2-p1-2);
    if(!envname.IsEmpty())
    {	envval = getenv(envname);
    if(!envval.IsEmpty())
    {	res = (par.Left(p1) + envval + par.Mid(p2+1));
    par = res;
    p1 = par.Find("$(",0);
    }
    }		
  }


  return res;
}

/////////////////////////////////////////////////////////////////////////////
unsigned short _csum (	unsigned char ch,
  unsigned short &sum			/* исходная контрольная сумма*/	)
{
  unsigned short sum1,sum2,byte,cary1,cary2;

  sum   = (sum<<1) | ((sum>>15)&1);           /* 1) */
  byte = ch;
  sum1  = sum+(int)byte;                      /* 2) */
  cary1 = (unsigned short)(sum1<sum ? 1 : 0);
  sum2  = sum1+cary1;                         /* 3) */
  cary2 = (unsigned short)(sum2<sum1 ? 1 : 0);
  sum   = sum2+cary2;                         /* 4) */

  return sum;
}

