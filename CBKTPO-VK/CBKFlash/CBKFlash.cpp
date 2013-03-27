// CBKFlash.cpp: определяет процедуры инициализации для DLL.
//

#include "stdafx.h"
#include "CBKFlash.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCBKFlashApp

BEGIN_MESSAGE_MAP(CCBKFlashApp, CWinApp)
END_MESSAGE_MAP()

// создание CCBKFlashApp

CCBKFlashApp::CCBKFlashApp()
{
	// TODO: добавьте код создания,
	// Размещает весь важный код инициализации в InitInstance

 
	//MessageBox(0, "Starting...", "!!!", MB_OK);
	/*char buf[512];
	CString fullName;
	::MakePath(fullName,::GetPath(m_pszHelpFilePath),m_pszExeName);
	::AddExt(fullName,"ini");
//PKO
	if(GetPrivateProfileString("PKO", "ComName","",buf,512,fullName)!=0) ComName = buf;
//ROM
	if(GetPrivateProfileString("PKO", "RomDllName","",buf,512,fullName)!=0) RomDllName = buf;
	*/
	
}


// Единственный объект CCBKFlashApp

CCBKFlashApp theApp;


// инициализация CCBKFlashApp

BOOL CCBKFlashApp::InitInstance()
{
	CWinApp::InitInstance();
	return TRUE;
}
