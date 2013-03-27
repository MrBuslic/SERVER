// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__024CD6B7_16DE_11D6_B9C9_000021DDD5BF__INCLUDED_)
#define AFX_STDAFX_H__024CD6B7_16DE_11D6_B9C9_000021DDD5BF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#undef UNICODE
#undef _UNICODE

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxole.h>         // MFC OLE classes
#include <afxodlgs.h>       // MFC OLE dialog classes
#include <afxdisp.h>        // MFC Automation classes
#endif // _AFX_NO_OLE_SUPPORT


#ifndef _AFX_NO_DB_SUPPORT
#include <afxdb.h>			// MFC ODBC database classes
#endif // _AFX_NO_DB_SUPPORT

#ifndef _AFX_NO_DAO_SUPPORT
#include <afxdao.h>			// MFC DAO database classes
#endif // _AFX_NO_DAO_SUPPORT

#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT


#include <boost/format.hpp>
#include <boost/lexical_cast.hpp>

#pragma warning(disable: 4996)

#define _PKO_FAST 1

#ifdef _DEBUG
#define START_TIME(x) LARGE_INTEGER t_A##x,t_B##x,t_C##x; double t_d##x;QueryPerformanceFrequency(&t_C##x); QueryPerformanceCounter(&t_A##x);
#define END_TIME(x) QueryPerformanceCounter(&t_B##x);t_d##x = (double)(t_B##x.QuadPart - t_A##x.QuadPart);t_d##x /= t_C##x.QuadPart;
#else
#define START_TIME(x)
#define END_TIME(x)
#endif

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__024CD6B7_16DE_11D6_B9C9_000021DDD5BF__INCLUDED_)
