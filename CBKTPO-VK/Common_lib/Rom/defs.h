//////////////////////////////////////////////////////////////////////////////////////////
// defs.h
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef _DEFS_H_
#define _DEFS_H_

const char	ERR_MESS[]			= "!Ошибка:";
const ULONG RES_FILL_VAL		= 0xFFFFFFFF;	//value of reserve filling
const ULONG LAST_OPSEG_FILL_VAL	= 0x00000000;	//value of reserve filling
const BYTE  NULL_BYTE			= 0x00;			//null byte

//////////////////////////////////////////////////////////////////////////////////////////
// Types
class INTERVAL
{
public:
	INTERVAL(): beg(0),end(0){}
	INTERVAL(ULONG b, ULONG e){ beg = b; end = e; }
	
	void Copy(const INTERVAL *interval)
	{
		beg = interval->beg;
		end = interval->end;	//!!! адрес следующего(не включительно)
	}

	CString ToStr()
	{	
		CString str;
		str.Format("   0x%.8X - 0x%.8X",beg,end);
		return str;
	}

	BOOL Compare(const INTERVAL *interval, CString &mess)
	{
		CString buf, str;
	//--------------------------------------------------------------------------------------	
		if(beg!=interval->beg)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Начало)\n",interval->beg,beg);
			str += buf; }
		if(end!=interval->end)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Конец)\n",interval->end,end);
			str += buf; }
				
	//--------------------------------------------------------------------------------------
		if(!str.IsEmpty())
		{	mess += str;
			return FALSE;
		}
		return TRUE;
	}

// members
	ULONG beg;
	ULONG end;
};

class OPSEG
{
public:	
	OPSEG():m_flags(0),m_flash(0),
			m_text(0),m_etext(0),
			m_data(0),m_edata(0),
			m_bss(0),m_ebss(0),
			m_enpoint(0),m_arg(0),
			m_res0(0),m_res1(0),m_res2(0),
			m_cstext(0),m_csdata(0),
			m_csopseg(0) {}
	
	OPSEG(ULONG val){ Fill(val); }

	////////////////////////////////////////////////////////////////////
	BOOL OPSEG::operator ==(const OPSEG& op)
	{
		return( (this->m_text==op.m_text) &&
			(this->m_etext==op.m_etext) &&
			(this->m_data==op.m_data) &&
			(this->m_edata==op.m_edata) &&
			(this->m_bss==op.m_bss) &&
			(this->m_ebss==op.m_ebss) &&
			(this->m_cstext==op.m_cstext) &&
			(this->m_csdata==op.m_csdata) &&
			(this->m_enpoint==op.m_enpoint) &&
			(this->m_flash==op.m_flash));	
	}

////////////////////////////////////////////////////////////////////
	BOOL IsReserve()const
	{
		if( (m_flags==RES_FILL_VAL)&&(m_flash==RES_FILL_VAL)&&
			(m_text==RES_FILL_VAL)&&(m_etext==RES_FILL_VAL)&&
			(m_data==RES_FILL_VAL)&&(m_edata==RES_FILL_VAL)&&
			(m_bss==RES_FILL_VAL)&&(m_ebss==RES_FILL_VAL)&&
			(m_enpoint==RES_FILL_VAL)&&(m_arg==RES_FILL_VAL)&&
			(m_res0==RES_FILL_VAL)&&(m_res1==RES_FILL_VAL)&&(m_res2==RES_FILL_VAL)&&
			(m_cstext==RES_FILL_VAL)&&(m_csdata==RES_FILL_VAL)&&(m_csopseg==RES_FILL_VAL)) return TRUE;
		return FALSE;
	}
//////////////////////////////////////////////////////////////////////////////////////////
	void Fill(ULONG val)
	{
		m_flags = m_flash =	m_text = m_etext = m_data = m_edata = m_bss = m_ebss = val;
		m_enpoint = m_arg = m_res0 = m_res1 = m_res2 = m_cstext = m_csdata = m_csopseg = val;
	}
//////////////////////////////////////////////////////////////////////////////////////////
	void Copy(const OPSEG *opseg)
	{
		m_flags = opseg->m_flags; m_flash = opseg->m_flash;
		m_text = opseg->m_text;	m_etext = opseg->m_etext;
		m_data = opseg->m_data;	m_edata = opseg->m_edata;
		m_bss = opseg->m_bss; m_ebss = opseg->m_ebss;
		m_enpoint = opseg->m_enpoint; m_arg = opseg->m_arg;
		m_res0 = opseg->m_res0;	m_res1 = opseg->m_res1;	m_res2 = opseg->m_res2;
		m_cstext = opseg->m_cstext;	m_csdata = opseg->m_csdata;	m_csopseg = opseg->m_csopseg;
	}
//////////////////////////////////////////////////////////////////////////////////////////
	BOOL Compare(const OPSEG *opseg, CString &mess)
	{
		CString buf, str;
	//--------------------------------------------------------------------------------------	
		if(m_flags!=opseg->m_flags)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Флаги)\n",opseg->m_flags,m_flags);
			str += buf; }
		if(m_flash!=opseg->m_flash)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Адрес в ПЗУ)\n",opseg->m_flash,m_flash);
			str += buf; }

		if(m_text!=opseg->m_text)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Начало секции text)\n",opseg->m_text,m_text);
			str += buf; }
		if(m_etext!=opseg->m_etext)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Конец секции text)\n",opseg->m_etext,m_etext);
			str += buf; }
		if(m_data!=opseg->m_data)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Начало секции data)\n",opseg->m_data,m_data);
			str += buf; }
		if(m_edata!=opseg->m_edata)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Конец секции data)\n",opseg->m_edata,m_edata);
			str += buf; }
		if(m_bss!=opseg->m_bss)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Начало секции bss)\n",opseg->m_bss,m_bss);
			str += buf; }
		if(m_ebss!=opseg->m_ebss)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Конец секции bss)\n",opseg->m_ebss,m_ebss);
			str += buf; }

		if(m_enpoint!=opseg->m_enpoint)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Точка входа)\n",opseg->m_enpoint,m_enpoint);
			str += buf; }
		if(m_arg!=opseg->m_arg)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Аргумент)\n",opseg->m_arg,m_arg);
			str += buf; }

		if(m_res0!=opseg->m_res0)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Резерв 0)\n",opseg->m_res0,m_res0);
			str += buf; }
		if(m_res1!=opseg->m_res1)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Резерв 1)\n",opseg->m_res1,m_res1);
			str += buf; }
		if(m_res2!=opseg->m_res2)
		{	buf.Format("   0x%.8X ---> 0x%.8X (Резерв 2)\n",opseg->m_res2,m_res2);
			str += buf; }

		if(m_cstext!=opseg->m_cstext)
		{	buf.Format("   0x%.8X ---> 0x%.8X (КС секции text)\n",opseg->m_cstext,m_cstext);
			str += buf; }
		if(m_csdata!=opseg->m_csdata)
		{	buf.Format("   0x%.8X ---> 0x%.8X (КС секции data)\n",opseg->m_csdata,m_csdata);
			str += buf; }
		if(m_csopseg!=opseg->m_csopseg)
		{	buf.Format("   0x%.8X ---> 0x%.8X (КС ОпСег)\n",opseg->m_csopseg,m_csopseg);
			str += buf; }
		
	//--------------------------------------------------------------------------------------
		if(!str.IsEmpty())
		{	mess += str;
			return FALSE;
		}
		return TRUE;
	}
//////////////////////////////////////////////////////////////////////////////////////////

	CString ToStr()
	{	CString str;
		str.Format(	"   0x%.8X (Флаги)\n"					
					"   0x%.8X (Адрес в ПЗУ)\n"				
					 "  0x%.8X (Начало секции text)\n"		
					 "  0x%.8X (Конец  секции text)\n"
					 "  0x%.8X (Начало секции data)\n"
					 "  0x%.8X (Конец  секции data)\n"
					 "  0x%.8X (Начало секции bss)\n"
					 "  0x%.8X (Конец  секции bss)\n"
					 "  0x%.8X (Точка входа)\n"
					 "  0x%.8X (Аргумент)\n"
					 "  0x%.8X (Резерв 0)\n"
					 "  0x%.8X (Резерв 1)\n"
					 "  0x%.8X (Резерв 2)\n"
					 "  0x%.8X (КС секции text)\n"
					 "  0x%.8X (КС секции data)\n"
					 "  0x%.8X (КС ОпСег)\n",
					m_flags, m_flash,
					m_text, m_etext, m_data, m_edata,
					m_bss, m_ebss, m_enpoint, m_arg,
					m_res0, m_res1, m_res2,
					m_cstext, m_csdata, m_csopseg	);

		return str;
	}
//////////////////////////////////////////////////////////////////////////////////////////
	ULONG GetCSum()
	{	
		ULONG sum = 0;
	
		sum = csumLong(sum, m_flags);
		sum = csumLong(sum, m_flash);
		
		sum = csumLong(sum, m_text);
		sum = csumLong(sum, m_etext);
		sum = csumLong(sum, m_data);
		sum = csumLong(sum, m_edata);
		sum = csumLong(sum, m_bss);
		sum = csumLong(sum, m_ebss);
	
		sum = csumLong(sum, m_enpoint);
		sum = csumLong(sum, m_arg);

		sum = csumLong(sum, m_res0);
		sum = csumLong(sum, m_res1);
		sum = csumLong(sum, m_res2);

		sum = csumLong(sum, m_cstext);
		sum = csumLong(sum, m_csdata);

		return sum;
	}

//////////////////////////////////////////////////////////////////////////////////////////
public:
	ULONG m_flags;	
	ULONG m_flash;
	ULONG m_text;
	ULONG m_etext;	//!!! адрес следующего байта
	ULONG m_data;
	ULONG m_edata;
	ULONG m_bss;
	ULONG m_ebss;
	ULONG m_enpoint;
	ULONG m_arg;
	ULONG m_res0;
	ULONG m_res1;
	ULONG m_res2;
	ULONG m_cstext;
	ULONG m_csdata;
	ULONG m_csopseg;
};

//////////////////////////////////////////////////////////////////////////////////////////
//>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
//////////////////////////////////////////////////////////////////////////////////////////
// Definitions
#define NAME_SIZE				64
#define PATH_SIZE				256

#define ROM_MASK_SIZE			4
#define ELF_MASK_SIZE			8

#define BORDER_SIZE				10

const ULONG GLOBAL_BEGIN		= 0xBFC00000;	//0x1FC00000 - phisical
const ULONG GLOBAL_END			= 0xBFE00000;	//0x1FE00000

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Interval definitions
const ULONG INTERVAL_NAME_SIZE	= NAME_SIZE;
const ULONG INTERVAL_MAX_COUNT	= 64;
const ULONG INTERVAL_SIZE		= INTERVAL_NAME_SIZE + 2*sizeof(ULONG);
// Segment definitions
const ULONG SEGMENT_NAME_SIZE	= PATH_SIZE + NAME_SIZE;
const ULONG SEGMENT_MAX_COUNT	= 512;
const ULONG SEGMENT_SIZE		= SEGMENT_NAME_SIZE + sizeof(OPSEG);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Model definitions
const ULONG VER					= 0x02;
const ULONG MODEL_NAME_SIZE		= NAME_SIZE;
const ULONG MODEL_HEADER_SIZE	= (ROM_MASK_SIZE+(3*sizeof(ULONG))+(INTERVAL_MAX_COUNT * INTERVAL_SIZE)+(SEGMENT_MAX_COUNT * SEGMENT_SIZE));
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Constants
const char ELF_MASK[]			= {	0x7F,0x45,0x4C,0x46,0x01,0x01,0x01,0x00	};
const char ROM_MASK[]			= {	0x52,0x4D,0x02,0x00	};	// RM version 2
const char RES_NAME[]			= "Резерв";

const char ROM_EXT[]			= ".rom";	//model
const char MAG_EXT[]			= ".mag";	//magazine
const char TMPROM_EXT[]			= ".trom";	//temp model
const char TMPMAG_EXT[]			= ".tmag";	//temp magazine
const char INI_EXT[]			= ".ini";	//ini-file
const char RTP_EXT[]			= ".rtp";	//rom type

const char CONVERT_TOOL_NAME[]		= "Convert.exe";
const char TESTMODEL_TOOL_NAME[]	= "TestModel.exe";
const char COMPAREMODEL_TOOL_NAME[] = "CompareModel.exe";

#endif