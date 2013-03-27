/////////////////////////////////////////////////////////////////////////////
// Settings.h
/////////////////////////////////////////////////////////////////////////////
#ifndef _SETTINGS_H_
#define _SETTINGS_H_

// Class Settings
class CSettings
{
public:
	CSettings()
	{
		RomGlobalBegin = GLOBAL_BEGIN;
		RomGlobalEnd = GLOBAL_END;
		AdrTsInRom = GLOBAL_BEGIN;
		NullByte = NULL_BYTE;
	}
/////////////////////////////////////////////////////////////////////////////	
	CSettings(CSettings *set)
	{
		Copy(set);
	}
/////////////////////////////////////////////////////////////////////////////	
	void Copy(CSettings *set)
	{
		RomGlobalBegin = set->RomGlobalBegin;
		RomGlobalEnd = set->RomGlobalEnd;
		AdrTsInRom = set->AdrTsInRom;
		NullByte = set->NullByte;
	}
/////////////////////////////////////////////////////////////////////////////
	BOOL Compare(CSettings *set, CString &mess)// (old settings)
	{	CString str,buf;
		
		if(RomGlobalBegin != set->RomGlobalBegin)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Адрес начала ПЗУ)\n",set->RomGlobalBegin,RomGlobalBegin);
			str+=buf;	}

		if(RomGlobalEnd != set->RomGlobalEnd)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Адрес конца ПЗУ)\n",set->RomGlobalEnd, RomGlobalEnd);
			str+=buf;	}

		if(AdrTsInRom != set->AdrTsInRom)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Адрес ТОПСЕГ в ПЗУ)\n",set->AdrTsInRom,AdrTsInRom);
			str+=buf;	}

		if(NullByte != set->NullByte)
		{	buf.Format("   0x%.2X ---> 0x%.2X (Байт фона)\n",set->NullByte,NullByte);
			str+=buf;	}

		if(!str.IsEmpty()){ mess+=str;	return FALSE; }
		return TRUE;
	}
/////////////////////////////////////////////////////////////////////////////
	CString ToStr()
	{
		CString str;
		str.Format(	"   0x%.8X (Адрес начала ПЗУ)\n"
					"   0x%.8X (Адрес конца ПЗУ)\n"
					"   0x%.8X (Адрес ТОПСЕГ в ПЗУ)\n"
					"   0x%.2X (Байт фона)\n",
					RomGlobalBegin,RomGlobalEnd,AdrTsInRom,NullByte);
		return str;
	}
/////////////////////////////////////////////////////////////////////////////

	~CSettings(){}

// Members

	ULONG	RomGlobalBegin;		// global begin
	ULONG	RomGlobalEnd;		// globval end
	ULONG	AdrTsInRom;			// topseg address in rom
	BYTE	NullByte;			// null byte

};



#endif
