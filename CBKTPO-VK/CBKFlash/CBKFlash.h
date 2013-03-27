// CBKFlash.h: главный файл заголовка для DLL CBKFlash
//

#pragma once

#ifndef __AFXWIN_H__
	#error "включить stdafx.h до включения этого файла в PCH"
#endif

#include "resource.h"		// основные символы


// CCBKFlashApp
// Про реализацию данного класса см. CBKFlash.cpp
//

class CCBKFlashApp : public CWinApp
{
public:
	CCBKFlashApp();

// Переопределение
public:
	virtual BOOL InitInstance();

	DECLARE_MESSAGE_MAP()
};
