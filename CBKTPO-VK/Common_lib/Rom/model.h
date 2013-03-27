//////////////////////////////////////////////////////////////////////////////
// Model.h
#ifndef _MODEL_H_
#define _MODEL_H_

#include "segment.h"
#include "interval.h"
#include "settings.h"

//////////////////////////////////////////////////////////////////////////////
// Definitions
//////////////////////////////////////////////////////////////////////////////
// MODEL HEADER
//--------------------------
// mask
// AdrInRom
// interval count
// program count
// interval list
// program list
//--------------------------

//////////////////////////////////////////////////////////////////////////////
// CModel
class CModel
{
// Construction
public:
	enum
	{	modeEdit = 0x01,
		modeView = 0x02	};

	CModel(LogProc pLogProc, UINT mode);
	~CModel()
	{	
		if(m_mode==CModel::modeEdit)
		{
			m_fMagFile.Flush(); m_fMagFile.Abort();
			m_fModFile.Flush(); m_fModFile.Abort();
		}
		else m_fModFile.Abort();
	}

// Functions
	BOOL MessageToMag(LPCTSTR mess,BOOL writeTime = TRUE);
	void MessageOut(LPCTSTR pstrFormat, ...);


	BOOL ModelNew(LPCTSTR pFullName);	
	BOOL ModelOpen(LPCTSTR pFullName);
	BOOL ModelSave();
	BOOL ModelSaveAs(LPCTSTR pNewFullName);
	BOOL ModelClean();
	BOOL ModelForPrint(LPCTSTR pFullName);
	CString GetModelName(){ return m_name; }
	UINT GetModelMode(){ return m_mode; }
	UINT GetModelHandle(){ return UINT(m_fModFile.m_hFile); }

	BOOL IntervalAdd(CInterval *pint);
	BOOL IntervalDel(int index);
	BOOL IntervalEdit(int index, CInterval *pint);	//YOU MUST DELETE pint AFTER USE
	CInterval GetInterval(int index)
	{
		CInterval interval(m_intList.GetInterval(index));
		return interval;
	}
	UINT GetIntervalCount(){ return m_intList.m_count; }

	BOOL SegmentAdd(CProgram *pprog);
	BOOL SegmentAddRes();
	BOOL SegmentDown(int index);
	BOOL SegmentUp(int index);
	BOOL SegmentDel(int index);
	BOOL SegmentEdit(int index, CProgram *pprog);	//YOU MUST DELETE pprog AFTER USE
	BOOL SegmentChange(int index, CProgram *pprog);	//YOU MUST DELETE pprog AFTER USE
	BOOL SegmentListRefresh(CPtrList *refPrList);	//YOU MUST DELETE refPrList AFTER USE
	CProgram GetSegment(int index)
	{
		CProgram prog(m_progList.GetSegment(index));
		return prog;
	}
	ULONG GetSegmentAdr(int index)
	{
		CProgram seg = GetSegment(index);
		return seg.m_opseg.m_flash;
	}
	ULONG GetSegmentSize(int index)
	{
		CProgram seg = GetSegment(index);
		return seg.GetTextDataSize();
	}
	ULONG GetTopSegSize()
	{
		return ((GetSegmentCount()+1)*sizeof(OPSEG));
	}

	UINT GetSegmentCount(){ return m_progList.m_count; }
	ULONG GetSegmentCodes(int index, BYTE* &pBlock);	//return value - number of read bytes 
	
	ULONG GetTopSegCodes(BYTE* &block);				//return value - number of read bytes 
	ULONG GetTopSegAdr(){ return GetSettings().AdrTsInRom; }
	
	BOOL SettingsEdit(CSettings *pset);				//YOU MUST DELETE pset AFTER USE
	CSettings GetSettings(){ return m_set; }
	
	void SetModified(){ m_modified = TRUE; }
	BOOL IsModified(){ return m_modified; }
	
protected:
	BOOL CheckTopSeg(CString &mess);	
	BOOL SegmentWriteToMod(CProgram *prog);
	BOOL SegmentMoveInMod(CProgram *old_prog, ULONG new_flash);

	CIntList	m_intList;		//list of intervals	[ begin, end )
	CProgList	m_progList;		//list of programs
	CSettings	m_set;			//settings

	CFile		m_fModFile;		//model file
	CStdioFile	m_fMagFile;		//magazine file
	
	CString		m_name;			//full name of model	
	UINT		m_mode;			//mode: View or Edit
		
	BOOL		m_modified;		//model modification

	//CWnd*		m_pOutWnd;
	LogProc		m_LogProc;

};


#endif