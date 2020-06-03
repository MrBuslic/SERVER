#include "SHRModule.h"
#include <QApplication>

#pragma warning (push, 0)
extern "C"
{
#include "mkpa.h"
}

#include "rpc_loger.h"

//------------------------------------------------------------------------------------------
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
//==========================================================================================
//  ===================  РЕАЛИЗАЦИЯ ЧЛЕН-ФУНКЦИЙ КЛАССА SHRModule =======================
//==========================================================================================
// конструктор класса
//
SHRModule::SHRModule()
{
	AddDevice<SHRModuleDevice>("МПШ МПР", "0");
}
//------------------------------------------------------------------------------------------
// функция самотестирования
// параметры: device - имя устройства
//
bool SHRModule::selfTest(const QString& device)
{
	return true;
}
//------------------------------------------------------------------------------------------
// функция создания зависимости
// параметры:			  dep_name - имя зависимого модуля
//						  dev_name - имя устройства в модуле для проставления зависимости
//						  _dev - указатель на зависимое устройство
// возвращаемое значение: Ссылка на текущий модуль
//
HWModule& SHRModule::CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
{
	switchDevice(dep_name);
	(**this)->set_Adr(dev_name, _dev);
	SRPCSignalClass::Instance().toLog(QString("SHR dep set %1 %2").arg(dep_name).arg(dev_name));
	(**this)->init();
	return *this;
}
//==========================================================================================
//  ================  РЕАЛИЗАЦИЯ ЧЛЕН-ФУНКЦИЙ КЛАССА SHRModuleDevice ====================
//==========================================================================================
// конструктор класса
//
SHRModuleDevice::SHRModuleDevice(ViRsrc _addr): HWDevice()
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());

	// Формирование карты наименований ответных сигналов
	SignTxt[9]  = "\"ГОТОВ К ЦУ\"";
	SignTxt[14] = "\"БЛОКИРОВКА УСТАНОВЛЕНА\"";
	SignTxt[12] = "\"ВКЛЮЧЕНО\"";
	SignTxt[11] = "\"ИСПРАВНО\"";
	SignTxt[13] = "\"ПОДКЛЮЧЕНО\"";
	SignTxt[10] = "\"РАБОТА УСТАНОВЛЕНА\"";
	SignTxt[26] = "\"ГОТОВ К ЦУ\"";
	SignTxt[32] = "\"БЛОКИРОВКА УСТАНОВЛЕНА\"";
	SignTxt[30] = "\"ВКЛЮЧЕНО\"";
	SignTxt[28] = "\"ИСПРАВНО\"";
	SignTxt[31] = "\"ПОДКЛЮЧЕНО\"";
	SignTxt[25] = "\"РАБОТА ФК УСТАНОВЛЕНА\"";
	SignTxt[27] = "\"РАБОТА УСТАНОВЛЕНА\"";
	SignTxt[29] = "\"ЗАХВАТ ПСП\"";

	mask = 0x001F000F001F000F;
}
//------------------------------------------------------------------------------------------
// функция инициализации 
//
void SHRModuleDevice::init()
{
	ols()->mpshr_init();
}
//------------------------------------------------------------------------------------------
// функция деинициализации 
//
void SHRModuleDevice::deinit()
{
}
//------------------------------------------------------------------------------------------
// функция включения/отключения комплектов резервирования устройств 14Н736/14Н737
//	sh - признак устройства 14Н736(true) или 14Н737(false)
//	KR - комплект резервирования
//	in - признак включения/отключения канала
//
void SHRModuleDevice::InOutDevice(bool sh, int KR, bool in, bool IsWorkFK)
{
	int				lines_sh_1[4] = {CHAN_BLOCK_1,   CHAN_INCLUDE_1,   CHAN_CONNECT_1,   CHAN_WORK_1};
	int				lines_sh_2[4] = {CHAN_BLOCK_2,   CHAN_INCLUDE_2,   CHAN_CONNECT_2,   CHAN_WORK_2};
	int				lines_r_1[5]  = {CHAN_R_BLOCK_1, CHAN_R_INCLUDE_1, CHAN_R_CONNECT_1, CHAN_R_WORK_FK_1, CHAN_R_WORK_1};
	int				lines_r_2[5]  = {CHAN_R_BLOCK_2, CHAN_R_INCLUDE_2, CHAN_R_CONNECT_2, CHAN_R_WORK_FK_2, CHAN_R_WORK_2};
	int *			lines;
	int				CntStep;
	int				i;
	int				tm[5]		  = {0, 40000, 100, 100, 100};
	QList<QString>	Name_Signals;
	//=====================
	if (sh)
		{
		Name_Signals << "\"БЛОКИРОВКА\"" << "\"ВКЛЮЧИТЬ\"" << "\"ПОДКЛЮЧИТЬ\"" << "\"РАБОТА\"";
		if (KR) lines = &lines_sh_2[0];
		else	lines = &lines_sh_1[0]; 
		CntStep = 4;
		}
	else
		{
		Name_Signals << "\"БЛОКИРОВКА\"" << "\"ВКЛЮЧИТЬ\"" << "\"ПОДКЛЮЧИТЬ\"" << "\"РАБОТА ФК\""<< "\"РАБОТА\"";
		if (KR) lines = &lines_r_2[0];
		else	lines = &lines_r_1[0];
		CntStep = 5;
		}

	if (in)
		{
		for ( i = 0;  i < CntStep; i++)
			{
				if (!sh && !IsWorkFK && (i == 3))
					continue;
				SetSignal(lines[i], 1);
				SSignalClass::Instance().toProtocol(QString("Выдан сигнал %1").arg(Name_Signals.at(i)));
				if (tm[i])
				{
					if (tm[i]>100)
					{
						int tmp_count = tm[i]/100;
						for (int ii = 0; ii<tmp_count; ++ii)
						{
							Sleep(100);
							QApplication::processEvents();
						}
					}
					else
						Sleep(tm[i]);
				}
			}
		}
	else
		{
		for ( i = CntStep-1; i >= 0; i--)
			{
				if (!sh && !IsWorkFK && (i == 3))
					continue;
				if (tm[i])
				{
					if (tm[i]>100)
					{
						int tmp_count = tm[i]/100;
						for (int ii = 0; ii<tmp_count; ++ii)
						{
							Sleep(100);
							QApplication::processEvents();
						}
					}
					else
						Sleep(tm[i]);
				}
				SetSignal(lines[i], 0);
				SSignalClass::Instance().toProtocol(QString("Снят сигнал %1").arg(Name_Signals.at(i)));
			}
		}	
}
//------------------------------------------------------------------------------------------
//	функция контроля включения/отключения комплектов резервирования устройств 14Н736/14Н737
//	sh - признак устройства 14Н736(true) или 14Н737(false)
//	KR - комплект резервирования
//	in - признак включения/отключения канала
//
DWORD SHRModuleDevice::CntrInOutDevice(bool sh, int KR, bool in, bool IsWorkFK)
{
	VERY_LONG lines_sh_1[5] = {CHAN_SET_BLOCK_1, CHAN_SET_INCLUDE_1, CHAN_SET_OK_1, CHAN_SET_CONNECT_1, CHAN_SET_WORK_1};
	VERY_LONG lines_sh_2[5] = {CHAN_SET_BLOCK_2, CHAN_SET_INCLUDE_2, CHAN_SET_OK_2, CHAN_SET_CONNECT_2, CHAN_SET_WORK_2};
	VERY_LONG lines_r_1[6]  = {CHAN_R_SET_BLOCK_1, CHAN_R_SET_INCLUDE_1, CHAN_R_SET_OK_1,	CHAN_R_SET_CONNECT_1, CHAN_R_SET_WORK_FK_1, CHAN_R_SET_WORK_1};
	VERY_LONG lines_r_2[6]  = {CHAN_R_SET_BLOCK_2, CHAN_R_SET_INCLUDE_2, CHAN_R_SET_OK_2, CHAN_R_SET_CONNECT_2, CHAN_R_SET_WORK_FK_2, CHAN_R_SET_WORK_2};
	DWORD dw;
	VERY_LONG arr, wait_data  = 0;
	VERY_LONG * lines;
	int i, CntLine = 5;
	VERY_LONG curmaska = 0;
	VERY_LONG tmp;
	VERY_LONG sign = 0x0000000000000001;
	//=======================================
	// формирование массива эталонных значений каналов
	if (sh) 
		{
		if (KR)	 lines = &lines_sh_2[0]; 
		else	 lines = &lines_sh_1[0]; 
		}
	else
		{
		CntLine = 6;
		if (KR)	 lines = &lines_r_2[0]; 
		else	 lines = &lines_r_1[0]; 	
		}

	for (i = 0; i < CntLine; i++)
		{
		if (!sh && in && (i == 4) && !IsWorkFK)
			continue;
		curmaska  |=  sign << (lines[i] - 1);
		}

	if (in) wait_data = curmaska;
	else	wait_data = 0;

	SleepAndProcessEvents(4000);

	try
	{
		// чтение данных канала
		ols()->read_channels(1, &arr);
	}
	catch (...)
	{
		SSignalClass::Instance().toProtocol("Данные о состоянии входных сигналов МПШ/МПР не были получены.");
		return 1;
	}

tmp = arr & curmaska;
if (wait_data != tmp)
	{	
	if (KR)   dw = (DWORD)(arr>>32);
	else	    dw = (DWORD)(arr&0x00000000FFFFFFFF);
	GetErrorsTxt(sh, in, dw);
	return 1;
	}

return 0;
}
//------------------------------------------------------------------------------------------
//	Функция установки отдельного сигнала
//  параметры:
//		chan - номер канала значение которого мы хотим изменить
//		val  - значение которое мы хотим установить в канале
//		
void SHRModuleDevice::SetSignal(int chan, int val)
{
	VERY_LONG data  = 0;									//1 << (chan-1);
	VERY_LONG maska = 0x001F000F001F000F;	//1 << (chan-1);
	VERY_LONG sign  = 0x0000000000000001;
	//=================================
	// получение текущих значений линий OLS
	ols()->read_channels(1, &data);

	// корректировка данных с учетом затребованного значения в выбранном канале
	if (val)
		data |=  (1i64 << (chan-1));
	else
		data &= ~(sign << (chan-1));

	// подготовка вспомогательноего класса 
	Chan_group chan_group(0, 63, 1, true);
	chan_group.set_mask(maska, 0);
	chan_group.set_channels_mask(data);

	// установка данных в канале
	ols()->set_channels(chan_group, true);
}
//------------------------------------------------------------------------------------------
// Функция получения установленных сигналов для устройства
//  параметры:
//		sh - признак устройства 14Н736(true) или 14Н737(false)64
//		KR - комплект резервирования
//	
int SHRModuleDevice::GetSignals(bool sh, int KR)
{
	VERY_LONG	arr;
	DWORD		dw;
	int			lines_sh[6] = {CHAN_READY_CU_1, CHAN_SET_BLOCK_1,  CHAN_SET_INCLUDE_1,  CHAN_SET_OK_1,  CHAN_SET_CONNECT_1,  CHAN_SET_WORK_1};
	int			lines_r[8]  = {CHAN_R_READY_CU_1, CHAN_R_SET_BLOCK_1,CHAN_R_SET_INCLUDE_1,CHAN_R_SET_OK_1,CHAN_R_SET_CONNECT_1,CHAN_R_SET_WORK_FK_1,CHAN_R_SET_WORK_1,CHAN_R_PSP_1};
	int			i;
	//==========================================
	// чтение данных каналов модуля
	try
	{
		// чтение данных канала
		ols()->read_channels(1, &arr);
	}
	catch (...)
	{
		SSignalClass::Instance().toProtocol("Данные о состоянии входных сигналов МПШ/МПР не были получены.");
		return 1;
	}

	if (KR) dw = (DWORD)(arr >> 32);
	else    dw = (DWORD)(arr & 0x00000000FFFFFFFF);

	if (sh)
		{
		SSignalClass::Instance().toProtocol(QString("МПШ_%1:").arg(KR));
		for (i = 0; i < 6; i++)
			{
			if (dw & (1 << (lines_sh[i]-1))) 
				SSignalClass::Instance().toProtocol(QString("Установлен сигнал - %1").arg(SignTxt[lines_sh[i]]));
			else
				SSignalClass::Instance().toProtocol(QString("Отсуствует сигнал - %1").arg(SignTxt[lines_sh[i]]));
			}
		}
	else
		{
		SSignalClass::Instance().toProtocol(QString("МПР_%1:").arg(KR));
		for (i = 0; i < 8; i++)
			{
			if (dw & (1 << (lines_r[i]-1))) 
				SSignalClass::Instance().toProtocol(QString("Установлен сигнал - %1").arg(SignTxt[lines_r[i]]));
			else
				SSignalClass::Instance().toProtocol(QString("Отсуствует сигнал - %1").arg(SignTxt[lines_r[i]]));
			}
		}

return 0;
}
//------------------------------------------------------------------------------------------
// функция журналирования перечня неполученных сигналов 14Н736/14Н737
// sh - признак устройства 14Н736(true) или 14Н737(false)
// in - признак включения(1) / отключения(0)
// dw - полученное значение линий
//
void SHRModuleDevice::GetErrorsTxt(bool sh, bool in, DWORD dw)
{
	int		lines_sh[5] = {CHAN_SET_BLOCK_1,  CHAN_SET_INCLUDE_1,  CHAN_SET_OK_1,  CHAN_SET_CONNECT_1,  CHAN_SET_WORK_1};
	int		lines_r[6]  = {CHAN_R_SET_BLOCK_1,CHAN_R_SET_INCLUDE_1,CHAN_R_SET_OK_1,CHAN_R_SET_CONNECT_1,CHAN_R_SET_WORK_FK_1,CHAN_R_SET_WORK_1};
	int *	lines;
	int		count = 5;
	int		i;
	//==========================================
	if (sh) {lines = &lines_sh[0]; count = 5;}
	else	  {lines = &lines_r[0];  count = 6;}

	for (i = 0; i < count; i++)
	{
		if (in)
		{
			if (!(dw & (1 << (lines[i]-1))))
				SSignalClass::Instance().toProtocol(QString("Нет сигнала %1").arg(SignTxt[lines[i]]));
		}
		else
		{
			if (dw & (1 << (lines[i]-1)))
				SSignalClass::Instance().toProtocol(QString("Висит сигнал %1").arg(SignTxt[lines[i]]));
		}
	}
}
//------------------------------------------------------------------------------------------
