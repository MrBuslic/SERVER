/*   Донесения*/
#define TYPMES_WORK     0xffff
#define TYPMES_OK       0x0123
#define TYPMES_SPOK     0x0321
#define TYPMES_ER       0xbad1
#define TYPMES_BADEXC   0xbad2
#define TYPMES_PRINT    0xbad3
#define TYPMES_SPER     0xbad4

/*   Директивы управления*/
#define TYPDIR_GOP      0xd234
#define TYPDIR_GOPDELAY 0xd345
#define TYPDIR_STOP     0xd456
/*   Директивы чтения из регистрового файла в Mail.d*/
#define TYPDIR_RD08	0xda08
#define TYPDIR_RD16	0xda16
#define TYPDIR_RD32	0xda32
/*   Директивы записи из Mail.d в регистровый файл*/
#define TYPDIR_WR08	0xdf08
#define TYPDIR_WR16	0xdf16
#define TYPDIR_WR32	0xdf32


/*
	pcb_t - блок управления процессором
*/
//typedef struct {
///*0x00*/  UINT8   LR[8];
///*0x08*/  UINT8   PAR[4];
///*0x0C*/  UINT8   RP;
///*0x0D*/  UINT8   unused; //не используется
///*0x0E*/  UINT8   GR[8];
///*0x16*/  UINT8   WSR;
///*0x17*/  UINT8   INT_MASK1;
///*0x18*/  UINT8   INT_MASK;
///*0x19*/  UINT8   PSW;
///*0x1A*/  UINT16  PC;
//} pcb_t;

/*
	Для смещений внутри pcb определены макросы:
*/
#define PCB_LR		0x00
#define PCB_PAR		0x08
#define PCB_RP		0x0C
#define PCB_GR		0x0E
#define PCB_WSR		0x16
#define PCB_INT_MASK1	0x17
#define PCB_INT_MASK	0x18
#define PCB_PSW		0x19
#define PCB_PC		0x1A

#define PCB_SIZE	28
/*
	Mail_t - тип структуры "почтовый ящик"
	"Почтовый ящик" используется для связи ОСТПО с внешними абонентами.
*/
//typedef struct {
///*0x00*/   UINT16   typlen; /*Тип и длина*/
///*0x02*/   pcb_t    pcb;    /*Блок управления процессором*/
///*0x1E*/   UINT16   SP;     /*Указатель стека*/
///*0x20*/   UINT8    OR[12]; /*Регистры ОПО*/
///*0x2C*/   UINT16   delay;  /*Задержка запуска*/
///*0x2E*/   UINT16   contact;/*Донесения и директивы*/
///*0x30*/   UINT32   a;      /*Адрес массива*/
///*0x34*/   UINT16   l;      /*Длина массива*/
///*0x36*/   UINT32   d;      /*Данные*/
//} Mail_t;
/*
	Для смещений внутри Mail определены макросы:
*/
#define MAIL_pcb	0x02
#define MAIL_SP		0x1E
#define MAIL_OR		0x20
#define MAIL_delay	0x2C
#define MAIL_contact	0x2E
#define MAIL_a		0x30
#define MAIL_l		0x34
#define MAIL_d		0x36

#define	MAIL_SIZE	0x40

/*
	State_t - тип структуры состояния ЦПМ
*/
//typedef volatile struct {
//   UINT16    id;        /*Идентификатор State*/
//   UINT16    dscBCU;    /*Описатель ЦПМ*/
//   UINT16    exit;      /*Код завершения*/
//                        /*Счётчики исправленных ошибок:*/
//   UINT16    CntS_L;      /* - одиночные младшего байта*/
//   UINT16    CntS_H;      /* - одиночные старшего байта*/
//   UINT16    CntD_L;      /* - двойные   младшего байта*/
//   UINT16    CntD_H;      /* - двойные   старшего байта*/
//   
//   mdi_t     merrstart; /*Указатель на начало Merr*/
//   mdi_t     merrfree;  /*Указатель на свободную область Merr*/
//
//   mdi_t     mdi[4];    /*Указатели на особые МДИ (4 слова)*/
//   UINT16	 dscAOU;    /*Описатель АОУ*/
// } State_t;

#define STATE_id		(0 * 2)
#define STATE_dscBCU	(1 * 2)
#define STATE_exit		(2 * 2)
#define STATE_CntS_L	(3 * 2)
#define STATE_CntS_H	(4 * 2)
#define STATE_CntD_L	(5 * 2)
#define STATE_CntD_H	(6 * 2)
#define STATE_merrstart	(7 * 2)
#define STATE_merrfree	(8 * 2)
#define STATE_mdi(i)	((9+(i)) * 2)  /*i = 0,1,2,3*/
#define STATE_dscAOU	(13 * 2)

#define	STATE_SIZE	0x40

/*
	Tabsys_t - тип структуры системной таблицы ОПО
*/
//typedef struct {
//   int TabVec_ready;       // =0x1234 - TabVec в ОЗУ готова
//   int MDIexc_ready;       // =0x1234 - MDIexc в ОЗУ готов
//   unsigned int  trapLevel;// Уровень вложенности прерываний
//   unsigned char IOS1;     // Копия регистра IOS1
//   unsigned char IOS2;     // Копия регистра IOS2
//   unsigned stop_wdt;      // =0x1234 - разрешить сброс сторожевого
//                           // таймера в MesDir
//   unsigned int  wdtcnt;   // =0,1,2 - количество срабатываний
//                           // сторожевого таймера
//   unsigned char SP_STAT;  // Копия регистра SP_STAT
//   unsigned char IO_PORT2; // Копия регистра IO_PORT2
//} Tabsys_t;

#define	TABSYS_TabVec_ready	0x00
#define	TABSYS_MDIexc_ready	0x02
#define	TABSYS_trapLevel	0x04
#define	TABSYS_IOS1			0x06
#define	TABSYS_IOS2			0x07
#define	TABSYS_stop_wdt		0x08
#define	TABSYS_wdtcnt		0x0A
#define	TABSYS_SP_STAT		0x0C
#define	TABSYS_IO_PORT2		0x0D

#define	TABSYS_SIZE			0x40

///////////////////////////////////////////////////////////////////////////////////////
#if	(defined(_AMG))
	#define MAIL_ADDR	0xC000/*0xC000*/	
#else
	#define MAIL_ADDR	0x40000/*0x4000*/	
#endif
#define TABSYS_ADDR	MAIL_ADDR+MAIL_SIZE+STATE_SIZE

///////////////////////////////////////////////////////////////////////////////////////
#define LR_ADR				MAIL_ADDR+MAIL_pcb+PCB_LR
#define PAR_ADR				MAIL_ADDR+MAIL_pcb+PCB_PAR
#define RP_ADR				MAIL_ADDR+MAIL_pcb+PCB_RP
#define GR_ADR				MAIL_ADDR+MAIL_pcb+PCB_GR
#define WSR_ADR				MAIL_ADDR+MAIL_pcb+PCB_WSR
#define MASK1_ADR			MAIL_ADDR+MAIL_pcb+PCB_INT_MASK1
#define MASK_ADR			MAIL_ADDR+MAIL_pcb+PCB_INT_MASK
#define PSW_ADR				MAIL_ADDR+MAIL_pcb+PCB_PSW
#define PC_ADR				MAIL_ADDR+MAIL_pcb+PCB_PC

#define SP_ADR				MAIL_ADDR+MAIL_SP
#define OR_ADR				MAIL_ADDR+MAIL_OR
#define DELAY_ADR			MAIL_ADDR+MAIL_delay
#define CONTACT_ADR			MAIL_ADDR+MAIL_contact
#define A_ADR				MAIL_ADDR+MAIL_a
#define L_ADR				MAIL_ADDR+MAIL_l
#define D_ADR				MAIL_ADDR+MAIL_d

#define WDTSTOP_ADR			TABSYS_ADDR+TABSYS_stop_wdt