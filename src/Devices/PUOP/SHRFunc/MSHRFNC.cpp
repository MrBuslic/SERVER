#include "application.h"

#define NoWorkMPR
#define TIMEOUT_OMNI 890

const 	int Zad = 250; // задержка перед чтением слова состояния чтобы МПШ прочухался

static void SleepAndProcessEvents(const unsigned long time_msec)
{
	int full_cycles = time_msec/100;
	int tale_msecs = time_msec%100;
	for (int i=0; i<full_cycles; ++i)
	{
		QCoreApplication::processEvents();
		Sleep(100);
	}
	QCoreApplication::processEvents();
	Sleep(tale_msecs);
};

int NumVxSync = 0;
//---------------------------------------------------------------------------------------
// ЧЛЕН-ФУНКЦИИ КЛАССА MApplication работы с МПШ/МПР
//---------------------------------------------------------------------------------------
// подключение 14Н736
//
int MApplication::Init14H736(int KR, int MKO)
{
	BYTE nStep = 0;
	bool IsRezerve = false;
	OMNI_Controller *cntr = shri.cntr;
	//==================
	if (MKO) IsRezerve =  true;

	// зануление старой информации
	memset(&shri, 0, sizeof(STRMPSHR));
	shri.cntr = cntr;

	// сохранение адреса подключенного шкафа
	if (KR)  shri.adr = Adr14H736_KR2;
	else     shri.adr = Adr14H736_KR1;

	// запись в линии включения 14H736 и проверка подтверждения включения
	(*getModuleReference<SHRModule>())->InOutDevice(true, KR, true, false);
	if (!(*getModuleReference<SHRModule>())->CntrInOutDevice(true, KR, true, false))
	{
		// подготовка контроллера МКО к работе
		if (!shri.cntr)
		{
			shri.card    = new OMNIBUS_INTERFACE(CARD_2, CORE_1);
			shri.cntr    = shri.card->addController(CHANNEL_1, true);
			shri.cntr->set_bus(IsRezerve);
			shri.cntr->set_timeout(TIMEOUT_OMNI); // (500);
		}

		shri.NumKR	    = KR;
		shri.PrMPSHin   = 1;
		return 0;
	}	

	return 1;
}
//---------------------------------------------------------------------------------------
// подключение 14Н737
//
int MApplication::Init14H737(int KR, int MKO, int FK)
{
	#ifndef NoMWorkPR
	bool IsRezerve = false;
	bool IsFK;
	//==================
	if (FK) IsFK = true;
	else	IsFK = false;
	shri.PrWorkFK = FK;

	if (MKO) IsRezerve =  true;
	#endif

	if (KR)	shri.adr_r = Adr14H737_KR2;
	else	shri.adr_r = Adr14H737_KR1;

	// запись в линии включения 14H737 и проверка подтверждения включения
	(*getModuleReference<SHRModule>())->InOutDevice(false, KR, true, IsFK);			// запись в линии 
	if (!(*getModuleReference<SHRModule>())->CntrInOutDevice(false, KR, true, IsFK))  // чтение состояния линий
		{
		#ifndef NoMWorkPR
		// подготовка контроллера МКО к работе (на случай задания параметров МПР до подключения МПШ)
		if (!shri.cntr)
		{
			shri.card    = new OMNIBUS_INTERFACE(CARD_2, CORE_1);
			shri.cntr    = shri.card->addController(CHANNEL_1, true);
			shri.cntr->set_bus(IsRezerve);
			shri.cntr->set_timeout(TIMEOUT_OMNI);
		}
		#endif

		shri.NumKR_R   = KR;
		shri.PrMPRin   = 1;
		return 0;
		}	

	return 1;
}
//---------------------------------------------------------------------------------------
// отключение 14Н736
//
int MApplication::DeInit14H736()
{
//	if (!shri.PrMPSHin)
//		return 0;

	// освобождение объекта контроллера
	if (shri.PrMPSHin && shri.card)
		{
		// завершение сеанса связи
		EndSeanSv_PUOP(); 

		if (shri.cntr) shri.card->removeController(CHANNEL_1, true);
		delete shri.card;
		shri.cntr = NULL;
		shri.card = NULL;
		}

	// запись в линии выключения 14H736 и проверка подстверждения включения
	(*getModuleReference<SHRModule>())->InOutDevice(true, shri.NumKR, false, false);			// запись в линии 
	if (!(*getModuleReference<SHRModule>())->CntrInOutDevice(true, shri.NumKR, false, false))   // чтение состояния линий
	{
		// зачистка информации
		shri.PrVxSync = 0;	
//		shri.NumKR    = 0;
		shri.PrMPSHin = 0;
		return 0;
	}	
	return 1;
}
//---------------------------------------------------------------------------------------
// отключение 14Н737
//
int MApplication::DeInit14H737()
{
//	if (!shri.PrMPRin)
//		return 0;

	// запись в линии выключения 14H736 и проверка подстверждения включения
	(*getModuleReference<SHRModule>())->InOutDevice(false, shri.NumKR_R, false, shri.PrWorkFK);				// запись в линии 
	if (!(*getModuleReference<SHRModule>())->CntrInOutDevice(false, shri.NumKR_R, false, shri.PrWorkFK))    // чтение состояния линий
	{
		/*
		// освобождение объекта контроллера
		if (shri.PrMPRin && shri.card)
			{
			if (shri.cntr) shri.card->removeController(CHANNEL_1, true);
			delete shri.card;
			shri.cntr = NULL;
			shri.card = NULL;
			}
		*/
		// зачистка информации
//		shri.NumKR_R    = 0;
		shri.PrMPRin	= 0;
		return 0;
	}	

	return 1;
}
//---------------------------------------------------------------------------------------
//	Оператор выдачи сигнала на устройство МПШ или МПР
// параметры:
//		UST	   – строка, тип устройства - МПШ МПР		  (Доп.знач: МПШ, МПР)
//		KR	   – целое, комплект резервирования			  (Доп.знач: 0, 1)
//		SIGNAL – строка, наименование выдаваемого сигнала (Доп.знач: БЛОКИРОВКА, ВКЛЮЧИТЬ, ПОДКЛЮЧИТЬ, РАБОТА_ФК, РАБОТА)
//
int MApplication::UST_SIGNAL_MPSH_MPR_PUOP(QString UST, int KR, QString SIGNAL)
{
int chan = GetChan(UST, KR, SIGNAL);
if (chan == -1) return 1;
(*getModuleReference<SHRModule>())->SetSignal(chan, 1);
return 0;
}
//---------------------------------------------------------------------------------------
//	Оператор снятия сигнала с устройства МПШ или МПР
// параметры:
//		UST	   – строка, тип устройства - МПШ МПР		  (Доп.знач: МПШ, МПР)
//		KR	   – целое, комплект резервирования			  (Доп.знач: 0, 1)
//		SIGNAL – строка, наименование выдаваемого сигнала (Доп.знач: БЛОКИРОВКА, ВКЛЮЧИТЬ, ПОДКЛЮЧИТЬ, РАБОТА_ФК, РАБОТА)
//
int MApplication::SNYAT_SIGNAL_MPSH_MPR_PUOP(QString UST, int KR, QString SIGNAL)
{
int chan = GetChan(UST, KR, SIGNAL);
if (chan == -1) return 1;
(*getModuleReference<SHRModule>())->SetSignal(chan, 0);
return 0;
}
//---------------------------------------------------------------------------------------
// Функция получения канала
// параметры:
//		UST	    – строка, тип устройства - МПШ МПР	(Доп.знач: МПШ, МПР)
//		KR	    – целое, комплект резервирования	(Доп.знач: 0, 1)
//		SIGNAL	– строка, сигнал					(Доп.знач: БЛОКИРОВКА, ВКЛЮЧИТЬ, ПОДКЛЮЧИТЬ, РАБОТА_ФК, РАБОТА)
//
int MApplication::GetChan(QString UST, int KR, QString SIGNAL)
{
	bool sh;
	int chan;
//==================
	sh =  (UST.compare("МПШ") == 0)? true: false;

	if (sh && (SIGNAL.compare("РАБОТА_ФК") == 0))
	{
		toProtocol("У устройства МПШ нет сигнала \"РАБОТА_ФК\"");
		return -1;
	}

	if (SIGNAL.compare("БЛОКИРОВКА") == 0)
		{
		if (sh)  chan = CHAN_BLOCK_1;
		else	 chan = CHAN_R_BLOCK_1;
		if (KR)	 chan += 32;
		}
	else if (SIGNAL.compare("ВКЛЮЧИТЬ") == 0)
		{
		if (sh)  chan = CHAN_INCLUDE_1;
		else	 chan = CHAN_R_INCLUDE_1;
		if (KR)	 chan += 32;
		}
	else if (SIGNAL.compare("ПОДКЛЮЧИТЬ") == 0)
		{
		if (sh)  chan = CHAN_CONNECT_1;
		else	 chan = CHAN_R_CONNECT_1;
		if (KR)	 chan += 32;
		}
	else if (SIGNAL.compare("РАБОТА_ФК") == 0)
		{
		chan = CHAN_R_WORK_FK_1;
		if (KR)	 chan += 32;
		}
	else if (SIGNAL.compare("РАБОТА") == 0)
		{
		if (sh)  chan = CHAN_WORK_1;
		else	 chan = CHAN_R_WORK_1;
		if (KR)	 chan += 32;
		}
	
return chan;
}
//---------------------------------------------------------------------------------------
// Оператор чтения состояния линий МПШ МПР
// параметры:
//		UST	   – строка, тип устройства - МПШ МПР		  (Доп.знач: МПШ, МПР)
//		KR	   – целое, комплект резервирования			  (Доп.знач: 0, 1)
//
int MApplication::SCHIT_SOST_LINIJ_MPSH_MPR_PUOP(QString UST, int KR)
{
	bool sh;
//==================
	sh =  (UST.compare("МПШ") == 0)? true: false;
	(*getModuleReference<SHRModule>())->GetSignals(sh, KR);
	return 0;
}
//---------------------------------------------------------------------------------------
// Оператор выдачи команды по интерфейсу МПШ МПР
// параметры:
//		ADR - адрес устройства МПШ МПР 
//		PODADR - подадрес устройства МПШ МПР 
//		NAPR - направление выдачи 
//		CHSD - направление выдачи 
//		SD1 - слова данных для выдачи
//
int MApplication::VYDAT_KMD_MPSH_MPR_PUOP(int ADR, int PODADR, QString NAPR, int CHSD, QVariantList SD1)
{
	BYTE tr = 0;
	WORD w[32];
	int CntWD = CHSD;
	//=======================
	// подготовка контроллера МКО к работе
	if (!shri.cntr)
		{
		shri.card    = new OMNIBUS_INTERFACE(CARD_2, CORE_1);
		shri.cntr    = shri.card->addController(CHANNEL_1, true);
		shri.cntr->set_bus(false);									// значение по умолчанию - основной канал
		shri.cntr->set_timeout(TIMEOUT_OMNI);
		}

	if (NAPR.compare("чтение") == 0) tr = 1;


	// Если не запрос чтения информации - проверка числа переданных слов данных с заявленным, преобразование в массив слов
	if (!tr) 
		{
		CntWD = SD1.count();
		if (CntWD > CHSD) 
			{
			toProtocol("ПРЕДУПРЕЖДЕНИЕ! Массив слов для записи больше указанного числа данных для передачи");
			CntWD = CHSD;
			}
		else if (CntWD < CHSD)
			toProtocol("ПРЕДУПРЕЖДЕНИЕ! Массив слов для записи меньше указанного числа данных для передачи");		
		
		std::vector<WORD> kpi_buf(CntWD);
		std::transform(SD1.begin(), SD1.begin() + CntWD, kpi_buf.begin(), [](const QVariant& val) {	return val.toInt(); });
		std::copy(kpi_buf.begin(), kpi_buf.end(), w);
		}

	int res = SendMsgMKO(ADR, PODADR, tr, CHSD, &w[0]);
	if (tr == 1)
	{
		QVariantList tmp_list;
		for (int i = 0; i < CHSD; i++)
			tmp_list << w[i];
		(*getModuleReference<OMNIBUSModule>())->val = tmp_list;
	}
	return res;
}
//---------------------------------------------------------------------------------------
// Функция "Войти в синхронизацию"
// параметры:
//		КА - номер КА 
//		KP - номер КП 
//		SI - номер СИ 
//		PK - режим 
//		KD - признак необходимости контроля донесения на МКО
//		NS - номер вхождения в синхронизацию( если 0,  то приращение текущего счетчика) 
//		PKOI - признак комплекта КОИ (игнорируется)
//		ККК - признак контроля квитанций в кадре 
//
int MApplication::VOJTI_SINXR_PUOP(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK)
{
	if (!shri.PrMPSHin)
	{
		toProtocol("Попытка войти в синхронизацию при отключенном МПШ");
		return 1;
	}

	shri.NumKA		= KA;		// номер КА
	shri.NumSIKA	= SI;		// номер СИ КА
	shri.pRegim		= PK;		// режим
	shri.NumKP		= KP;		// номер КП
	shri.NumSIKP	= SI;		// номер СИ КП
	shri.CntrKadr	= KKK;      // признак контроля донесения в кадре
	shri.CntrMKO	= KD;       // признак контроля донесения на МКО
	if (NS)	NumVxSync = NS;//shri.NumVx = NS;
	else	  NumVxSync++;//shri.NumVx++;

	shri.PrVxSync  = 0;
	int tmp_res;
	tmp_res = SyncStep0();
	if (tmp_res) return tmp_res;
	tmp_res = SyncStep1();
	if (tmp_res) return tmp_res;
	tmp_res = SyncStep2();
	if (tmp_res) return tmp_res;
	tmp_res = SyncStep3();
	if (tmp_res) return tmp_res;
	if (shri.pRegim != 2) // Если режим 1
	{
		tmp_res = SyncStep4();
		if (tmp_res) return tmp_res;
		tmp_res = SyncStep5();
		if (tmp_res) return tmp_res;
	}
	tmp_res = SyncStep6();
	if (tmp_res) return tmp_res;

	shri.PrVxSync  = 1; // установка признака вхождения в синхронизацию
	shri.NumWD     = 1; // обнуление текущего слова данных КПИ при данном вхождении в синхронизацию

	return 0;
}
//---------------------------------------------------------------------------------------
// Функция "Выдать КПИ МЦА"
//	KANAL	- канал выдачи КПИ (не используется)
//	KD		- признак необходимости контроля донесения 
//	VI		- признак вида информации (0 - КПИ1-У, 1 - КПИ1-П, 2 - КПИ1-В, 3 - РКН1, 4 - КПИ2, 5 - РКН2)
//	CHSKPI	- число слов КПИ
//  RKN		- признак РКН
//	PKPI2	- признак модификации КПИ2
//	KPI1	- слова КПИ
//
int MApplication::VYDAT_KPI_MCA_PUOP(int KANAL, int KD, int VI, int CHSKPI, 
                          int RKN, int PKPI2, QVariantList KPI1)
{
	WORD PVI = VI;  if (VI > 4)  PVI++;
	WORD mPVI[] = {KPI1_U, KPI1_P, KPI1_V, RKN1, KPI2_KS, KPI2_IS, RKN2};
	//==============================================================
	if (!shri.PrMPSHin)
	{
		toProtocol("Попытка выдать КПИ по ВЧ при отключенном МПШ");
		return 1;
	}

	if (!shri.PrVxSync)
	{
		toProtocol("Попытка выдать КПИ по ВЧ до вхождения в синхронизацию");
		return 1;
	}

	if (CHSKPI < KPI1.count())
	{
		toProtocol("Число реально переданных слов КПИ не соответствует заявленному");
		return 1;
	}

	//	снятие признака ошибки
	shri.PrKritErr = 0;
	shri.PrError   = 0;	

	// перенос входных данных
	std::vector<DWORD> kpi_buf(KPI1.count());
	std::transform(KPI1.begin(), KPI1.end(), kpi_buf.begin(), [](const QVariant& val) {	return val.toInt(); });
	std::copy(kpi_buf.begin(), kpi_buf.end(), shri.KPI);

	//shri.PrRCN     = RKN;			// признак РКН
	if ((VI == 3)||(VI == 5))	shri.PrRCN = 1;
	else											shri.PrRCN = 0;
	if (VI == 4)							shri.PrKPI     = 1;
	else											shri.PrKPI     = 0;
	//shri.PrKPI     = PKPI2;			// признак КПИ2	
	shri.PVI       = mPVI[PVI];		// признак вида информации
	shri.CntrMKO   = KD;			// признак необходимости контроля донесения на МКО 

	// цикл по всем словам КПИ 
	for (shri.CurWKPI = 0; (int)shri.CurWKPI < CHSKPI; shri.CurWKPI++)
	{
		if (shri.CurWKPI) shri.PVI = KPI2_IS;
		int tmp_res = KPIStep0();// Запрос на выдачу КПИ	
		if (tmp_res) return tmp_res;
		tmp_res = KPIStep1();	// Чтение ШКПИ 
		if (tmp_res) return tmp_res;
		tmp_res = KPIStep2();	// Выдача ШКПИ
		if (tmp_res) return tmp_res;
		tmp_res = KPIStep3();	// Чтение состояния передачи ШКПИ
		if (tmp_res) return tmp_res;
		tmp_res = KPIStep4();   // Чтение состояния преобразования КПИ
		if (tmp_res) return tmp_res;
		if (shri.PrError) return 1;
	}

	return 0;
}
//---------------------------------------------------------------------------------------
// Функция "Завершение сеанса связи"
//
DWORD MApplication::EndSeanSv_PUOP()
{
	WORD w[4];
	DWORD res;
	//===============
	if (!shri.PrMPSHin)
	{
		toProtocol("Попытка завершить сеанс связи при отключенном МПШ");
		return 1;
	}

	// Запрос  завершения сеанса связи
	//---------------------------------
	w[0] = 0xF5F5;          // заполнение 1-го слова данных
	w[1] = GetKS(1, &w[0]); // добавление слова с КС
	if (SendMsgMKO(shri.adr, 0x06, 0, 2, &w[0])) return 1;

	// Чтение состояния завершения сеанса связи
	//-----------------------------------------
	SleepAndProcessEvents(10);               // истечение времени ожидания

	res = ReadWState();     // формирование сообщения на чтение 21 п/а
	if (shri.State.pREndSeanceConn)
		if (SendMsgMKO(shri.adr, 0x06, 1, 4, &w[0])) return 1;
	ClearWState((WORD *)&shri.State.state);		// зачистка битов слова состояния

	// запрос получения состояния устройства
	w[0] = 0xA5A5;
	w[1] = GetKS(1, &w[0]);
	if (SendMsgMKO(shri.adr, 0x07, 0, 2, &w[0])) return 1;
	ReadWState();         // формирование сообщения на чтение 21 п/а

	// чтение состояния устройства
	if (shri.State.pRS14H736)
		SendMsgMKO(shri.adr, 0x07, 1, 2, &w[0]);
	ClearWState((WORD *)&shri.State.state);

	shri.PrVxSync  = 0;

	return 0;
}
//---------------------------------------------------------------------------------------
// Функция "Режим приема МЦА"
//
int MApplication::REZHIM_PRIEMA_MCA_PUOP(int REZHIM)
{
	WORD w[2];
	typedef struct _REGWSTR
	{
	  WORD PI15:1,		// режим ПИ15
		   PI8:1,		// режим ПИ8
		   VTF:1,		// режим ВТФ
		   rezerve:13;
	} REGWSTR, * PREGWSTR;

	PREGWSTR regimi = (PREGWSTR)&w[0];
	//==============
	if (!shri.PrMPRin)
	{
		toProtocol("Попытка задать режим приема МЦА при отключенном МПР");
		return 1;
	}
		
	memset(&w[0], 0, 2);

	switch (REZHIM)
	{
	  case 0: regimi->PI15 = 1;  break;
	  case 1: regimi->PI8 = 1; break;
	  case 2: regimi->VTF = 1;  break;
	}

	if (shri.NumKR_R)   shri.adr_r = Adr14H737_KR2;
	else			    shri.adr_r = Adr14H737_KR1;

	w[1] = GetKS(1, &w[0]);
	return SendMsgMKO(shri.adr_r, 1, 0, 2, &w[0]);
}
//---------------------------------------------------------------------------------------
// Функция "Задание на работу КА"
//
int MApplication::ZADANIE_RAB_KA_PUOP(int KA, int SI)
{
	WORD w[2];
	typedef struct _KAINFO
	{
		WORD NumKA:4,		// номер КА
		SIKA:4,				// СИ КА
		rezerve:8;			// резерв
	} KAINFO, * PKAINFO;

	PKAINFO kai = (PKAINFO)&w[0];
	//==============
	if (!shri.PrMPRin)
	{
		toProtocol("Попытка задать задание на работу КА при отключенном МПР");
		return 1;
	}

	memset(&w[0], 0, 2);

	kai->NumKA	= KA;
	kai->SIKA	= SI;

	w[1] = GetKS(1, &w[0]);

	return SendMsgMKO(shri.adr_r, 2, 0, 2, &w[0]);
}
//---------------------------------------------------------------------------------------
// =================== З А К Р Ы Т Ы Е  Ч Л Е Н - Ф У Н К Ц И И =====================
//---------------------------------------------------------------------------------------
// ===> ШАГИ АЛГОРИТМА ВХОЖДЕНИЯ В СИНХРОНИЗАЦИЮ
//---------------------------------------------------------------------------------------
// Отправка запроса на синхронизацию
//
DWORD MApplication::SyncStep0()
{
	WORD w[4];
	pReqInfo rec = (pReqInfo)&w[0];
	//===============
	// формирование и отправка по МКО пакета с Запросом на синхронизацию
	memset(&w[0], 0, 8);

	// заполнение 1-го слова данных
	rec->ZaprSinch.pSP    = 1;
	if (shri.pRegim == 1)	rec->ZaprSinch.pRegim = 0;
	else									rec->ZaprSinch.pRegim = shri.pRegim;
	rec->ZaprSinch.pSKPI  = 0;
	rec->ZaprSinch.pKPI   = 0;
	rec->ZaprSinch.NumKA  = shri.NumKA;
	rec->ZaprSinch.NumSI  = shri.NumSIKA;

	// заполнение 2-го слова данных
	if (shri.pRegim == 1)		rec->ZaprSinch.pRegim2 = 0;
	else										rec->ZaprSinch.pRegim2 = shri.pRegim;
	rec->ZaprSinch.NumKP   = shri.NumKP;
	rec->ZaprSinch.NumSI2  = shri.NumSIKP;
	rec->ZaprSinch.NumVxW1 = NumVxSync & 0x3F; /*shri.NumVx & 0x3F;*/

	// заполнение 3-го слова данных
	rec->ZaprSinch.NumVxW2 = (NumVxSync >> 6) & 0xFFFF; //(shri.NumVx >> 6) & 0xFFFF;

	// добавление слова с КС
	w[3] = GetKS(3, &w[0]);

	// вызов функции подготовки и выдачи сообщения по МКО
	return SendMsgMKO(shri.adr, 0x01, 0, 4, &w[0]);
}
//---------------------------------------------------------------------------
// Чтение синхропосылки
//
DWORD MApplication::SyncStep1()
{
	WORD	 wState = 0;
	QString  str;
	bool	 GetReport = false;
	DWORD	 res = 0;
	bool	 YesSCHZK;
	STATEMPSH state;
	WORD 	  CntRep = 500;
	//==============
	if (!shri.pRegim)		/*SleepAndProcessEvents(1);*/	SleepAndProcessEvents(10);     // Если режим ПК1
	else			        /*SleepAndProcessEvents(70);*/	SleepAndProcessEvents(1400);   // Если режим ПК2	 
	
	// проверка состояния и отправка сообщения чтения синхропосылки
	res = CheckStateAndSendMsg(PR_PSP, 0x01, 10);
	if (res) return res;

	// установка ожидания пупсов в ЦБК
	if (shri.CntrMKO)  // проверка донесения в ЦБК
	{
		WaitPups();
		if ((shri.pRegim != 2) && !shri.CntrKadr && shri.CntrMKO)
			WaitSCHBK();
		// зануление (на всякий случай) признаков получения квитанции и СЧБК
		shri.PrGetwState = 0;
		shri.PrGetSCHBK = 0;
	}

	// выдача в радиолинию (на КПРД)
	SendRV(&shri.SP[1]);

	if (shri.CntrMKO)  // проверка донесения в ЦБК
	{
		// ожидание получения донесения в ЦБК
		while (!shri.PrGetwState && CntRep)
		{
			;
			CntRep--;
			SleepAndProcessEvents(10);	
		}		
		if (!CntRep)
        {
			StopWaitPups();  // снятие ожидания квитанции
			toProtocol("========== ЦБК: Нет донесения на выдачу синхропосылки ========== ");
			if ((shri.pRegim != 2) && !shri.CntrKadr && shri.CntrMKO)
				StopWaitSCHBK();
			return 1;
		}          

		shri.PrGetwState = 0;	// зануление признака получения квитанции на МКО

		if (shri.pRegim == 1) // Если режим 1
		{
			if (shri.wState != 0x01)
			{
				str = QString("========== ЦБК: Ош.%1 - Отрицательная квитанция на выдачу синхропосылки ========== ")
							 .arg(shri.wState, 2, 16, QLatin1Char('0'));
				toProtocol(str);
				if (!shri.CntrKadr && shri.CntrMKO)
				{
					StopWaitSCHBK();
					shri.PrGetSCHBK = 0;	// зануление признака получения СЧБК на МКО
				}
				return 1;
			}
			else	
				toProtocol("==========  ЦБК: Получена квитанция \"Да СЧЗК\" ========== ");					
		}
		else				// Если режим 2
		{
			if (shri.wState != 0x02) // донесение "ДА СЧЗК" в режиме ПК2
			{
				str = QString("========== ЦБК: Ош.%1 - Отрицательная квитанция на выдачу синхропосылки ========== ")
							  .arg(shri.wState, 2, 16, QLatin1Char('0'));
				toProtocol(str);
				return 1;
			}
			else	
				toProtocol("========== ЦБК: Получена квитанция \"Да СЧЗК\" ========== ");	
		}
	}

	if (shri.CntrKadr)	    // если требуется контроль квитанции в кадре
    {
		#ifdef NoWorkMPR
		YesSCHZK = GetKvitSCHZK();		    // запрос полученной квитанции из кадра
		#else
		YesSCHZK = GetKvitSCHZK_MPR();     // запрос полученной квитанции к 14H737
		#endif

		if (!YesSCHZK)
		{
			toProtocol("========== Кадр: Получена квитанция \"Нет СЧЗК\" ========== ");
			return 1;
		}
		else	
			toProtocol("========== Кадр: Получена квитанция \"Да СЧЗК\" ========== ");					

    }

	// Если режим ПК1 - получение СЧБК 
	if (shri.pRegim != 2)
	{
		if (shri.CntrKadr)     // если требуется контроль квитанции в кадре
		{
		#ifdef NoWorkMPR
			GetSCHBK();	 			// запрос получения СЧБК из кадра
		#else
			GetSCHBK_MPR();			// запрос получения СЧБК к 14H737
		#endif
		}
		else if (shri.CntrMKO)
		{
			while (!shri.PrGetSCHBK && CntRep)
			{
				CntRep--;
				SleepAndProcessEvents(10);	
			}		
			if (!CntRep)
			{
				StopWaitSCHBK();  // снятие ожидания СЧБК
				toProtocol("========== ЦБК: Ошибка получения СЧБК ========== ");
				return 1;
			}
		}
		else
		{
			toProtocol("В запросе на синхронизацию в режиме ПК1 не указано откуда брать информацию о СЧБК");
			res = 1;
		}

		//toProtocol"Получена СЧБК");
	}

	// зачистка битов слова состояния
	memset(&state, 0, 2);
	state.pRSP = 1;
	res = ClearWState((WORD *)&state);        // задание на обнуление слова состояния

	return res;
}
//---------------------------------------------------------------------------
// Отправка синхропосылки
//
DWORD MApplication::SyncStep2()
{
	// формирование и отправка по МКО пакета с синхропосылкой
	return SendMsgMKO(shri.adr, 0x02, 0, 10, &shri.SP[0]);
}
//---------------------------------------------------------------------------
// Чтение состояния синхронизации
//
DWORD MApplication::SyncStep3()
{
	DWORD res;
	STATEMPSH state;
	//===============
	SleepAndProcessEvents(1); 		// истечение времени ожидания

	// проверка состояния и отправка сообщения чтения слова состояния синхропосылки
	res = CheckStateAndSendMsg(PR_RSSP, 0x02, 2);
	if (res) return res;

	memset(&state, 0, 2);
	state.pRSSP = 1;
	res = ClearWState((WORD *)&state);			// задание на обнуление слова состояния

	return res;
}
//---------------------------------------------------------------------------
// СЧБК
//
DWORD MApplication::SyncStep4()
{
	WORD w[3];
	//===============
	memcpy(&w[0], &shri.SCHBK[0], 4); // заполнение слов данных
	w[2] = GetKS(2, &w[0]);			      // добавление слова с КС
	
	// формирование и отправка по МКО пакета
	return SendMsgMKO(shri.adr, 0x03, 0,  3, &w[0]);
}
//---------------------------------------------------------------------------
// Чтение состояния СЧБК
//
DWORD MApplication::SyncStep5()
{
	DWORD res;
	STATEMPSH state;
	//===============
	/* SleepAndProcessEvents(70); */ SleepAndProcessEvents(1400);   // истечение времени ожидания

	// проверка состояния и отправка сообщения чтения слова состояния СЧБК
	res = CheckStateAndSendMsg(PR_RSSCHBK, 0x03, 2);
	if (res) return res;

	// зачистка битов слова состояния
	memset(&state, 0, 2);
	state.pRSSCHBK = 1;
	ClearWState((WORD *)&state);   // задание на обнуление слова состояния

	return 0;
}
//---------------------------------------------------------------------------
// Чтение состояния завершения синхронизации
//
DWORD MApplication::SyncStep6()
{
	DWORD  res;
	//===============
	/* SleepAndProcessEvents(70); */ SleepAndProcessEvents(1400);							// истечение времени ожидания

	// проверка состояния и отправка сообщения чтения состояния завершения синхронизации
	res = CheckStateAndSendMsg(PR_REndSync, 0x08, 5);
	if (res) return res;

	res = ClearWState((WORD *)&shri.State.state);    // задание на обнуление слова состояния
	shri.State.state = 0;
	return res;
}
//---------------------------------------------------------------------------------------
// ===> ШАГИ АЛГОРИТМА ВЫДАЧИ КПИ
//---------------------------------------------------------------------------------------
// Запрос на выдачу КПИ
//
DWORD MApplication::KPIStep0()
{
	WORD w[6];
	pReqInfo rec = (pReqInfo)&w[0];
	//===============
	// формирование и отправка по МКО пакета с запросом на выдачу КПИ
	memset(&w[0], 0, 12);
	shri.PrKPI = 1;

	// заполнение 1-го слова данных
	rec->ZaprNaKPI.pSP    = 0;                // признак синхронизации
	if (shri.pRegim == 1)	rec->ZaprNaKPI.pRegim = 0;
	else			        rec->ZaprNaKPI.pRegim = shri.pRegim;

	rec->ZaprNaKPI.pSKPI  = 1;               // признак передачи КПИ
	rec->ZaprNaKPI.pKPI   = shri.PrKPI;      // признак КПИ
	rec->ZaprNaKPI.NumKA  = shri.NumKA;
	rec->ZaprNaKPI.NumSI  = shri.NumSIKA;

	// заполнение 2-го и 3-го слов данных
	rec->ZaprNaKPI.KPI[0] =  shri.KPI[shri.CurWKPI] & 0xFFFF;
	rec->ZaprNaKPI.KPI[1] = (shri.KPI[shri.CurWKPI] >> 16) & 0xFFFF;

	// заполнение 4-го слова данных
	rec->ZaprNaKPI.SHTAT.pKPI1   = shri.PrKPI;         // признак КПИ
	rec->ZaprNaKPI.SHTAT.PVI     = shri.PVI;           // признак вида информации
	rec->ZaprNaKPI.SHTAT.NumVxW1 = shri.NumWD & 0x003F; 

	// заполнение 5-го слова данных
	rec->ZaprNaKPI.NumVxW2       = (shri.NumWD >> 6) & 0xFFFF;

	shri.NumWD++;

	// добавление слова с КС
	w[5] = GetKS(5, &w[0]);

	// вызов функции подготовки и выдачи сообщения по МКО
	return SendMsgMKO(shri.adr, 4, 0, 6, &w[0]);
}
//---------------------------------------------------------------------------
// Чтение ШКПИ
//
DWORD MApplication::KPIStep1()
{
	QString str;
	STATEMPSH state;
	DWORD res;
	bool YesKPI;
	WORD CntRep = 1500;
	//===============
	//	SleepAndProcessEvents(1); // истечение времени ожидания
	SleepAndProcessEvents(10); // истечение времени ожидания

	// проверка состояния и отправка сообщения 
	res = CheckStateAndSendMsg(PR_RSendSHKPI, 0x04, 10);
	if (res) return 1;

	// проверка признаков в слове состояния ШКПИ
	if (!shri.ShKPI.W1.pReadySHKPI) // проверка признака готовности ШКПИ
	{
		toProtocol("МПШ: В битах пол.ШКПИ содержится информация об ошибке формирования ШКПИ");
		return 1;
	}

	// зануление признаков получения квитанции и получения информации о выданной КПИ
	//shri.PrGetwState  = 0;
	//shri.PrGetKPI_MKO = 0;

	// если требуется контроль на МКО
	if (shri.CntrMKO)
		{
		WaitPups();		// установка ожидания ПУПСов

		if ((shri.PVI == KPI2_KS) || (shri.PVI == KPI2_IS))
			WaitKPI();	// установка ожидания КПИ
		}

	SendRV(&shri.wSHKPI[1]);  // Выдача сообщения по радиолинии

	// если требуется контроль на МКО
	if (shri.CntrMKO)
	{
		while (!shri.PrGetwState && CntRep)
		{
			CntRep--;
			SleepAndProcessEvents(10);
		}

		if (!CntRep) 
		{
			toProtocol("========== ЦБК: Нет донесения с квитанцией о выдаче КПИ ========== ");
			shri.PrError     = 1;
		}

		// проверка донесения в ЦБК
		if (((shri.wState == 0x03) && (shri.PVI == KPI1_V))  ||
			((shri.wState == 0x11) && (shri.PVI == KPI1_U))  ||
			((shri.wState == 0x03) && (shri.PVI == KPI1_P))  ||
			((shri.wState == 0x04) && (shri.PVI == KPI2_KS)) ||
			((shri.wState == 0x0F) && (shri.PVI == KPI2_IS)) ||
			((shri.wState == 21)   && (shri.PVI == RKN1)) ||
			 (shri.wState  == 22)  && (shri.PVI == RKN2))
		{

			toProtocol("========== ЦБК: Получена квитанция \"Да КПИ\" ==========");

			// если была выдача КПИ2 - проверка совпадения выданного слова КПИ и полученного ЦБК
			if ((shri.PVI == KPI2_KS) || (shri.PVI == KPI2_IS))
			{
				while (!shri.PrGetKPI_MKO && CntRep)
				{
					CntRep--;
					SleepAndProcessEvents(10);	
				}		
				if (!shri.PrGetKPI_MKO)
				{
					StopWaitKPI();  // снятие ожидания КПИ
					toProtocol("========== ЦБК: Ошибка получения информации о выданной КПИ ==========");
					shri.PrError = 1;
				}
				else
				{
					shri.PrError = CompareKPI();
					if (shri.PrError) toProtocol("========== ЦБК: Несовпадение принятой КПИ и исходной ==========");
					else			  toProtocol("========== ЦБК: Cовпадение принятой КПИ и исходной ==========");	
				}
			}		
		}
		else
		{
			// Если попали сюда - в донесении содержится информация об ошибке
			shri.PrError = 1;
			switch (shri.wState)
			{
				case 0x0C: str = QString("========== ЦБК: Ош.0x0C-нет КПИ (прием КПИ до синхронизации) ==========");                 break;
				case 0x0A: str = QString("========== ЦБК: Ош.0x0A-нет КПИ (ошибка поля 4) ==========");                              break;
				case 0x0B: str = QString("========== ЦБК: Ош.0x0B-нет КПИ (несоответствие проверочных знаков) ==========");          break;
				case 0x0E: str = QString("========== ЦБК: Ош.0x0E-нет КПИ (несоответствие контрольных разрядов КПИ) ==========");    break;
				case 0x10: str = QString("========== ЦБК: Ош.0x10-нет КПИ (нарушение интервала следования сигналов прерывания инф.сообщения при установл.синхронизации =========="); break;
				case 0x17: str = QString("========== ЦБК: Ош.0x17-нет КПИ (некорректный вид КПИ) ==========");            			 break;
				case 0x18: str = QString("========== ЦБК: Ош.0x18-нет КПИ (КПИ1-В до предварительной КПИ1-В) ==========");           break;
				case 0x19: str = QString("========== ЦБК: Ош.0x19-нет КПИ (запрет выдачи РКН2) ==========");            			 break;
				case 0x1A: str = QString("========== ЦБК: Ош.0x1A-нет КПИ (некорректная команда КПИ) ==========");            		 break;
				case 0x1B: str = QString("========== ЦБК: Ош.0x1B-нет КПИ (запрет стирания КИ) ==========");            			 break;
				case 0x1C: str = QString("========== ЦБК: Ош.0x1С-нет КПИ (КИ не стерлась) ==========");                             break;
				default:   str = QString("========== ЦБК: Ош.0x%02X-в донесении пришла неожидаемая информация ==========").arg(shri.wState, 2, 16, QLatin1Char('0'));
			}
			toProtocol(str);
		}
	}

	// запрос квитанции из Кадра
	if (!shri.PrError && shri.CntrKadr)
	{
		#ifdef NoWorkMPR
		YesKPI = GetKvitKPI();
		#else
		YesKPI = GetKvitKPI_MPR();
		#endif

		if (!YesKPI)
		{
			shri.PrError = 1;
			toProtocol(" ========== Кадр: Получена квитанция \"Нет КПИ\" ========== ");
		}
		else
			toProtocol(" ========== Кадр: Получена квитанция \"Да КПИ\" ========== ");
	}

	if (!shri.CntrMKO && !shri.CntrKadr)
		SleepAndProcessEvents(2000);			

	// зачистка битов слова состояния
	memset(&state, 0, 2);
	state.pRSendSHKPI = 1;
	return ClearWState((WORD *)&state);        // задание на обнуление слова состояния
}
//---------------------------------------------------------------------------
// Выдача ШКПИ
//
DWORD MApplication::KPIStep2()
{
	// формирование и отправка по МКО пакета с ШКПИ
	return SendMsgMKO(shri.adr, 0x05, 0, 10, (WORD *)&shri.ShKPI);
}
//---------------------------------------------------------------------------
// Чтение состояния передачи ШКПИ
//
DWORD MApplication::KPIStep3()
{
	STATEMPSH state;
	DWORD res;
	//===============
	SleepAndProcessEvents(70);			// истечение времени ожидания

	// проверка состояния и отправка сообщения чтения слова состояния ШКПИ
	res = CheckStateAndSendMsg(PR_RSSKPI, 0x05, 2);
	if (res) return res;

	memset(&state, 0, 2);
	state.pRSSKPI = 1;
	return ClearWState((WORD *)&state);        // задание на обнуление слова состояния
}
//---------------------------------------------------------------------------
// Чтение состояния преобразования КПИ
//
DWORD MApplication::KPIStep4()
{
	STATEMPSH state;
	DWORD res;
	//===============
	/* SleepAndProcessEvents(70); */ SleepAndProcessEvents(1400); // истечение времени ожидания

	// проверка состояния и отправка сообщения чтения слова состояния ШКПИ
	res = CheckStateAndSendMsg(PR_RSPrKPI, 0x09, 7);
	if (res) return res;
 
	// зачистка битов слова состояния
	memset(&state, 0, 2);
	state.pRSPrKPI = 1;
	ClearWState((WORD *)&state);        // задание на обнуление слова состояния

	return 0;
}
//---------------------------------------------------------------------------------------
// ===> ПРОЧИЕ ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
//---------------------------------------------------------------------------------------
// Функция выдачи сообщения по каналу МКО
//
DWORD MApplication::SendMsgMKO(BYTE adr, BYTE sadr, BYTE tr, BYTE count, WORD * w)
{
	bool res;
	BYTE NoOS = 2;
//	int os;
	QString txt;
	int max_tries = 1;
	int num_sleep_sec = 1;
	int flag = 0; /* флаг от Вовки */
	int mcsec = 0;
	//=================
	SleepAndProcessEvents(30/*40*/);

	try
		{
		if (!tr)    
			{
			res =  shri.cntr->send_data(adr, sadr, count, w);
			if(flag)
				res =  shri.cntr->send_data_cycle(adr, sadr, count, w, mcsec);
			PrintMsgMKO2(-1, adr, sadr, tr, count, w);
			}
		else	 
			{
			if (w)	
				{
				res =  shri.cntr->query_data(adr,sadr, count, w);
				PrintMsgMKO2(-1, adr, sadr, tr, count, w);
				if (!res)
					{
					res =  shri.cntr->query_data(adr,sadr, count, w);
					PrintMsgMKO2(-1, adr, sadr, tr, count, w);
					}
				}
			else	
				{
				res =  shri.cntr->query_data(adr,sadr, count, &shri.MKODATA[0]);
				PrintMsgMKO2(-1, adr, sadr, tr, count, &shri.MKODATA[0]);
				if (!res)
					{
						res =  shri.cntr->query_data(adr,sadr, count, &shri.MKODATA[0]);
						PrintMsgMKO2(-1, adr, sadr, tr, count, &shri.MKODATA[0]);
					}
				}
			}

		// проверка получения ОС
//		os = shri.cntr->get_last_swd();
//		if (os != OMNIBUS_INTERFACE::NO_SWD)			
//			return res_controller ? 0 : 1;

		if (res) return 0;
		else     return 1;
		}
	catch (std::exception &err)
	{
		if (w)
			PrintMsgMKO2(-1, adr, sadr, tr, count, w);
		else
			PrintMsgMKO2(-1, adr, sadr, tr, count, &shri.MKODATA[0]);

		toProtocol(QString("%1 - ошибка %2").arg(LastMsgMKO).arg(err.what()));
		return 99;
	}
}
//---------------------------------------------------------------------------
// Печать сообщения контроллера МКО
//
void MApplication::PrintMsgMKO2(int Err, BYTE adr, BYTE sadr, BYTE tr, BYTE count, WORD * w)
{
	QString txt = "";
	int os;
	//==============
	os = shri.cntr->get_last_swd();
	if (tr)	  
		txt = QString("МКО 2 КС 0x%1 прием с адреса %2/%3 %4 сл.").arg(shri.cntr->get_last_cwd(), 4, 16, QChar('0')).arg(adr,2,10, QLatin1Char('0')).arg(sadr,2,10, QLatin1Char('0')).arg(count,2,10, QLatin1Char('0'));
	else	  
		txt = QString("МКО 2 КС 0x%1 передача на адрес %2/%3 %4 сл.").arg(shri.cntr->get_last_cwd(), 4, 16, QChar('0')).arg(adr,2,10, QLatin1Char('0')).arg(sadr,2,10, QLatin1Char('0')).arg(count,2,10, QLatin1Char('0'));
	
	if (Err<0) 
	{
		txt += QString(" ОС 0x%1").arg(os, 4, 16, QLatin1Char('0'));
		for (int i = 0; i < count; i++)
		{
			if (i%16 == 0)
				txt += "\n";
			if (i%4 == 0)
				txt += "  ";
			txt += QString(" %1").arg(w[i], 4, 16, QLatin1Char('0'));
		}
	}
	else if (!Err)
	{
		txt += QString(" нет ОС%1 - ???").arg(os, 4, 16, QLatin1Char('0'));
	}
	else	
	{
		txt = QString("ош.сообщения - %1").arg(txt);
	}

	LastMsgMKO = txt;
	toLog(txt);
}
//---------------------------------------------------------------------------
// Установка ожидания ПУПСов
//
void MApplication::WaitPups()
{
	CW_MKO Adr732;
	//===============
	// зачистка признака получения квитанции и кода ошибки получения квитанции
	shri.PrGetwState = 0;

	// формирование КС
	Adr732.adr    = 2;
	Adr732.subAdr = 17;
	Adr732.tr     = 1;
	Adr732.count  = 15;

	SignalClass * signalObj = &SSignalClass::Instance();
	//QObject::connect(mon, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)), Qt::DirectConnection);
	signalObj->get_Monitor()->set_awaited_ks(Adr732.cw);   // установка ожидания сообщения
}
//---------------------------------------------------------------------------
// Установка ожидания КПИ
//
void MApplication::WaitKPI()
{
	CW_MKO Adr732;
	//===============
	// зачистка признак получения квитанции и кода ошибки получения квитанции
	shri.PrGetKPI_MKO = 0;

	// формирование КС
	Adr732.adr    = 2;
	Adr732.subAdr = 21;
	Adr732.tr     = 1;
	Adr732.count  = 2;

	SignalClass * signalObj = &SSignalClass::Instance();
	//QObject::connect(mon, SIGNAL(KSFound(int, int, QVariantList)), this, SLOT(slotWaitMsg(int, int, QVariantList)), Qt::DirectConnection);
	signalObj->get_Monitor()->set_awaited_ks(Adr732.cw);   // установка ожидания сообщения
}
//---------------------------------------------------------------------------
// Установка ожидания СЧБК
//
void MApplication::WaitSCHBK()
{
	CW_MKO Adr732;
	//===============
	// зачистка признака получения квитанции
	shri.PrGetSCHBK = 0;

	// формирование КС
	Adr732.adr    = 2;
	Adr732.subAdr = 21;
	Adr732.tr     = 0;
	Adr732.count  = 2;

	SignalClass * signalObj = &SSignalClass::Instance();
	signalObj->get_Monitor()->set_awaited_ks(Adr732.cw);   // установка ожидания сообщения
}
//---------------------------------------------------------------------------
// Снятие ожидания ПУПСов
//
void MApplication::StopWaitPups()
{
	CW_MKO Adr732;
	//===============
	// зачистка признака получения сообщения с КПИ
	shri.PrGetKPI_MKO = 0;

	// формирование КС
	Adr732.adr    = 2;
	Adr732.subAdr = 17;
	Adr732.tr     = 1;
	Adr732.count  = 15;

	SignalClass * signalObj = &SSignalClass::Instance();
	signalObj->get_Monitor()->clear_awaited_ks(Adr732.cw);						// снятие ожидания сообщения

	//if (!shri.PrVxSync) //  Если ожидания ПУПСов при вхождении в синхронизацию
	//{
	//	// если режим ПК2 или СЧБК из кадра или СЧБК уже получено - отсоединение слота
	//	if (shri.PrGetSCHBK || shri.CntrKadr || (shri.pRegim == 2))
	//		QObject::disconnect(mon, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)));
	//}
	//else				//  Если ожидания ПУПСов при выдаче КПИ
	//{
	//	// если выдано не КПИ2 или инф.о КПИ2 получено- отсоединение слота
	//	if (((shri.PVI != KPI2_KS) && (shri.PVI != KPI2_IS)) || shri.PrGetKPI_MKO)
	//		QObject::disconnect(mon, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)));
	//}

}
//---------------------------------------------------------------------------
// Снятие ожидания КПИ
//
void MApplication::StopWaitKPI()
{
	CW_MKO Adr732;
	//===============
	// зачистка признака получения СЧБК
	shri.PrGetSCHBK = 0;

	// формирование КС
	Adr732.adr    = 2;
	Adr732.subAdr = 21;
	Adr732.tr     = 1;
	Adr732.count  = 2;

	SignalClass * signalObj = &SSignalClass::Instance();
	signalObj->get_Monitor()->clear_awaited_ks(Adr732.cw);						// снятие ожидания сообщения
	//if (shri.PrGetwState)
	//	QObject::disconnect(mon, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)));
}
//---------------------------------------------------------------------------
// Снятие ожидания СЧБК
//
void MApplication::StopWaitSCHBK()
{
	CW_MKO Adr732;
	//===============
	// формирование КС
	Adr732.adr    = 2;
	Adr732.subAdr = 21;
	Adr732.tr     = 0;
	Adr732.count  = 2;

	SignalClass * signalObj = &SSignalClass::Instance();
	signalObj->get_Monitor()->clear_awaited_ks(Adr732.cw);					 // снятие ожидания сообщения
	//if (shri.PrGetwState)
	//	QObject::disconnect(mon, SIGNAL(KSFound(int, int, QVariantList, int)), this, SLOT(slotWaitMsg(int, int, QVariantList, int)));
}
//---------------------------------------------------------------------------
// Функция выдачи на радиолинию
//
void MApplication::SendRV(WORD * data)
{
	MApplication* m_app = static_cast<MApplication*>(this);
	DWORD * kpi = (DWORD *)data;
	m_app->VYDAT_KPI((int(kpi[0])), (int(kpi[1])), (int(kpi[2])), (int(kpi[3])));
}
//---------------------------------------------------------------------------
// Функция получения квитанции ДА/НЕТ СЧЗК
// возвращает: true  - квитанция "ДА СЧЗК"
//			   false - квитанция "НЕТ СЧЗК"
//
bool  MApplication::GetKvitSCHZK()
{
	return sync_frames.getData(SyncFramesClass::KVIT_SCHZK).toBool();
}
//---------------------------------------------------------------------------
// Функция получения квитанции на выдачу КПИ
// возвращает: true  - квитанция "ДА КПИ"
//			   false - квитанция "НЕТ КПИ"
//
bool MApplication::GetKvitKPI()
{
	return sync_frames.getData(SyncFramesClass::KVIT_KPI).toBool();
}
//---------------------------------------------------------------------------
// Функция получения СЧБК из кадра
//
bool  MApplication::GetSCHBK()
{
	DWORD dwSCHBK = (DWORD)(sync_frames.getData(SyncFramesClass::SCHBK).toULongLong());
	shri.SCHBK[0] = (WORD)(dwSCHBK >> 16);  // SCHBK & 0xFFFF;
	shri.SCHBK[1] = dwSCHBK & 0xFFFF;       // SCHBK >> 16;
	return true;
}
//---------------------------------------------------------------------------------------
// Функция получения квитанции ДА/НЕТ СЧЗК от МПР
//	 возвращает:  true  - квитанция "ДА СЧЗК"
//				  false - квитанция "НЕТ СЧЗК"
//
bool MApplication::GetKvitSCHZK_MPR()
{
	WORD		wd[3];
	PSTATEMPR	stateMPR =  (PSTATEMPR)&wd[0];
	bool		GetKvit = false;
	int			CntRep = 200;
	DWORD		res;
	KVITINF *	kvit;
	BYTE SubAdrs[3] = {0x09, 0x0A, 0x0B};
	BYTE SubAdr = SubAdrs[shri.RegimKadr];
	//====================
	// Отправка запроса чтения Слова Состояния
	while (CntRep &&  !GetKvit)
		{
		res = SendMsgMKO(shri.adr_r, 0x15, 1, 3, &wd[0]);
		if (!res)
			{
			switch(shri.RegimKadr)
				{
				case 0: // ВТФ	
					if (shri.stMPR.WState.pReadyKvitVTF)
						GetKvit = true;
					break;

				case 1: // ПИ15	
					if (shri.stMPR.WState.pReadyKvitPI15)
						GetKvit = true;
					break;

				case 2: // ПИ8	
					if (shri.stMPR.WState.pReadyKvitPI8)
						GetKvit = true;
					break;
				}
			}
		else 
			{
			throw std::exception("Ошибка получения Слова Состояния МПР");
			return false;
			}

		if (GetKvit)
			{
			res = SendMsgMKO(shri.adr_r, SubAdr, 1, 3, &wd[0]);
			if (res)
				{
				throw std::exception("Ошибка чтения квитанции от МПР");
				return false;
				}
			kvit = (KVITINF *)&wd[0];
			if		(kvit->YesSCHZK) return true;
			else if (kvit->NoSCHZK)  return false;
			}

		SleepAndProcessEvents(10);
		}

	throw std::exception("Ошибка получения квитанции от МПР за установленное время");
	return false;
}
//---------------------------------------------------------------------------------------
//	Функция получения квитанции на выдачу КПИ от МПР
//	 возвращает: true  - квитанция "ДА КПИ"
//				 false - квитанция "НЕТ КПИ"
//
bool MApplication::GetKvitKPI_MPR()
{
	WORD		wd[3];
	PSTATEMPR	stateMPR =  (PSTATEMPR)&wd[0];
	bool		GetKvit	 = false;
	int			CntRep	 = 200;
	DWORD		res;
	KVITINF *	kvit;
	BYTE SubAdrs[3] = {0x0B, 0x0A, 0x09};
	BYTE SubAdr = SubAdrs[shri.RegimKadr];
	//====================
	// Отправка запроса чтения Слова Состояния
	while (CntRep &&  !GetKvit)
		{
		res = SendMsgMKO(shri.adr_r, 0x15, 1, 3, &wd[0]);
		if (!res)
			{
			switch(shri.RegimKadr)
				{
				case 0: // ВТФ	
					if (shri.stMPR.WState.pReadyKvitVTF)
						GetKvit = true;
					break;

				case 1: // ПИ15	
					if (shri.stMPR.WState.pReadyKvitPI15)
						GetKvit = true;
					break;

				case 2: // ПИ8	
					if (shri.stMPR.WState.pReadyKvitPI8)
						GetKvit = true;
					break;
				}
			}
		else 
			{
			throw std::exception("Ошибка получения Слова Состояния МПР");
			return false;
			}

		if (GetKvit)
			{
			res = SendMsgMKO(shri.adr_r, SubAdr, 1, 3, &wd[0]);
			if (res)
				{
				throw std::exception("Ошибка чтения квитанции от МПР");
				return false;
				}
			kvit = (KVITINF *)&wd[0];
			if		(kvit->YesKPI) return true;
			else if (kvit->NoKPI)  return false;
			}

		SleepAndProcessEvents(10);
		}

	throw std::exception("Ошибка получения квитанции от МПР за установленное время");
	return false;
}
//---------------------------------------------------------------------------------------
// Функция получения СЧБК от МПР
//
bool MApplication::GetSCHBK_MPR()
{
	WORD wd[3];
	PSTATEMPR stateMPR =  (PSTATEMPR)&wd[0];
	bool GetSCHBK = false;
	int CntRep = 200;
	DWORD res;
	BYTE SubAdrs[3] = {0x08, 0x07, 0x06};
	BYTE SubAdr = SubAdrs[shri.RegimKadr];
	//====================
	// Отправка запроса чтения Слова Состояния
	while (CntRep && !GetSCHBK)
		{
		res = SendMsgMKO(shri.adr_r, 0x15, 1, 3, &wd[0]);
		if (!res)
			{
			switch(shri.RegimKadr)
				{
				case 0: // ВТФ	
					if (shri.stMPR.WState.pReadySCHBKVTF)
						GetSCHBK = true;
					break;

				case 1: // ПИ15	
					if (shri.stMPR.WState.pReadySCHBKPI15)
						GetSCHBK = true;
					break;

				case 2: // ПИ8	
					if (shri.stMPR.WState.pReadyKvitPI8)
						GetSCHBK = true;
					break;
				}
			}
		else 
			{
			throw std::exception("Ошибка получения Слова Состояния МПР");
			return false;
			}

		if (GetSCHBK)
			{
			res = SendMsgMKO(shri.adr_r, SubAdr, 1, 3, &shri.SCHBK[0]);
			if (res)
				{
				throw std::exception("Ошибка получения СЧБК от МПР");
				return false;
				}
			return true;
			}

		SleepAndProcessEvents(10);
		}

	throw std::exception("Ошибка получения квитанции от МПР за установленное время");
	return false;
}
//---------------------------------------------------------------------------------------
// событие получения ПУПСа
//
void MApplication::evWaitPUPS(int KS, int chan, QVariantList data)
{	
	BYTE dt[4];
	WORD wdata[32]; 
	int i, count = KS & 0x1f;
	//========================
	try
	{
		if (!data.count())
		{
			toProtocol(QString("=== ОШИБКА ОЖИДАНИЯ ПУПСов! ВОЗМОЖНО НЕТ ОС ==="));
			return;
		}	
		if (!count) count  = 32;
		if (data.count() < count) count = data.count();
		for (i = 0; i < count; i++)
			wdata[i] = data.at(i).toUInt();

		dt[0] = wdata[5] & 0x1f;
		dt[1] = wdata[6] & 0x1f;
		dt[2] = wdata[7] & 0x1f;
		dt[3] = wdata[8] & 0x1f;

		if (dt[0] || dt[1] || dt[2] || dt[3])
		{
			if ((dt[0] != 19) && (dt[1] != 19) && (dt[2] != 19) && (dt[3] != 19) && ((wdata[10] & 0x1F) != 0x13))
			{
				StopWaitPups();							// останов отслеживания ПУПСов
				shri.wState        = wdata[10] & 0x1F;	// сохранение донесения 
				shri.PrGetwState   = 1;					// установка признака получения донесения
				toLog(QString("Зафиксирован ПУПС %1").arg(shri.wState));
			}
		 }
	}
	catch (...)
	{
		toProtocol(QString("=== ОШИБКА ОЖИДАНИЯ ПУПСов! ВОЗМОЖНО НЕТ ОС ==="));
	}
}
//---------------------------------------------------------------------------
// событие получения КПИ
//
void MApplication::evGetKPI(int KS, int chan, QVariantList data)
{	
	StopWaitKPI();			// останов отслеживания КПИ

	shri.KPI_MKO[0] = data.at(0).toUInt();
	shri.KPI_MKO[1] = data.at(1).toUInt();

	shri.PrGetKPI_MKO = 1;	// установка признака получения КПИ
} 
//---------------------------------------------------------------------------
// событие получения СЧБК
//
void MApplication::evGetSCHBK(int KS, int chan, QVariantList data)
{	
	StopWaitSCHBK();		// останов отслеживания СЧБК
	
	shri.SCHBK[0] = data.at(0).toUInt();
	shri.SCHBK[1] = data.at(1).toUInt();

	shri.PrGetSCHBK	 = 1;	// установка признака получения СЧБК
}
//---------------------------------------------------------------------------
// Функция подсчета КС
//
WORD MApplication::GetKS(WORD CntW, WORD * wd)
{
	DWORD i, KS = 0, KS1 = 0;

	for (i = 0; i < (DWORD)CntW; i++)
	{
		KS += wd[i];
		if (KS > 65534)  KS -= 65535;

		KS1 += KS;
		if (KS1 > 65534) KS1 -= 65535;
	}

	return ~(WORD)KS1;
}
//---------------------------------------------------------------------------
// функция проверки КС
//
bool MApplication::CheckKS(WORD * wd, WORD Len, WORD * KS)
{
	DWORD i, KS0 = 0, KS1 = 0;

	for (i = 0; i < (DWORD)Len; i++)
	{
		KS0 += wd[i];
		if (KS0 > 65534) KS0 -= 65535;

		KS1 += KS0;
		if (KS1 > 65534) KS1 -= 65535;
	}

	if (~(WORD)KS1^*(KS)) return false;

	return true;
}
//---------------------------------------------------------------------------------------
// Сравнение полученной КПИ и исходной
//
DWORD MApplication::CompareKPI()
{
	DWORD res = 0;
	//================
	res = shri.KPI_MKO[1];
	res = res << 16;
	res += shri.KPI_MKO[0];

	if (res != shri.KPI[shri.CurWKPI])
	{
		MApplication::toProtocol("ЦБК: Несовпадение полученного слова КПИ и исходного");
		return 1;
	}

	return 0;
}
//---------------------------------------------------------------------------------------
// Функция зачистки битов слова состояния 14Н736
//
DWORD MApplication::ClearWState(WORD * w)
{
	DWORD res;
	WORD data[2];
	//===============
	data[0] = w[0];
	data[1] =  GetKS(1, &w[0]);
	res =  SendMsgMKO(shri.adr, 21, 0, 2, &data[0]);
	if (res) return res;


	int CntRep = 3;
	//===============
	while (CntRep)
	{
		// чтение слова состояния (21 п/а)
		res = ReadWState();
		if (res) return res;
		if ((shri.State.state & w[0]) == 0)
			return 0;
		CntRep--;
	}
	// проверка битов слова состояния
	return 1; // формирование сообщения на чтение 21 п/а
}
//---------------------------------------------------------------------------
// Функция чтения слова состояния 14Н736
//
DWORD MApplication::ReadWState()
{
	DWORD res = 0;
	int CntRep = 3;
	//===============
	// чтение слова состояния (21 п/а)
	while (CntRep)
	{
		SleepAndProcessEvents(Zad);

	 // вызов функции подготовки и выдачи сообщения по МКО
		res = SendMsgMKO(shri.adr, 21, 1, 1, &shri.State.state);
		if (!res) break;
		CntRep--;
 	}
	return res;
}
//---------------------------------------------------------------------------
// Функция проверки слова состояния и отправки сообщения
//
DWORD MApplication::CheckStateAndSendMsg(WORD priznak, BYTE subadr, BYTE count)
{
	DWORD res;
	int CntRep = 3;
	//===============
	while (CntRep)
	{
		// чтение слова состояния (21 п/а)
		res = ReadWState();
		if (!res) break;
		CntRep--;
	}

	if (shri.State.pMinRezHandlerInf || !(shri.State.state & priznak))
	{
		if (shri.State.pMinRezHandlerInf)
			toProtocol("МПШ: Признак отрицательного результата обработки информации МПШ");
		else
			toProtocol("МПШ: Отсутствие ожидаемых признаков в слове состояния МПШ");

	//      CmdSH.IsCriticErr = 1;
		ClearWState((WORD *)&shri.State);
		return 1;
	}

	// отправка сообщения чтения
	return SendMsgMKO(shri.adr, subadr, 1, count, 0);
}

//---------------------------------------------------------------------------
// ============ Р Е А Л И З А Ц И Я   С Л О Т О В ============ 
//---------------------------------------------------------------------------
// слот получения сообщения
//
void MApplication::slotWaitMsg(int KS, int chan, QVariantList data, int os)
{
	CW_MKO cw;
	//=================
	cw.cw = KS;
	if ((cw.adr == 2) && (cw.subAdr == 17) && cw.tr && (data.length() > 9))
	{
		toLog(QString("МПШ: Зафиксировано чтение ПУПС. КС 0x%1 ПУПС 0x%2").arg(KS, 4, 16, QChar('0')).arg(data.at(10).toUInt()&0x1F, 2, 16, QChar('0')));
		evWaitPUPS(KS, chan, data);
	}
	else if ((cw.adr == 2) && (cw.subAdr == 21) && cw.tr && (data.length() > 1))
	{
		toLog(QString("МПШ: Зафиксировано чтение КПИ. КС 0x%1 КПИ 0x%2%3").arg(KS, 4, 16, QChar('0')).arg(data.at(0).toUInt(), 4, 16, QChar('0')).arg(data.at(1).toUInt(), 4, 16, QChar('0')));
		evGetKPI(KS, chan, data);
	}
	else if ((cw.adr == 2) && (cw.subAdr == 21) && !cw.tr && (data.length() > 1))
	{
		toLog(QString("МПШ: Зафиксирована запись СЧБК. КС 0x%1 СЧБК 0x%2%3").arg(KS, 4, 16, QChar('0')).arg(data.at(0).toUInt(), 4, 16, QChar('0')).arg(data.at(1).toUInt(), 4, 16, QChar('0')));
		evGetSCHBK(KS, chan, data);
	}
}
//---------------------------------------------------------------------------
// слот получения информации о подаче питания
//
void MApplication::slotIBEPIncl()
{
	shri.NumVx = 0;    // обнуление счетчика вхождения в синхронизацию
}
//---------------------------------------------------------------------------
