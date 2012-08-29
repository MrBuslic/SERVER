#ifdef UNICODE
#undef UNICODE
#endif
#include <Windows.h>
#include "asnlibDLL.h"
#include "estk.h"

#include <algorithm>

#if USEASN==NOUSEDLL || USEASN==GENDLL

#define DIMBUF 100
typedef struct{ unsigned short int buf[DIMBUF][32]; int beg,end;} asnEXCHANGEBUF;

#define DIMCOMMAND 500
typedef struct{
  int                  t0;         //время подачи команды,с от инициализации
  int                  code;      //код команды
  int                  n;         //число параметров команды
  double               data[12];  //параметры команды
  int                  yesCommand;//asnOk,asnError - прошла команда или нет
  int                  TimeSend;  //Время посылки команды
} asnREC_SCN;
typedef struct{ asnREC_SCN rec[DIMCOMMAND]; int dim;} asn_SCN; //сценарий

typedef struct{ int command; char text[128]; } KPA_MAS;
typedef struct{ estkGregorianDate UTC; estkSV sv; } asn_Table;

enum{asnOk,asnError};
enum{asnGlonass,asnGPS,asnMixed};
enum{asnStartPosition,asnPassive,asnDebug,asn_dummy1,asn_dummy2,asnWait,asnTestPassive};
enum{asnTLMACH,asnSYS};

//----------------------------------------------------------------------------------------------------------------------------------
static int                 asn_time_count;
static asn_SCN             scn;

static KPA_MAS asn_cmd[]={
  {100,"начать контроль АСН"},
  {101,"подать питание"},
  {102,"подключить КПА"},
  {103,"контроль СМ"},
  {104,"включение полукомплекта 1 основная шина"},
  {105,"включение полукомплекта 2 основная шина"},
  {106,"включение полукомплекта 1 резервная шина"},
  {107,"включение полукомплекта 2 резервная шина"},
  {108,"выключение обоих полукомплектов по основной шине"},
  {109,"выключение обоих полукомплектов по резервной шине"},
  {110,"включить имитатор"},
  {111,"выключить имитатор"},
  {112,"включить защиту по основной шине"},
  {113,"выключить защиту по основной шине"},
  {114,"включить резервный ЛПИ"},
  {115,"включить основной ЛПИ"},
  {116,"изменить уровень"},
  {117,"завершить тест"},

  {200,"поверочное включение"},
  {201,"штатная работа"},
  {202,"работа по GPS и ГЛОНАСС"},
  {203,"работа по ГЛОНАСС"},
  {204,"работа по GPS"},
  {205,"отказ от прогрева ОГ"},
  {206,"упреждение"},
  {207,"антенна А2"},
  {208,"антенна А3"},
  {209,"заданный вектор"},
  {210,"расширенная ТЛМ"},
  {211,"телеметрия СИС"}
};
static int                 TimerID=0;
static unsigned short int  mko[30][30];
static unsigned int        stateACH;
static void _stdcall       timer_interrupt (UINT,UINT,DWORD,DWORD,DWORD);
static void                (*CurAddressCommand)(char*,int,unsigned short*);
static int                 statusRUN;            // статус продолжения/приостановки процесса, 1- время остановлено
static int                 TimeStartProc;        // время начала отсчета сравнения с трассой
static int                 regim;
static asn_Table           *TAB=NULL;
static int                 DimTAB=0;
static asnEXCHANGEBUF      toDLL;
static asnEXCHANGEBUF      fromDLL;

//------------------------------------------------------------------------------------------------------------------------------
void asnInitExchangeBuf(void)
{
  memset(&toDLL,  0,sizeof(asnEXCHANGEBUF));
  memset(&fromDLL,0,sizeof(asnEXCHANGEBUF));
}
//------------------------------------------------------------------------------------------------------------------------------
static void asnPut(asnEXCHANGEBUF *exch,unsigned short int *buf)
{ //Кладем в буфер обмена 32 слова
  int i=exch->end;
  memcpy(exch->buf[i],buf,64);
  if(++i>=DIMBUF) 
	  i=0; 
  exch->end=i;
  if(exch->end==exch->beg)
  {
	  i=exch->beg; 
	  if(++i>=DIMBUF) 
		  i=0; 
	  exch->beg=i;
  }
}
//------------------------------------------------------------------------------------------------------------------------------
static int asnGet(asnEXCHANGEBUF *exch,unsigned short int *buf)
{ //Читаем из буфера обмена 32 слова
  int i;
  if( exch->end==exch->beg )
	  return false;
  i=exch->beg; 
  memcpy(buf,exch->buf[i],64); 
  if(++i>=DIMBUF) 
	  i=0; exch->beg=i; return true;
}
void asnPutToMain  (unsigned short int *buf)
{
	asnPut(&fromDLL,buf); 
}

int  asnGetFromMain(unsigned short int *buf)
{
	return asnGet(&toDLL,buf);
}
//------------------------------------------------------------------------------------------------------------------------------
long filesize(FILE *stream) // длина файла
{
	long curpos, length;

	curpos = ftell(stream);
	fseek(stream, 0L, SEEK_END);
	length = ftell(stream);
	fseek(stream, curpos, SEEK_SET);
	
	return length;
}
//---------------------------------------------------------------------------
static int asn_Write(unsigned short int *word)
{
  char buf[64]; 
  int len;
  
  memset(buf,0,64);
  len=(int)(word[1]+2)*sizeof(unsigned short int); 
  memcpy(buf,(char*)word,len);
  asnPutToMain((unsigned short int *)buf); // asn пишет
  
  return asnOk;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
static void asn_PackTime(int *buf,int year,int month,int day,int hour,int min,int sec)
{
  buf[0] = ((year-2000)<<10)+(month<<6)+(day<<1)+(hour>>4);
  buf[1] = (hour<<12)+(min<<6)+sec;
}
//---------------------------------------------------------------------------------------------------------------------------------------------
void asn_MKOUnPackTime2(int *buf,estkGregorianDate *t)
{
  t->d = (((buf[0]>>10)&0x3f)+2000)*10000+((buf[0]>>6)&0xf)*100+((buf[0]>>1)&0x1f);
  t->t = ((double)((((buf[0]&1)<<4)+((buf[1]>>12)&0xf)))*3600.)+(double)((buf[1]>>6)&0x3f)*60.+(double)(buf[1]&0x3f);
}
//---------------------------------------------------------------------------
static void asn_GetCurVector(unsigned short int *mko,estkGregorianDate *UTC,estkSV *sv)
{
  int Time16[3];
  estkGregorianDate UTCSU;
  estkSV svWGS84;

  Time16[0]=mko[3]&0xffff;
  Time16[1]=mko[4]&0xffff;

  asn_MKOUnPackTime2((int*)&Time16,&UTCSU);
  estkUTCSU2UTC(&UTCSU,UTC);

  sv->x =*((double*)&mko[ 6])*1000.;
  sv->y =*((double*)&mko[10])*1000.;
  sv->z =*((double*)&mko[14])*1000.;
  sv->vx=*((double*)&mko[18])*1000.;
  sv->vy=*((double*)&mko[22])*1000.;
  sv->vz=*((double*)&mko[26])*1000.;
  sv->ax=sv->ay=sv->az=0.;

  estkJ2000ToWGS84(iau2000a,UTC,sv);
}
//---------------------------------------------------------------------------------------------------------------------------------------------
int asn_GetTableVector(estkGregorianDate *UTC,estkSV *sv)
{
  static int i=0;
  for(;i<DimTAB;i++)
  {
	  if( estkDeltaBetweenUTC(UTC,&TAB[i].UTC)==0. )
	  {
		  estkCopySV(sv,&TAB[i].sv); 
		  return estkOk;
	  }
  }

  if(i>0)
	  i--;
  
  return estkError;
}
//---------------------------------------------------------------------------
static int asn_TestRegionCalc(unsigned short int *mko,double *dr,double *dv)
{
  estkGregorianDate UTC;
  estkSV sv,sv0;

  asn_GetCurVector(mko,&UTC,&sv); //считывание вектора АСН-Е, выдаваемого АСН по МКО
  if( asn_GetTableVector(&UTC,&sv0)==estkError)
	  return estkError;
  
  *dr=estkModDiffSV(&sv0,&sv);
  *dv=estkModDiffSV((estkSV*)&sv0.vx,(estkSV*)&sv.vx);
  
  return estkOk;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
static void _stdcall timer_interrupt(
	HWND hWnd,
	UINT uMsg,        // unused
	UINT uID_Timer,   // Identifier of the timer event
	DWORD dw1        // unused
  )
{
  int i,w[2];
  float f;
  unsigned short int   word[32];  //подадрес, число слов, содержание подадреса (30 слов)
  static int last_time_count=-1;
  double dr,dv;
  
  memset(word, 0 ,sizeof(word));
  asn_Write(word);
  
  if(statusRUN!=0) return; // stop - время остановлено

  asn_time_count++;
  if(regim==asnTestPassive)
	  TimeStartProc+=1;

  while(asnGetFromMain(word)==true)
  {
	  if(word[0]>=29)
		  continue;
	  
	  memcpy(mko[word[0]],&word[2],60);
	  if(word[0]==8)
	  {
		  regim=(mko[8][0]>>8)&0x7;
	  }
  }

  if( last_time_count>0 && (asn_time_count-last_time_count)>4)
	  stateACH|=1<<0; 

  last_time_count=asn_time_count;


  if(stateACH==0)
  {
	  for(i=0;i<scn.dim;i++)
	  {
		if( scn.rec[i].t0<asn_time_count)
		{
			if(scn.rec[i].yesCommand==true)
				continue;

			if(scn.rec[i].TimeSend == -1)
			{
				memset(word,0,sizeof(word));
				if(scn.rec[i].n == 0)
				{
					switch(scn.rec[i].code)
					{
					case 0x00cc :
                            if( regim>=0 && regim!=asnWait )
								stateACH|=1<< 21;
                            else
							{
								word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
								asn_Write(word);
								(*CurAddressCommand)("поверочное включение", 200, word);
							}

                            TimeStartProc=0;
                            break; //поверочное включение

					case 0x000c : 
						if(TimeStartProc<10*60) 
							TimeStartProc=0; 
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word);
						(*CurAddressCommand)("работа по GPS", 204, word);
						break; //работа по GPS
              
					case 0x0003 : 
						if(TimeStartProc<10*60)
							TimeStartProc=0;
						
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code;
						asn_Write(word);
						(*CurAddressCommand)("работа по ГЛОНАСС", 203, word);
						break; //работа по ГЛОНАСС

					case 0xFAFA : 
						if( regim>=0 && regim!=asnWait )
							stateACH|=1<< 22;
						else
						{
							word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
							asn_Write(word); 
							(*CurAddressCommand)("заданный вектор", 209, word);
						}
                        break; //заданный вектор
					case 0x0030:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("работа по GPS и ГЛОНАСС", 202, word);
						break;
					case 0x000A:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("отказ от прогрева ОГ", 205, word);
						break;
					case 0x00C0:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("расширенная ТЛМ", 210, word);
						break;
					case 0x0300:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("телеметрия СИС", 211, word);
						break;
					case 0x000F:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("упреждение", 206, word);
						break;
					case 0xA000:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("Антенна А2", 207, word);
						break;
					case 0xF000:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("Антенна А3", 208, word);
						break;
					case 0xA00A:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("Отказ от прогрева ОГ", 205, word);
						break;
					default:
						word[0]=1; word[1]=1; word[2]=scn.rec[i].code; 
						asn_Write(word); 
						(*CurAddressCommand)("Штатная работа", scn.rec[i].code, word);
						break;
					}
				}
				else if(scn.rec[i].n==1)
				{
					word[0]=1; word[1]=2; word[2]=scn.rec[i].code; word[3]=(unsigned short int)scn.rec[i].data[0];
					asn_Write(word);
					char bbb[10];
					ltoa(scn.rec[i].data[0], bbb, 10);
					char msg[] = "Упреждение \0\0\0\0\0\0";
					strcpy(msg + 11, bbb);
					(*CurAddressCommand)(msg, 206, word);
				}
				else if(scn.rec[i].n<0)
				{
					(*CurAddressCommand)(asn_cmd[-scn.rec[i].n-1].text,asn_cmd[-scn.rec[i].n-1].command, NULL);
				}
				else
				{
					word[0]=1; word[1]=1; word[2]=scn.rec[i].code;  //Формирование команды работы по заданному вектору
					asn_Write(word);

					(*CurAddressCommand)("Формирование команды работы по заданному вектору", scn.rec[i].code, word);

					word[0]=2; word[1]=24;
					// Заполнение подадреса 2
					word[2]=1;																  // Признак достоверности
					asn_PackTime(w,(int)scn.rec[i].data[0],(int)scn.rec[i].data[1],(int)scn.rec[i].data[2],(int)scn.rec[i].data[3],(int)scn.rec[i].data[4],(int)scn.rec[i].data[5]);
					word[3]=w[0]; word[4]=w[1];                                               // Время привязки вектора НУ
					word[5]=1;                                                                // Резерв
					memcpy(&word[6] ,(int*)&scn.rec[i].data[6],sizeof(double));               // Координата x
					memcpy(&word[10],(int*)&scn.rec[i].data[7],sizeof(double));               // Координата y
					memcpy(&word[14],(int*)&scn.rec[i].data[8],sizeof(double));               // Координата z
					f = scn.rec[i].data[9];  memcpy(&word[18] ,(int*)&f,sizeof(float));       // Координата Vx
					f = scn.rec[i].data[10]; memcpy(&word[20] ,(int*)&f,sizeof(float));       // Координата Vy
					f=scn.rec[i].data[11]; memcpy(&word[22] ,(int*)&f,sizeof(float));         // Координата Vz
					word[24]=w[0]; word[25]=w[1];                                             // Текущее время
					asn_Write(word);
					(*CurAddressCommand)("Работа по заданному вектору", scn.rec[i].code, word);
				}
				scn.rec[i].TimeSend=asn_time_count; // команда выполнена
			}else
			{
				if(scn.rec[i].n==0 && (asn_time_count-scn.rec[i].TimeSend)==4)
				{
					switch(scn.rec[i].code)
					{
						case 0x00cc : if( (mko[ 8][ 0]&(0x7<<8)  ) !=asnTestPassive<<8)          stateACH|=1<< 1; scn.rec[i].yesCommand=true; break; //поверочное включение
						case 0x0030 : if( (mko[ 8][ 0]&(0x3<<11) ) !=asnMixed<<11)               stateACH|=1<< 2; scn.rec[i].yesCommand=true; break; //работа по GPS и ГЛОНАСС
						case 0x000c : if( (mko[ 8][ 0]&(0x3<<11) ) !=asnGPS<<11)                 stateACH|=1<< 3; scn.rec[i].yesCommand=true; break; //работа по GPS
						case 0x0003 : if( (mko[ 8][ 0]&(0x3<<11) ) !=asnGlonass<<11)             stateACH|=1<< 4; scn.rec[i].yesCommand=true; break; //работа по ГЛОНАСС
						case 0xa00a : if( (mko[ 8][ 0]&(0x1<<1)  ) !=1<<1)                       stateACH|=1<< 5; scn.rec[i].yesCommand=true; break; //отказ от прогрева ОГ
						case 0x00c0 : if( (mko[ 8][ 0]&(0x1<<13) ) !=asnTLMACH<<13)              stateACH|=1<< 6; scn.rec[i].yesCommand=true; break; //расширенная ТЛМ
						case 0x0300 : if( (mko[ 8][ 0]&(0x1<<13) ) !=asnSYS<<13)                 stateACH|=1<< 7; scn.rec[i].yesCommand=true; break; //телеметрия СИС
						case 0xfafa : if( (mko[ 8][ 0]&(0x7<<8)  ) !=asnDebug<<8)                stateACH|=1<< 8; scn.rec[i].yesCommand=true; break; //заданный вектор
						case 0x000f : if( (mko[ 8][ 6]&(0xf)     ) !=(int)scn.rec[i].data[0]<<0) stateACH|=1<< 9; scn.rec[i].yesCommand=true; break;  //упреждение
						case 0xa000 : if( (mko[13][26]&(0x1<<8)  ) !=0<<8)                       stateACH|=1<<10; scn.rec[i].yesCommand=true; break;  //A2
						case 0xf000 : if( (mko[13][26]&(0x1<<8)  ) !=1<<8)                       stateACH|=1<<11; scn.rec[i].yesCommand=true; break;  //A3
					}
					if(stateACH!=0)
						scn.rec[i].data[10]=i;
				}
			}
		}
    }
  }
  if(((mko[8][0]>>3)&0x1)==1)
  {         //вектор достоверный
      if(asn_TestRegionCalc(mko[9],&dr,&dv)==estkError)
	  {
		  stateACH|=1<<13;
		  dr=dv=1.e+15;
	  }
  }

  if(TimeStartProc>=10*60)
  {
    if(((mko[8][0]>>3)&0x1)==1)
	{         //вектор достоверный
      if(dr>=300. || dv>=0.2)
		  stateACH|=1<<14;
      else if(TimeStartProc>=20*60) 
		  stateACH|=1<<31;
    }else
	{
      stateACH|=1<<12;
    }
  }
  
  if(stateACH!=0)
  {
	  word[0]=0; word[1]=2; word[2]=stateACH; word[3]=stateACH>>16;
	  asn_Write(word);
  }
}
//---------------------------------------------------------------------------------------------------------------------------------------------
int asn_TabInit(FILE *in)
{
  char buf[1024],s[32];
  int i,kk,year,month,day,hour,min,sec,Time;
  estkGregorianDate UTC;
  estkSV *sv;

  if(TAB!=NULL)
	  free(TAB);

  if(( TAB=(asn_Table*)malloc(sizeof(asn_Table)*filesize(in)/80))==NULL) 
	  return estkError;

  if( fgets(buf,sizeof(buf),in)==NULL) 
	  return estkError;
  buf[6] =0; sscanf(&buf[2],"%d", &year); buf[9] =0; sscanf(&buf[7],"%d", &month); buf[12]=0; sscanf(&buf[10],"%d",&day);
  buf[15]=0; sscanf(&buf[13],"%d",&hour); buf[18]=0; sscanf(&buf[16],"%d",&min);   buf[21]=0; sscanf(&buf[19],"%d",&sec);

  UTC.d=year*10000+month*100+day; UTC.t=hour*3600+min*60+sec;

  if( fgets(buf,sizeof(buf),in)==NULL) return estkError;
  if( fgets(buf,sizeof(buf),in)==NULL) return estkError;

  DimTAB=0;
  while(fgets(buf,sizeof(buf),in)!=NULL){
    for(i=0;i<sizeof(buf);i++) if(buf[i]==',') buf[i]=' ';
    sv=&TAB[DimTAB].sv;
    sscanf(buf,"%d %lf %lf %lf %lf %lf %lf",&Time,&sv->x,&sv->y,&sv->z,&sv->vx,&sv->vy,&sv->vz); sv->ax=sv->ay=sv->az=0.;
    if( (Time/1000)*1000 != Time ) continue;  // нам нужны данные только на целые секунды
    if( (Time/1000)!=DimTAB ) return estkError;
    estkCopyDate(&TAB[DimTAB].UTC,&UTC); estkAddTAISecToUTC(&UTC,1.); DimTAB++;
  }
  if(DimTAB==0) return estkError;
  return estkOk;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------  DLL  ---------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------
#include <exception>
#include <string>
class FileWrap
{
public:
	FileWrap(const char* fname)
	{
		fi = fopen(fname, "wt");
		if(fi == NULL)
			throw std::exception("Не удается создать файл лога");
	}
	~FileWrap()
	{
		fclose(fi);
	}
	operator FILE* ()
	{
		return fi;
	}
private:
	FILE* fi;
};

class DirWrap
{
public:
	DirWrap(const char* dname)
	{
		GetCurrentDirectory(1024, dir_buf);
		if(!SetCurrentDirectory(dname))
		{
			int res = GetLastError();
			int hh = 0; hh+=1;
		}
	}
	~DirWrap()
	{
		SetCurrentDirectory(dir_buf);
	}
private:
	char dir_buf[1024];
};

int DLL_EXPORT asn_Init(char* cur_dir, char *name,void (*addr)(char*,int,unsigned short int *word))
{
	try
	{
		DirWrap dw(cur_dir);
		FileWrap fi("c:/asn.log");
  char buf[256],errbf[256],*p,*buf0,*buf1;
  FILE *in;
  int i,j,nstr;

  statusRUN=0; TimeStartProc=0; regim=-1;
  CurAddressCommand=addr;
  asnInitExchangeBuf();

#if USEASN==GENDLL
  if(estkdll_Init("estk.dll")){ sprintf(buf,"файла estk.dll нет",name);  fprintf(fi, buf); return 1; }
  if( estkInitTable(".\\tables\\")==estkError ) {
     fprintf(fi, "В директории /tables не все файлы!"); return 2;
  }
#endif

  if( (in=fopen(name,"rt"))==NULL){ sprintf(buf,"Не могу открыть файл %s!",name); fprintf(fi, buf); return 3; }
  scn.dim=0; nstr=0;
  while(fgets(buf,sizeof(buf),in)!=NULL){
    nstr++;
    for(i=0;i<(int)strlen(buf);i++){ if(buf[i]=='\n' || buf[i]=='\r') buf[i]=0; }
    buf0=&buf[0];
    for(i=0;i<(int)strlen(buf);i++){ buf0=&buf[i]; if(buf[i]!=' ') break; } //убираем пустые пробелы в начале строки
    if(buf0[0]==' ') buf0++;                                                //строка пробелов
    if(buf0[0]=='#')     continue;                                          //комментарий
    if(strlen(buf0)==0)  continue;                                          //пропускаем пустые строки

    if(buf0[0]=='+'){
      if(scn.dim==0){
        sprintf(buf,"%s [%4d]: (+) в первой строке недопустим!",name,nstr); fprintf(fi, buf); return 4;
      }
      if( sscanf(buf0+1,"%d",&scn.rec[scn.dim].t0)!=1){
        sprintf(buf,"%s [%4d]: недопустимый формат времени!",name,nstr); fprintf(fi, buf); return 5;
      }
      scn.rec[scn.dim].t0+=scn.rec[scn.dim-1].t0;
    }else{
      if( sscanf(buf,"%d",&scn.rec[scn.dim].t0)!=1){
        sprintf(buf,"%s [%4d]: недопустимый формат времени!",name,nstr); fprintf(fi, buf); return 6;
      }
    }
    if(scn.dim>0 && scn.rec[scn.dim].t0<=scn.rec[scn.dim-1].t0 ){
        sprintf(buf,"%s [%4d]: время не возрастает!",name,nstr); fprintf(fi, buf); return 7;
    }

    for(i=0;i<(int)strlen(buf0);i++){ buf1=&buf0[i]; if(buf0[i]=='|') break; } //ищем разделитель '|'
    if(buf1[0]!='|'){sprintf(buf,"%s [%4d]: нет разделителя '|' !",name,nstr); fprintf(fi, buf); return 8; }
    buf1++;

    for(i=0;i<(int)strlen(buf1);i++){ buf0=&buf1[i]; if(buf1[i]!=' ') break; } //убираем пустые пробелы в начале строки
    if(buf0[0]==' ') buf0++;                                                   //строка пробелов
    if(strlen(buf0)==0){
        sprintf(buf,"%s [%4d]: нет команды!",name,nstr); fprintf(fi, buf); return 9;
    }

    for(i=0;i<sizeof(asn_cmd)/sizeof(KPA_MAS);i++){
      if(strcmp(buf0,asn_cmd[i].text)==0 || 
		  (strstr(buf0, "заданный вектор") != NULL) && strstr(buf0, asn_cmd[i].text) != NULL ||
		  (strstr(buf0, "упреждение")      != NULL) && strstr(buf0, asn_cmd[i].text) != NULL){
        switch(asn_cmd[i].command){
          case 100:                          // "начать контроль АСН"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -1; goto YesCommand;
          case 101:                          // "подать питание"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -2; goto YesCommand;
          case 102:                          // "подключить КПА"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -3; goto YesCommand;
          case 103:                          // "контроль СМ"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -4; goto YesCommand;
          case 104:                          // "включение полукомплекта 1 основнаяя шина"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -5; goto YesCommand;
          case 105:                          // "включение полукомплекта 2 основная шина"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -6; goto YesCommand;
          case 106:                          // "включение полукомплекта 1 резервная шина"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -7; goto YesCommand;
          case 107:                          // "включение полукомплекта 2 резервная шина"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -8; goto YesCommand;
          case 108:                          // "выключение обоих полукомплектов по основной шине"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n= -9; goto YesCommand;
          case 109:                          // "выключение обоих полукомплектов по резервной шине"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-10; goto YesCommand;
          case 110:                          // "включить имитатор"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-11; goto YesCommand;
          case 111:                          // "выключить имитатор"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-12; goto YesCommand;
          case 112:                          // "включить защиту по основной шине"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-13; goto YesCommand;
          case 113:                          // "выключить защиту по основной шине"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-14; goto YesCommand;
          case 114:                          // "включить резервный ЛПИ"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-15; goto YesCommand;
          case 115:                          // "включить основной ЛПИ"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-16; goto YesCommand;
          case 116:                          // "изменить уровень"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-17; goto YesCommand;
          case 117:                          // "завершить тест"},
                    scn.rec[scn.dim].code=0x0000; scn.rec[scn.dim].n=-18; goto YesCommand;
          case 200:                          // "поверочное включение"
                    scn.rec[scn.dim].code=0x00cc; scn.rec[scn.dim].n=0;   goto YesCommand;
          case 201:                          // "штатная работа"},
                    scn.rec[scn.dim].code=0x00aa; scn.rec[scn.dim].n=0;   goto YesCommand;
          case 202:                          // "работа по GPS и ГЛОНАCC"},
                    scn.rec[scn.dim].code=0x0030; scn.rec[scn.dim].n=0; goto YesCommand;
          case 203:                          // "работа по ГЛОНАCC"},
                    scn.rec[scn.dim].code=0x0003; scn.rec[scn.dim].n=0; goto YesCommand;
          case 204:                          // "работа по GPS"},
                    scn.rec[scn.dim].code=0x000c; scn.rec[scn.dim].n=0; goto YesCommand;
          case 205:                          // "отказ от прогрева ОГ"},
                    scn.rec[scn.dim].code=0xa00a; scn.rec[scn.dim].n=0; goto YesCommand;
          case 206:                          // "упреждение"},
                    scn.rec[scn.dim].code=0x000f;
                    scn.rec[scn.dim].n=1;
                    for(i=0;i<(int)strlen(buf0);i++){ buf1=&buf0[i]; if(buf0[i]==' ') break; }
                    if(sscanf(buf1,"%d",&j)!=1){
                      sprintf(buf,"%s [%4d]: недопустимый формат строки!",name,nstr); fprintf(fi, buf); return 10;
                    }
                    if(j<0 || j>12){
                      sprintf(buf,"%s [%4d]: недопустимый параметр упреждения!",name,nstr); fprintf(fi, buf); return 11;
                    }
                    scn.rec[scn.dim].data[0]=(double)j;
                    goto YesCommand;
          case 207:                          // "антенна А2"},
                    scn.rec[scn.dim].code=0xa000; scn.rec[scn.dim].n=0; goto YesCommand;
          case 208:                          // "антенна А3"},
                    scn.rec[scn.dim].code=0xf000; scn.rec[scn.dim].n=0; goto YesCommand;
          case 209:                          // "заданный вектор"},
                    scn.rec[scn.dim].code=0xfafa; scn.rec[scn.dim].n=8;
                    buf0+=15;
                    for(i=0;i<(int)strlen(buf0);i++){
                      if(buf0[i]=='/' || buf0[i]==':') buf0[i]=' ';
                      if(buf0[i]=='р') buf0=&buf0[i+1];
                    }
                    if(sscanf(buf0,"%lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf",&scn.rec[scn.dim].data[0],
                                                                                     &scn.rec[scn.dim].data[1],
                                                                                     &scn.rec[scn.dim].data[2],
                                                                                     &scn.rec[scn.dim].data[3],
                                                                                     &scn.rec[scn.dim].data[4],
                                                                                     &scn.rec[scn.dim].data[5],
                                                                                     &scn.rec[scn.dim].data[6],
                                                                                     &scn.rec[scn.dim].data[7],
                                                                                     &scn.rec[scn.dim].data[8],
                                                                                     &scn.rec[scn.dim].data[9],
                                                                                     &scn.rec[scn.dim].data[10],
                                                                                     &scn.rec[scn.dim].data[11])!=12){
                      sprintf(buf,"%s [%4d]: недопустимое число параметров!",name,nstr); fprintf(fi, buf); return 12;
                    }
                    goto YesCommand;
          case 210:                          // "расширенная ТЛМ"},
                    scn.rec[scn.dim].code=0x00c0; scn.rec[scn.dim].n=0; goto YesCommand;
          case 211:                          // "телеметрия СИС"}
                    scn.rec[scn.dim].code=0x0300; scn.rec[scn.dim].n=0; goto YesCommand;
        }
      }
    }
    sprintf(buf,"%s [%4d]: неопознанная команда!",name,nstr); fprintf(fi, buf); return 13;
    YesCommand:
    scn.rec[scn.dim].yesCommand=false; scn.rec[scn.dim].TimeSend=-1;
    scn.dim++;
    if(scn.dim>=DIMCOMMAND){sprintf(buf,"%s [%4d]: Команд больше %d!",name,nstr,DIMCOMMAND);fprintf(fi, buf);return 14;}
  }
  fclose(in);
  if(scn.dim==0)
  {
	  sprintf(buf,"%s [%4d]: Сценарий пуст!",name,nstr);
	  fprintf(fi, buf);
	  return 15;
  }


  asn_time_count=0;
  
  if(TimerID==0)
  {
	  //TimerID=timeSetEvent(1000,0,&timer_interrupt,0,TIME_PERIODIC);
	  TimerID = SetTimer(NULL, 1, 1000, (TIMERPROC)&timer_interrupt);
  }
  memset(mko,0,sizeof(mko));
  stateACH=0;

  if((in=fopen(".\\csv\\pto961.csv","rb"))==NULL) { fprintf(fi,"не открывается файл pto961.csv","Error"); return 16; }
  else {
    if( asn_TabInit(in)==estkError ){ fprintf(fi,"не могу инициализировать pto961.csv","Error");  fclose(in); return 17; }
    fclose(in);
  }
	}
	catch(...)
	{
		return 1;
	}

  return 0;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
void DLL_EXPORT asn_PutToDLLMKO(unsigned short int *buf){asnPut(&toDLL,buf);}
int  DLL_EXPORT asn_GetFromDLLMKO(unsigned short int *buf){ return asnGet(&fromDLL,buf); }
//-----------------------------------------------------------------------------------------------------------------------------------------------------
int DLL_EXPORT asn_PutToDLLInfo(int com)
{ switch(com)
  { case 0: statusRUN=0; return true; // continue
    case 1: statusRUN=1; return true; // stop
    default: return false;
  }
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------
int DLL_EXPORT asn_GetTime(void){ return asn_time_count; }

#endif
