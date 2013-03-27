///////////////////////////////////////////////////////////////////////////
// program.h
#ifndef _PROGRAM_H_
#define _PROGRAM_H_

// Definitions
/////////////////////////////////////////////////////////////////////////////
extern int FormAddr (const char* FileDat, unsigned long int *pT, CError *err);
extern ULONG GetCsum(CString fName,ULONG offset,ULONG size);
extern unsigned csumLong(unsigned int sum, unsigned word);
 
class CIntList;
class CProgList;

///////////////////////////////////////////////////////////////////////////
// CProgram
class CProgram
{
public:
	
// Construction
	CProgram()
	{
		m_toffset = 0; m_doffset = 0;
		memset(m_name,0x00,SEGMENT_NAME_SIZE);
	}
	//--------------------------------------------------------------------------
	CProgram(CString fName)
	{
		memset(m_name,0x00,SEGMENT_NAME_SIZE);
		Load(fName);
	}
	
	//--------------------------------------------------------------------------
	CProgram(CProgram *prog)
	{
		memset(m_name,0x00,SEGMENT_NAME_SIZE);
		Copy(prog);
	}
	//--------------------------------------------------------------------------
	BOOL	operator==(const CProgram&);

	
// Functions
	BOOL IsBinary(){ return (GetExt(m_name)!=".e"); }
	BOOL IsInIntList(const CIntList *pil, CString &mess,CArray<USHORT,USHORT> *black_list = NULL);
	BOOL IsInProgList(const CProgList *pl);
	BOOL IntersectsProgList(const CProgList *pl, CString &mess,CArray<USHORT,USHORT> *black_list = NULL);
	BOOL IntersectsProgram(const CProgram *prog, CString &mess);
	BOOL Copy(const CProgram *prog);
	BOOL Load(	LPCTSTR fName,ULONG flags=0, ULONG arg=0,
				ULONG flash=-1,ULONG res0=0, ULONG res1=0, ULONG res2=0);

	void Fill(CString fName,ULONG fillValue);

	ULONG GetTextSize()const{ return (m_opseg.m_etext-m_opseg.m_text);}	//>>
	ULONG GetDataSize()const{ return (m_opseg.m_edata-m_opseg.m_data);}	//>>
	ULONG GetBssSize()const{ return (m_opseg.m_ebss-m_opseg.m_bss);}	//>>
	ULONG GetTextDataSize()const{ return GetTextSize()+GetDataSize();}

	CString ToStr();
	CString Compare(CProgram *prog);
// Members
public:
	CError		m_err;
	//-----------------++++++++++++++++++++++++
	char		m_name[SEGMENT_NAME_SIZE];
	OPSEG		m_opseg;
	//-----------------++++++++++++++++++++++++
	ULONG		m_toffset;
	ULONG		m_doffset;

};

///////////////////////////////////////////////////////////////////////////
// CProgList
class CProgList: public CPtrList
{
public:
// Construction	
	CProgList():m_count(0){};
	~CProgList()
	{
		while(!IsEmpty())	
		{
			CProgram *pNode = (CProgram*)RemoveHead();
			if(pNode!=NULL) delete pNode;
		}
	}

// Members
	UINT m_count;											//program counter

// Public Functions
	BOOL AddSegment(CProgram *program);						//add program
	BOOL DelSegment(int index);								//delete program
	BOOL DelSegment(CProgram *pprog);						//delete program
	BOOL EditSegment(CProgram *pprog, CProgram *new_prog);	//edit program
	BOOL EditSegment(int index, CProgram *program);			//edit program
	BOOL MoveUp(int index);									//move program up
	BOOL MoveDown(int index);								//move program down
	CProgram* GetSegment(int index);

	BOOL IsInIntList(	CIntList *pil, CString &mess,		//test program list with interval list
						CArray<USHORT,USHORT> *prog_bl,		//program black list
						CArray<USHORT,USHORT> *int_bl	);	//interval black list
	
protected:
// Protected Functions
	

};


///////////////////////////////////////////////////////////////////////////
// CTmpSegment
class CTmpSegment : public CProgram
{
public:
	enum
	{	actionNone		= 0x00,
		actionAdd		= 0x01,
		actionEdit		= 0x02,
		actionChange	= 0x04
	};

// Construction
	CTmpSegment() : CProgram()
	{	index = -1; action = actionNone;
		updated = FALSE; }
	
	CTmpSegment(CProgram *prog, int ind, BYTE act) : CProgram(prog)
	{	index = ind; action = act;
		if(act==actionAdd || act==actionChange) updated = TRUE;
		else updated = FALSE; }

	CTmpSegment(CString fName, int ind, BYTE act) : CProgram(fName)
	{	index = ind; action = act;
		if(act==actionAdd || act==actionChange) updated = TRUE;
		else updated = FALSE; }
	
	BOOL Load(	CString fName, int ind, BYTE act,
				ULONG flags=0, ULONG arg=0,ULONG flash=-1,
				ULONG res0=0, ULONG res1=0, ULONG res2=0	)
	{	
		BOOL res = CProgram::Load(fName,flags,arg,flash,res0,res1,res2);
		index = ind; action = act;
		if( act==actionAdd ||	act==actionChange) updated = TRUE;
		else updated = FALSE;
		return res;
	}
	
	BOOL Copy(CTmpSegment *prog)
	{	BOOL res = CProgram::Copy(prog);
		index = prog->index; action = prog->action;
		updated = prog->updated;
		return res;		}

	BOOL Copy(CProgram *prog, int ind, BYTE act)
	{	BOOL res = CProgram::Copy(prog);
		index = ind; action = act;
		if( act==actionAdd ||	act==actionChange) updated = TRUE;
		else updated = FALSE;
		return res;		}

	
// Members
	int index;		// index of program in program list
	BYTE action;	// action, that must be done with program
	BOOL updated;	// opseg was updated
};

#endif