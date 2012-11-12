/////////////////////////////////////////////////////////////////
// Defs.h
/////////////////////////////////////////////////////////////////
#include <afxmt.h>

#ifndef _DEFS_H_
#define _DEFS_H_

/////////////////////////////////////////////////////////////////
#define			STATE_TIME	167 //(нс)
/////////////////////////////////////////////////////////////////
#define UINT8	UCHAR
#define UINT16	USHORT
#define UINT32	ULONG
#define UINT64	ULONGLONG

#define FLOAT32 float
#define FLOAT64 double

#define INT8	CHAR
#define INT16	SHORT
#define INT32	LONG
#define INT64	LONGLONG

#define	HEX		16
#define DEC		10
#define	OCT		8

/////////////////////////////////////////////////////////////////
const char EXE_EXT[] = ".a32";
const char INI_EXT[] = ".ini";

/////////////////////////////////////////////////////////////////
enum DBG_ERR
{	ERROR_					= 0xFFFFFFFF,
	ERROR_NO				= 0x00000000,
	ERROR_INIT				= 0x00000001,
	ERROR_DEINIT			= 0x00000002,
	ERROR_READ				= 0x00000003,
	ERROR_WRITE				= 0x00000004,
	ERROR_DATA				= 0x00000005,
	ERROR_COMMAND			= 0x00000006,
	ERROR_FORMAT			= 0x00000007,
	ERROR_REALIZE			= 0x00000008,
	ERROR_DBGINFO			= 0x00000009,
	ERROR_BREAK				= 0x0000000A,
	ERROR_EOP				= 0x0000000B,
	ERROR_STOP				= 0x0000000C,
	ERROR_FORBIDDEN_COMMAND	= 0x0000000D
};

/////////////////////////////////////////////////////////////////
static CString	ERROR_MESSAGE(int e)
{
    CString se;
    switch(e)
    {	case ERROR_: se = "#E !Ошибка"; break;
    case ERROR_NO: se = "#I !Нет ошибки"; break;
    case ERROR_INIT: se = "#E !Ошибка инициализации"; break;
    case ERROR_DEINIT: se = "#E !Ошибка деинициализации"; break;
    case ERROR_READ: se = "#E !Ошибка чтения"; break;
    case ERROR_WRITE: se = "#E !Ошибка записи"; break;
    case ERROR_DATA: se = "#E !Ошибка:неверные данные"; break;
    case ERROR_COMMAND: se = "#E !Ошибка:неверная команда"; break;
    case ERROR_FORMAT: se = "#E !Ошибка:неверный формат"; break;
    case ERROR_REALIZE: se = "#E !Ошибка:невозможно выполнить команду"; break;
    case ERROR_DBGINFO: se = "#E !Ошибка:нет отладочной информации"; break;
    case ERROR_BREAK: se = "#I !Останов программы"; break;
    case ERROR_EOP: se = "#I !Конец программы"; break;
    case ERROR_STOP: se = "#I !Остановка"; break;
    case ERROR_FORBIDDEN_COMMAND: se = "#E !Ошибка:запрещенная команда"; break;			
    default: se = "#E !Неизвестная ошибка";
    }
    return se;
};

inline void THROW_ERROR(int r)
{
	if(r!=ERROR_NO) throw (int)r;
}

union B2W
{
	UINT16	w;
	UINT8	b[2];
};

union W2DW
{
	float	flt;
	UINT32	dw;
	UINT16	w[2];
	UINT8	b[4];
};

union DW2LW
{
	UINT64  lw;
	float	dbl;	
	UINT32	dw[2];
	UINT16	w[4];
	UINT8	b[8];
};

/////////////////////////////////////////////////////////////////
#define BIN8(x) BIN___(0##x)
#define BIN___(x)							\
	(										\
	((x / 01ul) % 010) * (2>>1) +			\
	((x / 010ul) % 010) * (2<<0) +			\
	((x / 0100ul) % 010) * (2<<1) +			\
	((x / 01000ul) % 010) * (2<<2) +		\
	((x / 010000ul) % 010) * (2<<3) +		\
	((x / 0100000ul) % 010) * (2<<4) +		\
	((x / 01000000ul) % 010) * (2<<5) +		\
	((x / 010000000ul) % 010) * (2<<6)		\
	)

#define BIN16(x1, x2) \
	((BIN8(x1)<<8) + BIN8(x2))

#define BIN24(x1, x2, x3) \
	((BIN8(x1)<<16) + (BIN8(x2)<<8) + BIN8(x3))

#define BIN32(x1, x2, x3, x4) \
	((BIN8(x1)<<24) + (BIN8(x2)<<16) + (BIN8(x3)<<8) + BIN8(x4))


/////////////////////////////////////////////////////////////////
class CWorkCriticalSection : public CCriticalSection
{
public:
	CWorkCriticalSection(int index):CCriticalSection()
	{
		m_index = index;
	}
	~CWorkCriticalSection(){}
	BOOL Lock(DWORD to)
	{
//		TRACE("\n!!! THREAD 0x%x TRY TO LOCK %d",AfxGetThread()->m_nThreadID,m_index);
		BOOL res = CCriticalSection::Lock(to);
//		if(res) TRACE("\n\n!!! THREAD 0x%x LOCK %d\n\n",AfxGetThread()->m_nThreadID,m_index);
		return res;
	}
	BOOL Lock()
	{
//		TRACE("\n!!! THREAD 0x%x TRY TO LOCK %d",AfxGetThread()->m_nThreadID,m_index);
		BOOL res = CCriticalSection::Lock();
//		if(res) TRACE("\n\n!!! THREAD 0x%x LOCK %d\n\n",AfxGetThread()->m_nThreadID,m_index);
		return res;
	}
	BOOL Unlock()
	{
		BOOL res = CCriticalSection::Unlock();
//		if(res) TRACE("\n\n!!! THREAD 0x%x UNLOCK %d\n\n",AfxGetThread()->m_nThreadID,m_index);
		return res;
	}
private:
	int m_index;
};

struct _B8{
UCHAR b0		:1;
UCHAR b1		:1;
UCHAR b2		:1;
UCHAR b3		:1;
UCHAR b4		:1;
UCHAR b5		:1;
UCHAR b6		:1;
UCHAR b7		:1;
};

struct _B16{
UCHAR b0		:1;
UCHAR b1		:1;
UCHAR b2		:1;
UCHAR b3		:1;
UCHAR b4		:1;
UCHAR b5		:1;
UCHAR b6		:1;
UCHAR b7		:1;
UCHAR b8		:1;
UCHAR b9		:1;
UCHAR b10		:1;
UCHAR b11		:1;
UCHAR b12		:1;
UCHAR b13		:1;
UCHAR b14		:1;
UCHAR b15		:1;
};

struct _B32{
UCHAR b0		:1;
UCHAR b1		:1;
UCHAR b2		:1;
UCHAR b3		:1;
UCHAR b4		:1;
UCHAR b5		:1;
UCHAR b6		:1;
UCHAR b7		:1;
UCHAR b8		:1;
UCHAR b9		:1;
UCHAR b10		:1;
UCHAR b11		:1;
UCHAR b12		:1;
UCHAR b13		:1;
UCHAR b14		:1;
UCHAR b15		:1;
UCHAR b16		:1;
UCHAR b17		:1;
UCHAR b18		:1;
UCHAR b19		:1;
UCHAR b20		:1;
UCHAR b21		:1;
UCHAR b22		:1;
UCHAR b23		:1;
UCHAR b24		:1;
UCHAR b25		:1;
UCHAR b26		:1;
UCHAR b27		:1;
UCHAR b28		:1;
UCHAR b29		:1;
UCHAR b30		:1;
UCHAR b31		:1;	
};

union _R8{
UINT8	data;
_B8		bit;
};

union _R16{
UINT16	data;
_B16	bit;
};

union _R32{
UINT32	data;
_B32	bit;
};

#endif

