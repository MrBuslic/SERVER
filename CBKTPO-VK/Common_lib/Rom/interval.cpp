////////////////////////////////////////////////////////////////////
//intlist.cpp
////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "interval.h"

/////////////////////////////////////////////////////////////////////////////////////
void SortArrayOfIntervals(CArray<INTERVAL,INTERVAL> &int_array)
{
	int k = 0;
	INTERVAL c;
	int len = int_array.GetSize();
	for(int i=len; i>1; i--)
	{	
		k = 0;
		for(int j=1; j<i; j++)
			if(int_array[j].beg<int_array[j-1].beg)
			{
				c = int_array[j];
				int_array[j] = int_array[j-1];
				int_array[j-1] = c;
				k = 1;
			}
		if(k==0) return;;
	}
}

////////////////////////////////////////////////////////////////////
BOOL CInterval::IntersectsIntList(const CIntList *il, CString &mess)
{
	BOOL res = FALSE;

	CString buf;
	POSITION pos = il->GetHeadPosition();
	while(pos!=NULL)
	{	CInterval *pi = (CInterval*)il->GetNext(pos);
		if(pi==NULL || pi==this) continue;
		if(	(pi->m_interval.beg >= m_interval.beg && pi->m_interval.beg < m_interval.end) ||
			(pi->m_interval.end > m_interval.beg && pi->m_interval.end <= m_interval.end) ||
			(pi->m_interval.beg <= m_interval.beg && pi->m_interval.end >= m_interval.end)	)
		{
			buf.Format("Интервал %s: пересечение с интервалом: %s\r\n", m_name, pi->m_name);
			mess += buf;
			res = TRUE;
		}		
	}


	return res;
}

////////////////////////////////////////////////////////////////////
BOOL CIntList::AddInterval(CInterval *interval)
{
	if(m_count>=INTERVAL_MAX_COUNT) return FALSE;
	if(AddTail(interval)==NULL) return FALSE;
	m_count++;
	
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CIntList::DelInterval(int index)
{ 
	POSITION pos = FindIndex(index);
	if(pos == NULL) return FALSE;
	CInterval *pint = (CInterval*)GetAt(pos);
	RemoveAt(pos);
	delete pint;
	m_count--;

	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CIntList::EditInterval(CInterval *pint, CInterval *new_int)
{
	// Function edits interval
	// pint - interval for editing
	// new_int - new interval value

	POSITION pos = Find(pint);
	if(pos == NULL) return FALSE;
	
	pint->Copy(new_int);
		
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CIntList::EditInterval(int index, CInterval *new_int)
{
	POSITION pos = FindIndex(index);
	if(pos == NULL) return FALSE;
	
	CInterval *pint = (CInterval*)GetAt(pos);
	pint->Copy(new_int);

	return TRUE;
}

////////////////////////////////////////////////////////////////////
CInterval* CIntList::GetInterval(int index)
{	
	POSITION pos = FindIndex(index);
	if(pos == NULL) return NULL;
	return (CInterval*)GetAt(pos);
}

////////////////////////////////////////////////////////////////////
BOOL CIntList::MoveUp(int index)
{
	if(index !=0)
	{
		//delete at old position
		POSITION pos = FindIndex(index);
		if(pos == NULL) return FALSE;
		CInterval *pint = (CInterval*)GetAt(pos);
		RemoveAt(pos);
		//insert to new position
		pos = FindIndex(index-1);
		if(pos == NULL) return FALSE;
		InsertBefore(pos ,pint);
	}
	return TRUE;
}

////////////////////////////////////////////////////////////////////
BOOL CIntList::MoveDown(int index)
{
	if(index != (GetCount()-1))
	{
		//delete at old position
		POSITION pos = FindIndex(index);
		if(pos == NULL) return FALSE;
		CInterval *pint = (CInterval*)GetAt(pos);
		RemoveAt(pos);
		//insert to new position
		pos = FindIndex(index);
		if(pos == NULL) return FALSE;
		InsertAfter(pos ,pint);
	}
	return TRUE;
}

