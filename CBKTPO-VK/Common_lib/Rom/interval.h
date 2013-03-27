//////////////////////////////////////////////////////////////////////
//interval.h
//////////////////////////////////////////////////////////////////////
#ifndef _INTERVAL_H_
#define _INTERVAL_H_


void SortArrayOfIntervals(CArray<INTERVAL,INTERVAL> &int_array);

//Definitions

class CIntList;
//////////////////////////////////////////////////////////////////////
//CInterval
class CInterval
{
public:
// Construction
	CInterval()
	{
		memset(m_name,0x00,INTERVAL_NAME_SIZE);
		m_interval.beg = 0;
		m_interval.end = 0;
	}
////////////////////////////////////////////////////////////////////
	CInterval(ULONG b, ULONG e, char *n)
	{
		memset(m_name,0x00,INTERVAL_NAME_SIZE);

		m_interval.beg = b;
		m_interval.end = e;
		strcpy(m_name,n);
	}
////////////////////////////////////////////////////////////////////
	CInterval(const CInterval *pint)
	{
		memset(m_name,0x00,INTERVAL_NAME_SIZE);

		Copy(pint);		
	}

// Functions
////////////////////////////////////////////////////////////////////
	BOOL Copy(const CInterval *pint)
	{
		if(pint==NULL) return FALSE;

		strcpy(m_name,pint->m_name);
		m_interval.Copy(&pint->m_interval);
		return TRUE;
	}

////////////////////////////////////////////////////////////////////
	CString ToStr()
	{	
		CString str;
		str.Format("%s (%s)",m_interval.ToStr(),m_name);
		return str;
	}

////////////////////////////////////////////////////////////////////
	CString Compare(const CInterval *interval)
	{
		CString str, buf;
		if(stricmp(m_name, interval->m_name)!=0)
		{	buf.Format("   %s ---> %s\n", interval->m_name, m_name);
			str += buf;	}
		m_interval.Compare(&interval->m_interval, str);
		return str;
	}

////////////////////////////////////////////////////////////////////
	BOOL Test()
	{
		ULONG phBeg = PtoF(m_interval.beg);	//phisical begin
		ULONG phEnd = PtoF(m_interval.end);	//phisical end
		if(phBeg>=phEnd) return FALSE;

		return TRUE;
	}

	BOOL IntersectsIntList(const CIntList *il, CString &mess);

// Members
	char		m_name[INTERVAL_NAME_SIZE];	//interval name
	INTERVAL	m_interval;					//interval borders
	
};


//////////////////////////////////////////////////////////////////////
//CIntList
class CIntList: public CPtrList
{
public:
// Construction	
	CIntList():m_count(0){};
	~CIntList()
	{
		while(!IsEmpty())	
		{
			CInterval *pNode = (CInterval*)RemoveHead();
			if(pNode!=NULL) delete pNode;
		}
	}
	
// Members
	UINT m_count;				//interval counter

// Public Functions
	BOOL AddInterval(CInterval *interval);					//add interval
	BOOL DelInterval(int index);							//delete interval
	BOOL EditInterval(CInterval *pint, CInterval *new_int);	//edit interval
	BOOL EditInterval(int index, CInterval *new_int);
	BOOL MoveUp(int index);									//move interval up
	BOOL MoveDown(int index);								//move interval down
	CInterval* GetInterval(int index);
	
protected:
// Protected Functions
	

};


#endif