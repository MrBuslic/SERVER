#if !defined(AFX_ROMTYPEDLG_H__B869A8B1_25DE_11D6_B9EA_000021DDD5BF__INCLUDED_)
#define AFX_ROMTYPEDLG_H__B869A8B1_25DE_11D6_B9EA_000021DDD5BF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// RomTypeDlg.h : header file
//

#include "resource.h"

/////////////////////////////////////////////////////////////////////////////
// CRomInfo class

class CRomInfo
{
// construction
public:
	CRomInfo(LPCTSTR name, LPCTSTR info)
	{
		ZeroMemory(m_Name,64); ZeroMemory(m_Info,256);
		strcpy(m_Name, name); strcpy(m_Info, info);

	}
	~CRomInfo(){}

// functions
public:

// members
public:
	char m_Name[64];
	char m_Info[256];

};


/////////////////////////////////////////////////////////////////////////////
// CRomTypeDlg dialog

class CRomTypeDlg : public CDialog
{
// Construction
public:
	CRomTypeDlg(CWnd* pParent = NULL);   // standard constructor
	CRomTypeDlg(CPtrList *pRomInfoList, int lastIndex = -1, CWnd* pParent = NULL);
	
	int GetSelectedIndex(){ return m_iSel; }

protected:
// Dialog Data
	//{{AFX_DATA(CRomTypeDlg)
	enum { IDD = IDD_ROM_TYPE_DIALOG };
	CComboBox	m_cRomType;
	CString	m_sRomInfo;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRomTypeDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int m_iSel;
	CPtrList *m_pRomInfoList;

	// Generated message map functions
	//{{AFX_MSG(CRomTypeDlg)
	afx_msg void OnSelChangeRomType();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ROMTYPEDLG_H__B869A8B1_25DE_11D6_B9EA_000021DDD5BF__INCLUDED_)
