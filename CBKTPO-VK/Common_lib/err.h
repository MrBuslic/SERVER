//////////////////////////////////////////////////////////////////////////////////////////
// err.h
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef _ERROR_H_
#define _ERROR_H_

#include <afxwin.h>

//////////////////////////////////////////////////////////////////////////////////////////
class CError
{
public:
	CError(CWnd* pParentWnd = NULL);
	CError(UINT ID, LPCTSTR pInfo = NULL, CWnd* pParentWnd = NULL);
	CError(LPCTSTR pMess, LPCTSTR pInfo = NULL, CWnd* pParentWnd = NULL);
	
	void SetError(UINT ID,LPCTSTR pInfo = NULL);
	void SetError(LPCTSTR pMess, LPCTSTR pInfo = NULL);
	void Out();

	UINT	GetErrCode(){ return m_Code; }
	CString GetErrStr(){ return m_Mess; }


protected:
	const CString IdToMess(UINT ID);
	BOOL ToFile(LPCTSTR fName, LPCTSTR str, BOOL writeTime);
	
	UINT	m_Code;
	CString m_Mess;
	CWnd*	m_pParent;

};

#endif