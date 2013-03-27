// RomTypeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "RomTypeDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CRomTypeDlg dialog


CRomTypeDlg::CRomTypeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRomTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRomTypeDlg)
	m_sRomInfo = _T("");
	//}}AFX_DATA_INIT

	m_iSel = -1; m_pRomInfoList = NULL;
}

CRomTypeDlg::CRomTypeDlg(CPtrList *pRomInfoList, int lastIndex, CWnd* pParent /*=NULL*/)
	: CDialog(CRomTypeDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CRomTypeDlg)
	m_sRomInfo = _T("");
	//}}AFX_DATA_INIT

	m_iSel = -1; m_pRomInfoList = NULL;

	if(pRomInfoList!=NULL && lastIndex < pRomInfoList->GetCount())
	{
		m_iSel = lastIndex;
		m_pRomInfoList = pRomInfoList;
	}
}


void CRomTypeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CRomTypeDlg)
	DDX_Control(pDX, IDC_CROM_TYPE, m_cRomType);
	DDX_Text(pDX, IDC_EROM_INFO, m_sRomInfo);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CRomTypeDlg, CDialog)
	//{{AFX_MSG_MAP(CRomTypeDlg)
	ON_CBN_SELCHANGE(IDC_CROM_TYPE, OnSelChangeRomType)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CRomTypeDlg message handlers

void CRomTypeDlg::OnSelChangeRomType() 
{
	if(m_pRomInfoList==NULL) return;

	int nSel = m_cRomType.GetCurSel();
	if(nSel!=-1)
	{
		POSITION pos = m_pRomInfoList->FindIndex(nSel);
		CRomInfo* pRomInfo = (CRomInfo*)m_pRomInfoList->GetAt(pos);
		m_sRomInfo = pRomInfo->m_Info;

		UpdateData(FALSE);	
	}	
}

//////////////////////////////////////////////////////////////////
BOOL CRomTypeDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	if(m_pRomInfoList==NULL) return TRUE;

// show temp program list
	POSITION pos = m_pRomInfoList->GetHeadPosition();
	while(pos!=NULL)
	{
		CRomInfo* pRomInfo = (CRomInfo*)m_pRomInfoList->GetNext(pos);
		if(pRomInfo!=NULL) 	m_cRomType.AddString(pRomInfo->m_Name);
	}

	m_cRomType.SetCurSel(m_iSel); OnSelChangeRomType();
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

//////////////////////////////////////////////////////////////////
void CRomTypeDlg::OnOK() 
{
	m_iSel = m_cRomType.GetCurSel();
	CDialog::OnOK();
}
