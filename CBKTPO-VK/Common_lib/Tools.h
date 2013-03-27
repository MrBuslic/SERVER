///////////////////////////////////////////////////////////////////////////////////////////////
// Tools.h

#ifndef _TOOLS_H_
#define _TOOLS_H_

#include <afxtempl.h>

///////////////////////////////////////////////////////////////////////////////////////////////
ULONG StrToULong(LPCTSTR str, int base);
char* ULongToStr(ULONG value, char *buffer, int base);
CString ULongToStr(ULONG value, int base);

//------------------------------------------------------------------------------------
CString AddExt(CString &fname, const char *ext);
char* ExtractFileName(const char * path, char* fname);
CString &MakePath( CString &path, LPCTSTR dir, LPCTSTR fname);
CString &CorrectDir(CString &dir);  // with ending '\'
CString &UnCorrectDir(CString &dir);  // without ending '\'
CString GetPath(LPCTSTR str);
CString GetName(LPCTSTR str, BOOL ext);
CString GetPathName(LPCTSTR str,BOOL ext);
CString GetExt(LPCTSTR str);
CString UnixConvert(LPCTSTR str);
//------------------------------------------------------------------------------------
BOOL IsHex(const CString str);
BOOL IsBin(const CString str);
BOOL IsDec(const CString str);
UINT PtoF(const UINT adr);
//------------------------------------------------------------------------------------
BOOL GetBlockFromFile(LPCTSTR fName,ULONG begin,ULONG size,
					  BYTE *block, CError *err);
BOOL GetBlockFromFile(UINT hFile,LPCTSTR fName,ULONG begin,ULONG size,
					  BYTE *block, CError *err);
BOOL WriteBlockToFile(LPCTSTR fName,ULONG offset, ULONG size,
					  BYTE *block, CError *err);
BOOL WriteBlockToFile(UINT hFile,LPCTSTR fName,ULONG offset, ULONG size,
					  BYTE *block, CError *err);
BOOL WriteCharToFile(LPCTSTR fName,ULONGLONG offset, ULONGLONG size,
					  BYTE ch, CError *err);
BOOL WriteCharToFile(UINT hFile,LPCTSTR fName,ULONGLONG offset, ULONGLONG size,
					  BYTE ch, CError *err);
BOOL WriteCharToFileTillEOF(LPCTSTR fName,ULONGLONG offset,
							BYTE ch, CError *err);
BOOL WriteCharToFileTillEOF(UINT hFile,LPCTSTR fName,ULONGLONG offset,
							BYTE ch, CError *err);

//------------------------------------------------------------------------------------
BOOL Intersection(ULONG base_b, ULONG base_e, ULONG b, ULONG e); //TRUE - пересекаются
//------------------------------------------------------------------------------------
BOOL IsOneOfArray(USHORT val, CArray<USHORT,USHORT> *val_list);
void RemoveFromArray(USHORT val, CArray<USHORT,USHORT> *val_list);
//------------------------------------------------------------------------------------
BOOL smartCreateDirectory(LPCTSTR dir, BOOL *bAlreadyExist);
BOOL TestFileType(LPCTSTR fName, const char *mask, CError *err);
BOOL IsFileExist(LPCTSTR fName);
BOOL ClearFile(LPCTSTR fName, CError *err = NULL);
BOOL AppendFile(LPCTSTR dstfName, LPCTSTR srcfName, CError *err = NULL);

CString& GetFirstWordFromString(CString str, const char separator,
								CString &word, CString &residue);

//------------------------------------------------------------------------------------
CString GetSystemMessage(DWORD dwError);

//------------------------------------------------------------------------------------

#endif