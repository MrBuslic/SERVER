#include "application.h"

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
//shri.PrMPSHin = 0;		// признак подключения МПШ
//shri.PrMPRin  = 0;		// признак подключения МПР
//shri.PrVxSync = 0;		// признак вхождения в синхронизацию

shri.module = &SSHRModule::Instance();

// подготовка контроллера МКО к работе
if (!shri.cntr)
	{
	shri.card    = new OMNIBUS_INTERFACE(CARD_2, CORE_1);
	shri.cntr    = shri.card->addController(CHANNEL_1, true);
	shri.cntr->set_bus(IsRezerve);
	}

if (KR)  shri.adr = Adr14H736_KR2;
else     shri.adr = Adr14H736_KR1;

// запись в линии включения 14H736 и проверка подстверждения включения
shri.module->InOutDevice(true, KR, true);			// запись в линии 
if (shri.module->CntrInOutDevice(true, KR, true))	// чтение состояния линий
	{
	shri.NumKR	   = KR;
	shri.PrMPSHin   = 1;
	return true;
	}	

return false;
}
//---------------------------------------------------------------------------------------
// подключение 14Н737
//
int MApplication::Init14H737(int KR, int MKO, int FK)
{
if (KR)		shri.adr_r = Adr14H737_KR2;
else		shri.adr_r = Adr14H737_KR1;

// запись в линии включения 14H737 и проверка подстверждения включения
shri.module->InOutDevice(false, KR, true);			// запись в линии 
if (shri.module->CntrInOutDevice(false, KR, true))	// чтение состояния линий
	{
	shri.NumKR_R   = KR;
	shri.PrMPRin   = 1;
	return true;
	}	

return false;
}
//---------------------------------------------------------------------------------------
// отключение 14Н736
//
int MApplication::DeInit14H736()
{
// завершение сеанса связи
EndSeanSv_PUOP(); 

// освобождение объекта контроллера
if (shri.card)
	{
	if (shri.cntr) shri.card->removeController(CHANNEL_1, true);
	delete shri.card;
	shri.cntr = NULL;
	shri.card = NULL;
	}

// запись в линии выключения 14H736 и проверка подстверждения включения
shri.module->InOutDevice(true, shri.NumKR, false);			// запись в линии 
if (shri.module->CntrInOutDevice(true, shri.NumKR, false))	// чтение состояния линий
	{
	// зачистка информации
	shri.PrVxSync = 0;	
	shri.NumKR    = 0;
	shri.PrMPSHin = 0;
	return true;
	}	

return false;
}
//---------------------------------------------------------------------------------------
// отключение 14Н737
//
int MApplication::DeInit14H737()
{
//БЛОКИРОВКА РАБОТЫ С КАНАЛОМ МКО

// запись в линии выключения 14H736 и проверка подстверждения включения
shri.module->InOutDevice(false, shri.NumKR_R, false);			// запись в линии 
if (shri.module->CntrInOutDevice(false, shri.NumKR_R, false))	// чтение состояния линий
	{
	// зачистка информации
	shri.NumKR_R    = 0;
	shri.PrMPRin	= 0;
	return true;
	}	

return false;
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
	return false;
	}

shri.NumKA		= KA;		// номер КА
shri.NumSIKA	= SI;		// номер СИ КА
shri.pRegim		= PK;		// режим
shri.NumKP		= KP;		// номер КП
shri.NumSIKP	= SI;		// номер СИ КП
shri.CntrKadr	= KKK;      // признак контроля донесения в кадре
shri.CntrMKO	= KD;       // признак контроля донесения на МКО

shri.PrVxSync  = 0;

if (SyncStep0()) return 1;
if (SyncStep1()) return 1;
if (SyncStep2()) return 1;
if (SyncStep3()) return 1;
if (shri.pRegim != 2) // Если режим 1
	{
	if (SyncStep4()) return 1;
	if (SyncStep5()) return 1;
	}
if (SyncStep6()) return 1;

shri.PrVxSync  = 1; // установка признака вхождения в синхронизацию
shri.NumWD     = 1; // обнуление текущего слова данных КПИ при данном вхождении в синхронизацию

return 0;
}
//---------------------------------------------------------------------------------------
// Функция "Выдать КПИ МЦА"
//	KANAL	- канал выдачи КПИ (не используется)
//	KD		- признак необходимости контроля донесения 
//	VI		- признак вида информации
//	CHSKPI	- число слов КПИ
//  RKN		- признак РКН
//	PKPI2	- признак модификации КПИ2
//	KPI1	- слова КПИ
//
int MApplication::VYDAT_KPI_MCA_PUOP(int KANAL, int KD, int VI, int CHSKPI, 
                          int RKN, int PKPI2, QVariantList KPI1)
{
WORD mPVI[] = {KPI1_U, KPI1_P, KPI1_V, RKN1, KPI2_KS, KPI2_IS, RKN2};
//==============================================================
if (!shri.PrMPSHin)
    {
    toProtocol("Попытка выдать КПИ по ВЧ при отключенном МПШ");
    return false;
    }

if (!shri.PrVxSync)
    {
    toProtocol("Попытка выдать КПИ по ВЧ до вхождения в синхронизацию");
    return false;
    }

if (CHSKPI < KPI1.count())
    {
    toProtocol("Число реально переданных слов КПИ не соответствует заявленному");
    return false;
    }

shri.PrError   = 0;	//	снятие признака ошибки

// перенос входных данных
std::vector<DWORD> kpi_buf(KPI1.count());
std::transform(KPI1.begin(), KPI1.end(), kpi_buf.begin(), [](const QVariant& val) {	return val.toInt(); });
std::copy(kpi_buf.begin(), kpi_buf.end(), shri.KPI);

shri.PrRCN     = RKN;
shri.PrKPI     = PKPI2;
shri.PVI       = mPVI[VI];
shri.CntrMKO   = KD;

// цикл по всем словам КПИ
for (shri.CurWKPI = 0; (int)shri.CurWKPI < CHSKPI; shri.CurWKPI++)
    {
    shri.Step = 0;
    while (shri.Step < 5)
        {
///        KPIFunc[Step]();
        if (shri.PrKritErr) return false;
        }
    if (shri.PrError) return false;
    }

return true;
}
//---------------------------------------------------------------------------------------
// Функция "Завершение сеанса связи"
//
DWORD MApplication::EndSeanSv_PUOP()
{
WORD w[2];
DWORD res;
//===============
// Запрос  завершения сеанса связи
//---------------------------------
w[0] = 0xF5F5;          // заполнение 1-го слова данных
w[1] = GetKS(1, &w[0]); // добавление слова с КС
if (SendMsgMKO(shri.adr, 0x06, 0, 2, &w[0])) return 1;

// Чтение состояния завершения сеанса связи
//-----------------------------------------
Sleep(1);               // истечение времени ожидания

res = ReadWState();     // формирование сообщения на чтение 21 п/а
if (shri.State.pREndSeanceConn)
	if (SendMsgMKO(shri.adr, 0x06, 1, 2, &shri.State.state)) return 1;
ClearWState((WORD *)&shri.State);		// зачистка битов слова состояния

// запрос получения состояния устройства
w[0] = 0xA5A5;
w[1] = GetKS(1, &w[0]);
if (SendMsgMKO(shri.adr, 0x07, 0, 2, &w[0])) return 1;
ReadWState();         // формирование сообщения на чтение 21 п/а

// чтение состояния устройства
if (shri.State.pRS14H736)
    SendMsgMKO(shri.adr, 0x07, 1, 2, &shri.State.state);
ClearWState((WORD *)&shri.State);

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
memset(&w[0], 0, 2);

switch (REZHIM)
  {
  case 0: regimi->VTF = 1;  break;
  case 1: regimi->PI15 = 1; break;
  case 2: regimi->PI8 = 1;  break;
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
       SIKA:4,		// СИ КА
       rezerve:8;	// резерв
  } KAINFO, * PKAINFO;

PKAINFO kai = (PKAINFO)&w[0];
//==============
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
else			        rec->ZaprSinch.pRegim = shri.pRegim;
rec->ZaprSinch.pSKPI  = 0;
rec->ZaprSinch.pKPI   = 0;
rec->ZaprSinch.NumKA  = shri.NumKA;
rec->ZaprSinch.NumSI  = shri.NumSIKA;

// заполнение 2-го слова данных
if (shri.pRegim == 1)  rec->ZaprSinch.pRegim2 = 0;
else			       rec->ZaprSinch.pRegim2 = shri.pRegim;
rec->ZaprSinch.NumKP   = shri.NumKP;
rec->ZaprSinch.NumSI2  = shri.NumSIKP;
rec->ZaprSinch.NumVxW1 = shri.NumVx & 0x3F;

// заполнение 3-го слова данных
rec->ZaprSinch.NumVxW2 = (shri.NumVx >> 6) & 0xFFFF;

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
WORD 	  CntRep = 300;
//==============
if (!shri.pRegim)   Sleep(1);   // Если режим 1
else			    Sleep(70);  // Если режим 2	  

// проверка состояния и отправка сообщения чтения синхропосылки
res = CheckStateAndSendMsg(shri.State.pRSSP, 0x01, 10);
if (res) return res;

// установка ожидания пупсов в ЦБК
if (shri.CntrMKO)  // проверка донесения в ЦБК
	{
    WaitPups();
	if ((shri.pRegim != 2) && !shri.CntrKadr && shri.CntrMKO)
		WaitSCHBK();
	}

// выдача в радиолинию (на КПРД)
SendRV(&shri.SP[1]);

if (shri.CntrMKO)  // проверка донесения в ЦБК
	{
	// ожидание получения донесения в ЦБК
	while (!shri.PrGetwState && CntRep)
		{
		CntRep--;
		Sleep(10);	
		}		
	if (!CntRep)
        {
        StopWaitPups();  // снятие ожидания квитанции
        toProtocol("ЦБК: Нет донесения в ЦБК");
		if ((shri.pRegim != 2) && !shri.CntrKadr && shri.CntrMKO)
			StopWaitSCHBK();
        return 1;
		}
		                                  
    if (shri.pRegim == 1) // Если режим 1
		{
		if (wState != 0x01)
			{
            str = QString("Ош.%1 - Отрицательная квитанция на выдачу синхропосылки")
                         .arg(wState, 2, 16, QLatin1Char('0'));
			toProtocol(str);
			if (!shri.CntrKadr && shri.CntrMKO)
				StopWaitSCHBK();
			return 1;
			}
		}
    else				// Если режим 2
		{
		if (wState != 0x02) // донесение "ДА СЧЗК" в режиме ПК2
			{
            str = QString("Ош.%1 - Отрицательная квитанция на выдачу синхропосылки")
                          .arg(wState, 2, 16, QLatin1Char('0'));
            toProtocol(str);
			return 1;
			}
		}
	}

if (shri.CntrKadr)	    // если требуется контроль квитанции в кадре
    {
    YesSCHZK = GetKvitSCHZK();     // отправка запроса о полученной квитанции
    if (!YesSCHZK)
        {
        toProtocol("МПР: Нет СЧЗК");
        return 1;
        }
    }

// Если режим ПК2 - получение ответа о выдаче КПИ на КПРД
if (shri.pRegim != 2)
    {
    if (shri.CntrKadr)     // если требуется контроль квитанции в кадре
        GetSCHBK();			// отправка запроса о полученном СЧБК
    else if (shri.CntrMKO)
		{
		while (!shri.PrGetSCHBK && CntRep)
			{
			CntRep--;
			Sleep(10);	
			}		
		if (!CntRep)
			{
			StopWaitSCHBK();  // снятие ожидания СЧБК
			toProtocol("ЦБК: Ошибка получения СЧБК");
			return 1;
			}
		}
    else
        {
        toProtocol("В запросе на синхронизацию в режиме ПК1 не указано откуда брать информацию о СЧБК");
        res = 1;
        }
	}

// зачистка битов слова состояния
memset(&state, 0, 2);
state.pRSP = 1;
ClearWState((WORD *)&state);        // задание на обнуление слова состояния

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
Sleep(1); 		// истечение времени ожидания

// проверка состояния и отправка сообщения чтения слова состояния синхропосылки
res = CheckStateAndSendMsg(shri.State.pRSSP, 0x02, 2);
if (res) return res;

memset(&state, 0, 2);
state.pRSSP = 1;
ClearWState((WORD *)&state);			// задание на обнуление слова состояния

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
w[2] = GetKS(2, &w[0]);			  // добавление слова с КС
	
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
Sleep(70);   // истечение времени ожидания

// проверка состояния и отправка сообщения чтения слова состояния СЧБК
res = CheckStateAndSendMsg(shri.State.pRSSCHBK, 0x03, 2);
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
Sleep(70);							// истечение времени ожидания

// проверка состояния и отправка сообщения чтения состояния завершения синхронизации
res = CheckStateAndSendMsg(shri.State.pREndSync, 0x08, 5);
if (res) return res;

res = ClearWState((WORD *)&shri.State);    // задание на обнуление слова состояния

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

// заполнение 1-го слова данных
rec->ZaprNaKPI.pSP    = 0;                // признак синхронизации
if (shri.pRegim == 1)	rec->ZaprNaKPI.pRegim = 0;
else			        rec->ZaprNaKPI.pRegim = shri.pRegim;

rec->ZaprNaKPI.pSKPI  = 1;                // признак передачи КПИ
rec->ZaprNaKPI.pKPI   = shri.PrKPI;      // признак КПИ
rec->ZaprNaKPI.NumKA  = shri.NumKA;
rec->ZaprNaKPI.NumSI  = shri.NumSIKA;

// заполнение 2-го и 3-го слов данных
rec->ZaprNaKPI.KPI[0] =  shri.KPI[shri.CurWKPI] & 0xFFFF;
rec->ZaprNaKPI.KPI[1] = (shri.KPI[shri.CurWKPI] >> 16) & 0xFFFF;

// заполнение 4-го слова данных
rec->ZaprNaKPI.SHTAT.pKPI1   = shri.PrKPI;         // признак КПИ
rec->ZaprNaKPI.SHTAT.PVI     = shri.PVI;           // признак вида информации
rec->ZaprNaKPI.SHTAT.NumVxW1 = shri.NumWD & 0x003F;//CmdSH.NumWD & 0x003F;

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
WORD CntRep = 300;
//===============
Sleep(1); // истечение времени ожидания

// проверка состояния и отправка сообщения 
res = CheckStateAndSendMsg(shri.State.pRSendSHKPI, 0x04, 10);
if (res) return res;

// проверка признаков в слове состояния ШКПИ
if (!shri.ShKPI.W1.pReadySHKPI) // проверка признака готовности ШКПИ
      {
      shri.PrError     = 1;
      shri.PrKritErr   = 1;
      toProtocol("МПШ: В битах пол.ШКПИ содержится информация об ошибке формирования ШКПИ");
      return 1;
      }

// если требуется контроль на МКО
if (shri.CntrMKO)
	WaitPups(); // установка ожидания ПУПСов

SendRV(&shri.wSHKPI[1]);  // Выдача сообщения по радиолинии

// если требуется контроль на МКО
if (shri.CntrMKO)
	{
    while (!shri.PrGetwState && CntRep)
        {
        CntRep--;
        Sleep(10);
        }

    if (!CntRep)
        shri.PrError     = 1;

	// проверка донесения в ЦБК
    if (((shri.wState == 0x03) && (shri.PVI == KPI1_V))  ||
        ((shri.wState == 0x11) && (shri.PVI == KPI1_U))  ||
        ((shri.wState == 0x03) && (shri.PVI == KPI1_P))  ||
        ((shri.wState == 0x04) && (shri.PVI == KPI2_KS)) ||
        ((shri.wState == 0x0F) && (shri.PVI == KPI2_IS)) ||
        ((shri.wState == 21)   && (shri.PVI == RKN1)) ||
         (shri.wState  == 22)  && (shri.PVI == RKN2))
        {
        // если была выдача КПИ - проверка совпадения выданного слова КПИ и полученного ЦБК
        if ((shri.PVI == 0x12D) || (shri.PVI == 0x0B1))
          {
		  shri.PrError = CompareKPI();
          }		
		}
	else
		{
		// Если попали сюда - в донесении содержится информация об ошибке
        shri.PrError = 1;
		switch (shri.wState)
			{
            case 0x0C: str = QString("Ош.0x0C - нет КПИ (прием КПИ до синхронизации)");                 break;
            case 0x0A: str = QString("Ош.0x0A - нет КПИ (ошибка поля 4)");                              break;
            case 0x0B: str = QString("Ош.0x0B - нет КПИ (несоответствие проверочных знаков)");          break;
            case 0x0E: str = QString("Ош.0x0E - нет КПИ (несоответствие контрольных разрядов КПИ)");    break;
            case 0x10: str = QString("Ош.0x10 - нет КПИ (нарушение интервала следования сигналов прерывания инф.сообщения при установленной синхронизации"); break;
            case 0x17: str = QString("Ош.0x17 - нет КПИ (некорректный вид КПИ)");            			break;
            case 0x18: str = QString("Ош.0x18 - нет КПИ (КПИ1-В до предварительной КПИ1-В)");           break;
            case 0x19: str = QString("Ош.0x19 - нет КПИ (запрет выдачи РКН2)");            				break;
            case 0x1A: str = QString("Ош.0x1A - нет КПИ (некорректная команда КПИ)");            		break;
            case 0x1B: str = QString("Ош.0x1B - нет КПИ (запрет стирания КИ)");            				break;
            case 0x1C: str = QString("Ош.0x1С - нет КПИ (КИ не стерлась)");                             break;
            default:   str = QString("Ош.0x%02X - в донесении пришла неожидаемая информация").arg(shri.wState, 2, 16, QLatin1Char('0'));
			}
		toProtocol(str);
		}
	}

  // запрос квитанции от МПР
  if (!shri.PrError && shri.CntrKadr)
        {
        YesKPI = GetKvitKPI();
        if (!YesKPI)
	        {
            shri.PrError = 1;
            toProtocol("МПР: Нет КПИ");
			}		
        }

// зачистка битов слова состояния
memset(&state, 0, 2);
state.pRSendSHKPI = 1;
ClearWState((WORD *)&state);        // задание на обнуление слова состояния

return 0;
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
Sleep(70);			// истечение времени ожидания

// проверка состояния и отправка сообщения чтения слова состояния ШКПИ
res = CheckStateAndSendMsg(shri.State.pRSSKPI, 0x05, 2);
if (res) return res;

memset(&state, 0, 2);
state.pRSSKPI = 1;
ClearWState((WORD *)&state);        // задание на обнуление слова состояния

return 0;
}
//---------------------------------------------------------------------------
// Чтение состояния преобразования КПИ
//
DWORD MApplication::KPIStep4()
{
STATEMPSH state;
DWORD res;
//===============
Sleep(70); // истечение времени ожидания

// проверка состояния и отправка сообщения чтения слова состояния ШКПИ
res = CheckStateAndSendMsg(shri.State.pRSPrKPI, 0x09, 7);
if (res) return res;
 
// зачистка битов слова состояния
memset(&state, 0, 2);
state.pRSPrKPI = 1;
ClearWState((WORD *)&state);        // задание на обнуление слова состояния

shri.CurWKPI++;

return 0;
}
//---------------------------------------------------------------------------
// ===> ФУНКЦИИ УПРАВЛЕНИЯ ВКЛ/ОТКЛ 14Н736/14Н737
//---------------------------------------------------------------------------------------
// Функция выдачи команды управления устройством
//
int MApplication::Cntr14H736(BYTE NumKR, BYTE IndCmd, BYTE Set)
{
//int NumLine_KR1[] = {SIGN_BLOCK_1, SIGN_INCLUDE_1, SIGN_CONNECT_1, SIGN_WORK_FK_1, SIGN_WORK_1};
//int NumLine_KR2[] = {SIGN_BLOCK_2, SIGN_INCLUDE_2, SIGN_CONNECT_2, SIGN_WORK_FK_2, SIGN_WORK_2};

//int Line = (NumKR)? NumLine_KR2[IndCmd] : NumLine_KR1[IndCmd];

return 0;
}
//---------------------------------------------------------------------------------------
// чтение состояния линий 14Н736
//
int MApplication::RdAllCntr14H736()
{
/*
// маска чтения информации
__int64 maska = SIGN_READY_CU_1    | SIGN_SET_BLOCK_1   | SIGN_SET_INCLUDE_1 | 
				SIGN_SET_CONNECT_1 | SIGN_SET_WORK_FK_1	| SIGN_SET_WORK_1    | SIGN_PSP_1 |
				SIGN_READY_CU_2    | SIGN_SET_BLOCK_2   | SIGN_SET_INCLUDE_2 | 
				SIGN_SET_CONNECT_2 | SIGN_SET_WORK_FK_2	| SIGN_SET_WORK_2    | SIGN_PSP_2 ;
*/

return 0;
}
//---------------------------------------------------------------------------------------
// Функция выдачи команды управления устройством
//
int MApplication::Cntr14H737(BYTE NumKR, BYTE IndCmd, BYTE Set)
{
/*
int NumLine_KR1[] = {SIGN_R_BLOCK_1, SIGN_R_INCLUDE_1, SIGN_R_CONNECT_1, SIGN_R_WORK_1};
int NumLine_KR1[] = {SIGN_R_BLOCK_2, SIGN_R_INCLUDE_2, SIGN_R_CONNECT_2, SIGN_R_WORK_2};

int Line = (NumKR)? NumLine_KR2[IndCmd] : NumLine_KR1[IndCmd];
*/
return 0;
}
//---------------------------------------------------------------------------------------
// чтение состояния линий 14Н737
//
int MApplication::RdAllCntr14H737()
{
/*
// маска чтения информации
__int64 maska = SIGN_R_READY_CU_1    | SIGN_R_SET_BLOCK_1 | SIGN_R_SET_INCLUDE_1 | 
				SIGN_R_SET_CONNECT_1 | SIGN_R_SET_OK_1	  | SIGN_R_SET_WORK_1    |
				SIGN_R_READY_CU_2    | SIGN_R_SET_BLOCK_2 | SIGN_R_SET_INCLUDE_2 | 
				SIGN_R_SET_CONNECT_2 | SIGN_R_SET_OK_2	  | SIGN_R_SET_WORK_2;
*/
return 0;
}
//---------------------------------------------------------------------------------------
// Функция освобождения контроллера МКО 
//
DWORD MApplication::FreeMKO2()
{
if (shri.card)
	{
	if (shri.cntr) shri.card->removeController(CHANNEL_1, true);
	delete shri.card;
	shri.cntr = NULL;
	shri.card = NULL;
	}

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
//=================
if (!tr)    res =  shri.cntr->send_data(adr, sadr, count, w);
else	 
	{
	if (w)	res =  shri.cntr->query_data(adr,sadr, count, w);
	else	res =  shri.cntr->query_data(adr,sadr, count, &shri.MKODATA[0]);
	}

return res;
}
//---------------------------------------------------------------------------
// Установка ожидания ПУПСов
//
void MApplication::WaitPups()
{
CW_MKO Adr732;
//===============
// зачистка признак получения квитанции и кода ошибки получения квитанции
shri.PrGetwState = 0;

// формирование КС
Adr732.adr    = 2;
Adr732.subAdr = 17;
Adr732.tr     = 1;
Adr732.count  = 15;

SignalClass * signalObj = &SSignalClass::Instance();
commonLib::MonAppl* mon = signalObj->get_Monitor();
mon->set_awaited_ks(Adr732.cw);   // установка ожидания сообщения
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
Adr732.count  = 15;

SignalClass * signalObj = &SSignalClass::Instance();
commonLib::MonAppl* mon = signalObj->get_Monitor();
mon->set_awaited_ks(Adr732.cw);   // установка ожидания сообщения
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
Adr732.subAdr = 17;
Adr732.tr     = 1;
Adr732.count  = 15;

SignalClass * signalObj = &SSignalClass::Instance();
commonLib::MonAppl* mon = signalObj->get_Monitor();
mon->set_awaited_ks(Adr732.cw);   // установка ожидания сообщения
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
commonLib::MonAppl* mon = signalObj->get_Monitor();
mon->clear_awaited_ks(Adr732.cw); // снятие ожидания сообщения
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
Adr732.count  = 15;

SignalClass * signalObj = &SSignalClass::Instance();
commonLib::MonAppl* mon = signalObj->get_Monitor();
mon->clear_awaited_ks(Adr732.cw); // снятие ожидания сообщения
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
commonLib::MonAppl* mon = signalObj->get_Monitor();
mon->clear_awaited_ks(Adr732.cw); // снятие ожидания сообщения
}
//---------------------------------------------------------------------------
// Функция выдачи на радиолинию
//
void MApplication::SendRV(WORD * data)
{
SKPRDModule::Instance().send_message((BYTE *)data, NULL, NULL);
}
//---------------------------------------------------------------------------
/*
// Функция получения квитанции ДА/НЕТ СЧЗК
// возвращает: true  - квитанция "ДА СЧЗК"
//			   false - квитанция "НЕТ СЧЗК"
//
bool MApplication::GetKvitSCHZK()
{
return MApplication::GetKvitSCHZK();
}
//---------------------------------------------------------------------------
// Функция получения квитанции на выдачу КПИ
// возвращает: true  - квитанция "ДА КПИ"
//			   false - квитанция "НЕТ КПИ"
//
bool MApplication::GetKvitKPI()
{
return MApplication::GetKvitKPI();
}
//---------------------------------------------------------------------------
// Функция получения СЧБК из кадра
//
bool MPSH_R::GetSCHBK()
{
return MApplication::GetSCHBK(&SCHBK[0]);
}
*/
//---------------------------------------------------------------------------
// Функция получения квитанции ДА/НЕТ СЧЗК
// возвращает: true  - квитанция "ДА СЧЗК"
//			   false - квитанция "НЕТ СЧЗК"
//
bool  MApplication::GetKvitSCHZK()
{
QVariantList res;
bool da_schzk = false;
//=====================
if (frame_source == MKI) 
	res = (*getModuleReference<MKIModule>())->getFrameData();
else
	res = (*getModuleReference<MKPRMModule>())->getFrameData();

if (res.count() > 0)
	da_schzk = res.at(KVIT_KPI).toBool();
	
return da_schzk;
}
//---------------------------------------------------------------------------
// Функция получения квитанции на выдачу КПИ
// возвращает: true  - квитанция "ДА КПИ"
//			   false - квитанция "НЕТ КПИ"
//
bool MApplication::GetKvitKPI()
{
QVariantList res;
bool da_kpi = false;
//=====================
if (frame_source == MKI) res = (*getModuleReference<MKIModule>())->getFrameData();
else				 	 res = (*getModuleReference<MKPRMModule>())->getFrameData();

if (res.count() > 1) 
	da_kpi = res.at(KVIT_KPI).toBool();
	
return da_kpi;
}
//---------------------------------------------------------------------------
// Функция получения СЧБК из кадра
//
bool  MApplication::GetSCHBK()
{
QVariantList res;
DWORD dwSCHBK;
//=====================
if (frame_source == MKI)	res = (*getModuleReference<MKIModule>())->getFrameData();
else						res = (*getModuleReference<MKPRMModule>())->getFrameData();

dwSCHBK = (res.count() > 2) ? res.at(KI_SCHBK).toUInt() : 0;

shri.SCHBK[0] = (WORD)(dwSCHBK >> 16);  // SCHBK & 0xFFFF;
shri.SCHBK[1] = dwSCHBK & 0xFFFF;       // SCHBK >> 16;

return true;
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
for (i = 0; i < count; i++)
	wdata[i] = data.at(i).toUInt();

dt[0] = wdata[5] & 0x1f;
dt[1] = wdata[6] & 0x1f;
dt[2] = wdata[7] & 0x1f;
dt[3] = wdata[8] & 0x1f;

if (dt[0] || dt[1] || dt[2] || dt[3])
	{
    if ((dt[0] != 19) && (dt[1] != 19) && (dt[2] != 19) && (dt[3] != 19))
		{
		StopWaitPups();							// останов отслеживания ПУПСов
		shri.State.state   = wdata[10] & 0x1F;	// сохранение донесения 
		shri.PrGetwState   = 1;					// установка признака получения донесения
		}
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
res = shri.KPI_MKO[0];
res = res << 16;
res += shri.KPI_MKO[1];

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
//===============
res =  SendMsgMKO(shri.adr, 21, 0, 1, w);
if (res) return res;

// проверка битов слова состояния
return ReadWState(); // формирование сообщения на чтение 21 п/а
}
//---------------------------------------------------------------------------
// Функция чтения слова состояния 14Н736
//
DWORD MApplication::ReadWState()
{
// вызов функции подготовки и выдачи сообщения по МКО
return SendMsgMKO(shri.adr, 21, 1, 1, &shri.State.state);
}
//---------------------------------------------------------------------------
// Функция проверки слова состояния и отправки сообщения
//
DWORD MApplication::CheckStateAndSendMsg(bool priznak, BYTE subadr, BYTE count)
{
DWORD res;
//===============
// чтение слова состояния (21 п/а)
res = ReadWState();
if (res) return res;

if (shri.State.pMinRezHandlerInf || !priznak)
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
void MApplication::slotWaitMsg(int KS, int chan, QVariantList data)
{
CW_MKO cw;
//=================
cw.cw = KS;
if	 ((cw.adr ==  2) && (cw.subAdr == 17) &&  cw.tr)
	evWaitPUPS  (KS, chan, data);
else if  ((cw.adr == 2) &&  (cw.subAdr == 21) &&  cw.tr)
	evGetKPI	(KS, chan, data);
else if  ((cw.adr == 2) &&  (cw.subAdr == 21) &&  !cw.tr)
	evGetSCHBK (KS, chan, data);
}
//---------------------------------------------------------------------------
// слот получения информации о подаче питания
//
void MApplication::slotIBEPIncl()
{
shri.NumVx = 0;    // обнуление счетчика вхождения в синхронизацию
}
//---------------------------------------------------------------------------
