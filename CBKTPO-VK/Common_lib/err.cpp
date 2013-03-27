//////////////////////////////////////////////////////////////////////////////////////////
// error.cpp
//////////////////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
//#include "ErrorDlg.h"
#include "err.h"

//////////////////////////////////////////////////////////////////////////////////////////
CError::CError(CWnd* pParentWnd)
{
	m_pParent = pParentWnd;
	m_Code = ERR;
	m_Mess = "None"; //IdToMess(ERR);
}

CError::CError(UINT ID, LPCTSTR pInfo, CWnd* pParentWnd)
{
	m_pParent = pParentWnd;
	m_Code = ID;
	m_Mess.Format(" %s\n %s",IdToMess(ID),pInfo);
}

CError::CError(LPCTSTR pMess, LPCTSTR pInfo, CWnd* pParentWnd)
{
	m_pParent = pParentWnd;
	m_Code = ERR;
	m_Mess.Format(" %s\n %s",pMess,pInfo);
}

//////////////////////////////////////////////////////////////////////////////////////////
void CError::SetError(UINT ID,LPCTSTR pInfo)
{
	m_Code = ID;
	m_Mess.Format(" %s\n %s",IdToMess(ID),pInfo);
}

void CError::SetError(LPCTSTR pMess, LPCTSTR pInfo)
{
	m_Code = ERR;
	m_Mess.Format(" %s\n %s",pMess,pInfo);
}

//////////////////////////////////////////////////////////////////////////////////////////
const
CString CError::IdToMess(UINT MESS_ID)
{	
	CString str;
	str.Format("Ошибка %i", MESS_ID);
	//if(!str.LoadString(MESS_ID)) str = "Ошибка";
	return str;
}

BOOL CError::ToFile(LPCTSTR fName, LPCTSTR s, BOOL writeTime)
{
	CString str(s);

	if(str.IsEmpty()) return TRUE;
	str.Replace("\r\n","\n");

	BOOL res = TRUE;
	CError err;
	UINT flag;
	CStdioFile file;
	
	flag = CFile::modeCreate|CFile::modeWrite;
	
	try
	{
		if(!file.Open(fName,flag,NULL)){ err.SetError(ERR_FILE_OPEN, fName); throw err; }
		file.SeekToEnd(); file.WriteString("\n");

		if(writeTime)
		{	
			CTime t = CTime::GetCurrentTime();
			file.WriteString(t.Format("\n%d.%m.%Y ( %H:%M )\n"));
		}
		file.WriteString(str);
		file.Abort();
	}
	catch (CError &err)
	{
		err.Out();
		res = FALSE;
	}
	catch (...)
	{
		err.SetError(ERR_FILE_WRITE, fName);
		err.Out();
		res = FALSE;
	}
	
	return res;
}

void CError::Out()
{	
//	AFX_MANAGE_STATE(AfxGetStaticModuleState());
	//TODO: codeme
	/*CErrorDlg dlg(m_Mess,m_pParent);
	if(dlg.DoModal()==IDC_SAVEMESS)
	{
		ToFile(dlg.fName, dlg.m_sMess,FALSE);
	}*/
}


