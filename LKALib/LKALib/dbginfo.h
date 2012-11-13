////////////////////////////////////////////////////////////////////////////
// dbginfo.h
/////////////////////////////////////////////////////////////////////////////
#ifndef _DBGINFO_H_
#define _DBGINFO_H_

#include <afxwin.h>
#include <afxtempl.h>



const char OBJ_EXT[] = ".r32";
extern UINT16	START_ADDR;

typedef struct DBG_N2A_TYPE // Name to Address
{	char	n[256];
	UINT32	a;
}DBG_N2A;

typedef struct DBG_L2A_TYPE // Line to Address
{	UINT32	l;
	UINT32	a;
}DBG_L2A;

typedef struct DBG_A2B_TYPE // Address to Byte
{	UINT32	a;
	UINT8	b;
	DWORD	p;	// position in file
	DBG_A2B_TYPE(){a=0; b=0; p=0;}
	DBG_A2B_TYPE(UINT32 addr, UINT8 byte, DWORD pos)
	{ b = byte; a = addr; p = pos; }
}DBG_A2B;


/////////////////////////////////////////////////////////////////////////////
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/////////////////////////////////////////////////////////////////////////////
// class of debug information for exe file
class CEDI
{
public:
// class of debug information for source file
// ++++++++++++++++++++++++++++++++++++++++++
	class CFDI
	{
	public:
		enum
		{	typeC = 0x00,
			typeS = 0x01	};
	
		CFDI(){ type = typeS; memset(name,0,256); lastAddr = 0; }
		~CFDI()
		{
			while(!n2aLst.IsEmpty())
			{	DBG_N2A *pNode = (DBG_N2A*)n2aLst.RemoveHead();
				if(pNode!=NULL) delete pNode;	}
			while(!l2aLst.IsEmpty())
			{	DBG_L2A *pNode = (DBG_L2A*)l2aLst.RemoveHead();
				if(pNode!=NULL) delete pNode;	}

			a2bLst.RemoveAll();
		}
	// Functions
		int		fdiLoad(LPCTSTR lpName);
		BOOL	fdiAddr2Name(UINT32 _addr, CString& _name);	
		BOOL	fdiName2Addr(LPCTSTR _name, UINT32& _addr);
		BOOL	fdiLine2Addr(UINT32 _line, UINT32& _addr);
		BOOL	fdiAddr2Line(UINT32 _addr, UINT32& _line);
		BOOL	fdiAddr2LineExt(UINT32 _addr, UINT32& _line);

	// Members
	public:
		char			name[256];
		BYTE			type;

		CPtrList		n2aLst;		//name to address list		
		CPtrList		l2aLst;		//line to address list

		CArray<DBG_A2B,DBG_A2B&>	a2bLst;
		UINT32			lastAddr;

	private:

	};
// ++++++++++++++++++++++++++++++++++++++++++

// CEDI Construction
public:
	CEDI()
	{	
		endAddr = 0;
		startAddr = START_ADDR;
	}
	~CEDI()
	{
		_clean();
	}

// Functions
public:
	void	ediClean()
	{
		_clean();
	}


	int		ediLoad(LPCTSTR fName, BOOL loadCodes,CStringList* pSrhDirLst=NULL);
	BOOL	ediName2Addr(LPCTSTR _name, UINT32& _addr, CString& _fname);
	BOOL	ediLine2Addr(UINT32 _line, UINT32& _addr, CString& _fname);

	BOOL	ediAddr2Name(UINT32 _addr, CString& _name, CString& _fname);
	
	BOOL	ediAddr2Line(UINT32 _addr, UINT32& _line, CString& _fname);
	BOOL	ediAddr2LineExt(	UINT32 _addr, UINT32& _line, CString& _fname);
	

	CPtrList*	ediGetFdiLst(){	return &fdiLst;	}
	void		ediReleaseFdiLst(){	}

private:
	void	_clean()
	{
		while(!fdiLst.IsEmpty())	
		{	CFDI *pNode = (CFDI*)fdiLst.RemoveHead();
			if(pNode!=NULL) delete pNode;	}
	}

// Members
public:
	CString		name;
	UINT32		endAddr;		//end address of program
	UINT32		startAddr;		//start address of program

private:
	CPtrList	fdiLst;


};

/////////////////////////////////////////////////////////////////////////////
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/////////////////////////////////////////////////////////////////////////////
// Debug information
class CDbgInfo : protected CPtrList
{	
public:

	CDbgInfo()
	{

	}
	~CDbgInfo()
	{
		_clean();
		n2aIniLst.RemoveAll();
	}

// Functions
public:	
	void	diAdd(CEDI* pedi)
	{
		if(pedi) AddHead(pedi);
	}
	int		diKill(LPCTSTR fName);
	int		diLoad(LPCTSTR fName, BOOL loadCodes,CEDI** p);
	BOOL	diIsEOP(UINT32 eAddr);
	BOOL	diTakeAddr(LPCTSTR lpStr, UINT32& sa);	
	BOOL	diName2Addr(LPCTSTR _name, UINT32& _addr,
						CString& _fname, CString& _ename,
						BOOL onlyINI = FALSE)
	{
		BOOL res = _n2a(_name,_addr,_fname,_ename,onlyINI);
		return res;
	}

	BOOL	diLine2Addr(UINT32 _line, UINT32& _addr,
						CString& _fname, CString& _ename)
	{
		BOOL res = _l2a(_line,_addr,_fname,_ename);
		return res;
	}

	BOOL	diAddr2Name(UINT32 _addr, CString& _name,
						CString& _fname, CString& _ename,
						BOOL onlyINI = FALSE)
	{
		BOOL res = _a2n(_addr,_name,_fname,_ename,onlyINI);
		return res;	
	}

	BOOL	diAddr2Line(	UINT32 _addr, UINT32& _line,
						CString& _fname, CString& _ename )
	{/*Точно в соответствии с a32*/	
		BOOL res = _a2l(_addr,_line,_fname,_ename);
		return res;		
	}

	BOOL	diAddr2LineExt(	UINT32 _addr, UINT32& _line,
							CString& _fname, CString& _ename )
	{/*Диапазон адресов на одну строку*/	
		BOOL res = _a2l_ext(_addr,_line,_fname,_ename);
		return res;	
	}

protected:
	BOOL	_n2a(	LPCTSTR _name, UINT32& _addr,
					CString& _fname, CString& _ename,
					BOOL onlyINI = FALSE)const;
	BOOL	_l2a(	UINT32 _line, UINT32& _addr,
					CString& _fname, CString& _ename)const;
	BOOL	_a2n(	UINT32 _addr, CString& _name,
					CString& _fname, CString& _ename,
					BOOL onlyINI = FALSE)const;
	BOOL	_a2l(	UINT32 _addr, UINT32& _line,
					CString& _fname, CString& _ename)const;
	BOOL	_a2l_ext(	UINT32 _addr, UINT32& _line,
						CString& _fname, CString& _ename)const;
	void	_clean()
	{	
		while(!IsEmpty())	
		{	CEDI *pNode = (CEDI*)RemoveHead();
			if(pNode!=NULL) delete pNode;	}

		while(!srhDirLst.IsEmpty()) srhDirLst.RemoveHead();	
	}


// Members
public:
	CStringList			srhDirLst;	// search directory list
	CArray<DBG_N2A,DBG_N2A&>		n2aIniLst;
protected:

};


#endif