///////////////////////////////////////////////////////////////////////////////////////////////
// Tools.h

#ifndef _TOOLS_H_
#define _TOOLS_H_

#include <afxwin.h>
#include <afxmt.h>
#include <afxtempl.h>

#define countof(array)	(sizeof(array)/sizeof((array)[0]))

///////////////////////////////////////////////////////////////////////////////////////////////
ULONG		StrToULong(LPCTSTR str, int base);
CString		ULongToStr(ULONG value, int base);
BOOL		StrTok(	LPCTSTR string, CString& token,
					char delimiter, int& startIndex);

//------------------------------------------------------------------------------------
CString		AddExt(CString &fname, const char *ext);
char*		ExtractFileName(const char * path, char* fname);
CString&	MakePath( CString &path, LPCTSTR dir, LPCTSTR fname);
CString&	CorrectDir(CString &dir);  // with ending '\'
CString&	UnCorrectDir(CString &dir);  // without ending '\'
CString		GetPath(LPCTSTR str);
CString		GetName(LPCTSTR str, BOOL ext);
CString		GetPathName(LPCTSTR str,BOOL ext);
CString		GetExt(LPCTSTR str);
CString		UnixConvert(LPCTSTR str);
CString		GetRelativePath(LPCTSTR fromPath, LPCTSTR toPath);
CString		GetAbsolutePath(LPCTSTR lpszDir, LPCTSTR lpszFile);

//------------------------------------------------------------------------------------
BOOL		IsHex(LPCTSTR pstr);
BOOL		IsOct(LPCTSTR pstr);
BOOL		IsBin(LPCTSTR pstr);
BOOL		IsDec(LPCTSTR pstr);
//------------------------------------------------------------------------------------
BOOL		IsOneOfArray(USHORT val, CArray<USHORT,USHORT> *val_list);
void		RemoveFromArray(USHORT val, CArray<USHORT,USHORT> *val_list);
//------------------------------------------------------------------------------------
BOOL		smartCreateDirectory(LPCTSTR dir, BOOL *bAlreadyExist);
BOOL		IsFileExist(LPCTSTR fName);
BOOL		FileCreate(LPCTSTR fName);

//------------------------------------------------------------------------------------
CString		GetSystemMessage(DWORD dwError);

//------------------------------------------------------------------------------------
int			PatMat(char *raw,char *pat);
int			CheckBit(BYTE Param,BYTE BitNum);

//Определение битов, изменивших значение
//((m^b))=биты

//Определение битов, изменивших значение с 0 на 1
//((m^b)&(~m))=биты
//Определение битов, изменивших значение с 1 на 0
//((m^b)&(m))=биты

//m - старое значение
//b - новое значение

#define _B01(m,b,msk) ( (m^b)&(~m)&msk )	//0->1
#define _B10(m,b,msk) ( (m^b)&(m)&msk  )	//1->0

#define _BCH(m,b,msk) ( (m^b)&msk )			//1->0 || 0->1 

#define _ANSI_	0
#define _OEM_	1
void ConvertCodeSystem(CString &str, int type=_ANSI_);
CString Env2Str(LPCTSTR s);


unsigned short _csum (unsigned char ch,unsigned short &sum);

#endif