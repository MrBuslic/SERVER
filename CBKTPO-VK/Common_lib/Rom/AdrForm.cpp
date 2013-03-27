//-------------------AddForm.cpp--------------------------------
//    возвращает табличку адресов ELF-формата
//
//-------------------------------------------------------------
/////////////////////////////////////////////////////////////////////////////
#ifndef _ADRFORM_CPP_
#define _ADRFORM_CPP_
/////////////////////////////////////////////////////////////////////////////
#undef UNICODE
#undef _UNICODE

#include "../err.h"
#include <stdio.h>
#include "../Lib/err_ID.h"
/////////////////////////////////////////////////////////////////////////////

BOOL FormAddr ( const char* FileDat, unsigned long int *pT, CError *err);
static void Kontrol(int j, int t);
static void Sort(int n);
static void Swap(int i, int j);
static int SeekSection(char *text);
static char * ReadStruct( unsigned long int Offset,
						  unsigned long int Num,
						  unsigned long int Size );
static unsigned int ReadStr();
//..............................................................
static unsigned long int *ukint, OffsetSS, OffsetST, iMod, iModT;
static unsigned long int OffNamesSection;
static char *NamesSection;
static char uktext[2048];

static FILE *ukfile_b;
//..............................................................
static struct ELFHead {
	 unsigned char      Ident[16];
	 unsigned short int Type;
	 unsigned short int Mascine;
	 unsigned long int  Version;
	 unsigned long int  Entry;      // точка входа в прогр.
	 unsigned long int  PHOff;      // смещ.заг-ков программ
	 unsigned long int  SHOff;      // смещ.заг-ков секций
	 unsigned long int  Flags;      //
	 unsigned short int EHSize;     // размер заголовка ELF
	 unsigned short int PHEntSize;  // размер одного заг-ка прогр.
	 unsigned short int PHNum;      // кол-во заг-ков программ
	 unsigned short int SHEntSize;  // размер однного заг-ка секции
	 unsigned short int SHNum;      // кол-во заг-ков секций
	 unsigned short int SHStrNdx;   // индекс заг-ка секции SHStrTab
	 } *ELFH;
static struct SectionHead {
	 unsigned long int  IndexName;  // индекс имени секции в SHStrTab
	 unsigned long int  Type;
	 unsigned long int  Flags;
	 unsigned long int  Addr;       // виртуал.адрес секции
	 unsigned long int  Offset;     // смещ.секции в ELF
	 unsigned long int  Size;       // размер секции
	 unsigned long int  Link;
	 unsigned long int  Info;
	 unsigned long int  AdrAlign;
	 unsigned long int  EntSize;    // размер структуры в секции
	 } *SH;
//..............................................................
static struct TabSection {
					short Num;         // тип секции
					 char Name[16];    // имя секции
		unsigned long int Offset;      // смещение секции в ELF
		unsigned long int Size;        // размер секции
		unsigned long int EntSize;     // размер структуры
		unsigned long int Addr;        // виртуал.адрес секции
								 } TS[] = {
		  {0, ".stabstr"  , 0, 0, 0, 0},
		  {0, ".stab"     , 0, 0, 0, 0},
		  {0, ".symtab"   , 0, 0, 0, 0},
		  {0, ".strtab"   , 0, 0, 0, 0},
		  {1, ".text"     , 0, 0, 0, 0},
		  {0, ".reginfo"  , 0, 0, 0, 0},
		  {3, ".sbss"     , 0, 0, 0, 0},
		  {2, ".data"     , 0, 0, 0, 0},
		  {1, ".rodata"   , 0, 0, 0, 0},
		  {3, ".bss"      , 0, 0, 0, 0},
		  {0, ".shstrtab" , 0, 0, 0, 0},
		  {1, ".rodata1"  , 0, 0, 0, 0},
		  {2, ".data1"    , 0, 0, 0, 0},
		  {2, ".sdata"    , 0, 0, 0, 0},
		  {2, ".lit4"     , 0, 0, 0, 0},
		  {2, ".lit8"     , 0, 0, 0, 0},
		  {0, ""          , 0, 0, 0, 0} };
static struct TabRab {
                  char  Name[16];   // имя секции
	 unsigned long int  Addr;       // виртуал.адрес секции
	 unsigned long int  EAddr;      // виртуал.адрес конца секции
	 unsigned long int  Offset;     // смещ.секции в ELF
	 unsigned long int  EOffset;    // смещ.конца секции в ELF
	 } TR[20];

//static unsigned long int Tab[9], *pTab;
static unsigned long int Tab[9];

//**************************************************************
BOOL FormAddr (const char* FileDat, unsigned long int *pT, CError *err)
{
	int i, j, n, t;
	static unsigned long int *pTab;

	pTab = pT;

	ukfile_b = fopen(FileDat,"rb");
	if ( ukfile_b == NULL )
	{
		err->SetError(ERR_FILE_OPEN,FileDat);
		return FALSE;
	}
	
//-----------------------------------------------

	try
	{	ELFH = (struct ELFHead *)ReadStruct( 0l,1l,(unsigned long)sizeof(struct ELFHead));
		SH = (struct SectionHead *)ReadStruct( ELFH->SHOff,
									           (unsigned long)ELFH->SHNum,
											   (unsigned long)ELFH->SHEntSize);
		OffNamesSection = (SH+ELFH->SHStrNdx)->Offset;
		NamesSection = ReadStruct( (SH+ELFH->SHStrNdx)->Offset,(SH+ELFH->SHStrNdx)->Size, 1l);
	}

	catch(...)
	{
		fclose (ukfile_b);
		err->SetError(ERR_FILE_FORMAT,FileDat);
		
		if(ELFH!=NULL) free(ELFH);
		if(SH!=NULL) free(SH);
		if(NamesSection!=NULL) free(NamesSection);

		return FALSE;
	}
//-------------------------------------------------
	i=0;
	while((TS+i)->Name[0] != '\0')
	{
		(TS+i)->Size = 0;
		(TS+i)->EntSize =0;
		(TS+i)->Offset = 0;
		(TS+i)->Addr = 0;
		i++;
	}
//-------------------------------------------------

	for( n=1; n < ELFH->SHNum; n++ )
	{
		i = SeekSection( NamesSection + ( int)(SH+n)->IndexName );
		if ( i != -1 )
		{
			(TS+i)->Size    = (SH+n)->Size;
			(TS+i)->EntSize = (SH+n)->EntSize;
			(TS+i)->Offset  = (SH+n)->Offset;
			(TS+i)->Addr    = (SH+n)->Addr;
		}
	}
//=====================================================
	*(pT+6) = ELFH->Entry;

	for(t=1; t <= 3; t++)
	{
		i=0, j=0;
		while( (TS+i)->Name[0] != '\0' )
		{
			if((TS+i)->Offset != 0 && (TS+i)->Num == t)
				if((TS+i)->Size != 0 || j == 0)
				{
					strcpy((TR+j)->Name, (TS+i)->Name);
					(TR+j)->Offset  = (TS+i)->Offset;
					(TR+j)->EOffset = (TS+i)->Offset + (TS+i)->Size;
					(TR+j)->Addr    = (TS+i)->Addr;
					(TR+j)->EAddr   = (TS+i)->Addr + (TS+i)->Size;
					j++;
				}
				i++;
		}
		if(j == 0)
		{
			*pT     = 0;			
			*(pT+1) = 0;
			if(t == 1) *(pT+7) = 0;
			if(t == 2) *(pT+6) = 0;
			pT+=2;
		}
		else
		{
			strcpy((TR+j)->Name, "");
			if(t != 3 && j > 1) Kontrol(j, t);

			*pT     = TR->Addr;	
			*(pT+1) = (TR+j-1)->EAddr;
			if(t == 1) *(pT+7) = TR->Offset;
			if(t == 2) *(pT+6) = TR->Offset;
			pT+=2;
		}
	}

	fclose (ukfile_b);

	if(ELFH!=NULL) free(ELFH);
	if(SH!=NULL) free(SH);
	if(NamesSection!=NULL) free(NamesSection);

	return TRUE;
}
//*****************************************************
static void Kontrol(int j, int t)
{
	int i;

	Sort(j);

	for(i=0; i < j-1; i++)
		if((TR+i)->EAddr != (TR+i+1)->Addr)
		{
			//char s[64];
			//sprintf(s,"Error Addr %d\n", t);
			//::MessageBox(NULL, s, " ",MB_OK);
		}

	for(i=0; i < j-1; i++)
		if((TR+i)->EOffset != (TR+i+1)->Offset)
		{
			//char s[64];
			//sprintf(s,"Error Addr ELF %d\n", t);
			//::MessageBox(NULL, s, " ",MB_OK);
		}

	return;
}
//*****************************************************
static void Sort(int n)
{
	int i, j;

	for(i=1; i <= n-1; i++)
		for(j=n-1; j >= i; j--)
			if((TR+j-1)->Addr > (TR+j)->Addr) Swap(j-1,j);
	return;
}
//*****************************************************
static void Swap(int i, int j)
{
	struct TabRab TZ;		

	TZ    = TR[i];
	TR[i] = TR[j];
	TR[j] = TZ;
	return;
}
//*****************************************************
static int SeekSection(char *text)
{
	int i=0;

	while( (TS+i)->Name[0] != '\0' )
		if ( strcmp( (TS+i)->Name, text) == 0 )	return i;
		else i++;

	return -1;
}
//==================================================
static char * ReadStruct( unsigned long int Offset,
						  unsigned long int Num,
						  unsigned long int Size )
{
	unsigned long int kol;
		char *uk;

	uk = (char *)calloc( Num, Size );
	if ( uk == NULL )
	{
		//char s[100]; 
		//sprintf(s,"Error - no calloc\n Offsett:%8x Size:%8x Num:%8x\n",Offset,Size,Num);
		//::MessageBox(NULL, s, " ", MB_OK);
		return NULL;
	}

	fseek( ukfile_b, Offset, SEEK_SET );
	kol = fread( uk, Size, Num, ukfile_b );
	if ( kol != Num )
	{ 
		//char s[100]; 
		//sprintf(s,"Error - not read\n Offsett:%8x Size:%8x Num:%8x\n",Offset,Size,Num);
		//::MessageBox(NULL, s, " ", MB_OK);
		return NULL;
	}
	return uk;
}
//===============================================
static unsigned int ReadStr()
{
	unsigned int i=0;

	do
	{	uktext[i] = fgetc(ukfile_b);
		i++;
	}while ( uktext[i-1] != '\0' && i < 2000);
	
	uktext[i] = '\0';
	return i;
}

//////////////////////////////////////////////////////////////////////////
#endif