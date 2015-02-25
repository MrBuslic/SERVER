#include "SHRModule.h"

#pragma warning (push, 0)
extern "C"
{
#include "mkpa.h"
}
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
	(**this)->init();
	return *this;
}
//==========================================================================================
//  ================  РЕАЛИЗАЦИЯ ЧЛЕН-ФУНКЦИЙ КЛАССА SHRModuleDevice ====================
//==========================================================================================
// конструктор класса
//
SHRModuleDevice::SHRModuleDevice(ViRsrc _addr): HWDevice()/*,
											   mpsh1_group (1, 4, 1, true),
											   mpsh2_group (1, 4, 1, true),
											   mpr1_group  (1, 4, 1, true),
											   mpr2_group  (1, 4, 1, true)*/
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
	mpsh1 = 0;
	mpsh2 = 0;
	mpr1  = 0;
	mpr2  = 0;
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
void SHRModuleDevice::InOutDevice(bool sh, int KR, bool in)
{
	int lines_sh_1[4] = {CHAN_BLOCK_1,   CHAN_INCLUDE_1,   CHAN_CONNECT_1,   CHAN_WORK_1};
	int lines_sh_2[4] = {CHAN_BLOCK_2,   CHAN_INCLUDE_2,   CHAN_CONNECT_2,   CHAN_WORK_2};
	int lines_r_1[5]  = {CHAN_R_BLOCK_1, CHAN_R_INCLUDE_1, CHAN_R_CONNECT_1, CHAN_R_WORK_FK_1, CHAN_R_WORK_1};
	int lines_r_2[5]  = {CHAN_R_BLOCK_2, CHAN_R_INCLUDE_2, CHAN_R_CONNECT_2, CHAN_R_WORK_FK_2, CHAN_R_WORK_2};
	int * lines;
	int CntStep;
	int i;
	int tm[5] = {0, 40000, 100, 100, 0};
	Chan_group chan_group(1, 64, 1, true);
	__int64 maska = 0;
	__int64 * curdev;
	//=====================
	chan_group.clear_channels();

	if (sh)
		{
		maska = mpr1|mpr2;
		if (KR) {lines = &lines_sh_2[0]; maska |= mpsh1; curdev = &mpsh2;}
		else	{lines = &lines_sh_1[0]; maska |= mpsh2; curdev = &mpsh1;}
		CntStep = 4;
		}
	else
		{
		if (KR) {lines = &lines_r_2[0]; curdev = &mpr2;}
		else	{lines = &lines_r_1[0]; curdev = &mpr1;}
		CntStep = 5;
		}
	
	if (in)
		{
		chan_group.set_channels_mask(maska);
		curdev[0] = 0;
		for ( i = 0;  i < CntStep; i++)
			{
			curdev[0] |= (1 << lines[i]-1);
			chan_group.add_channels_mask(1 << lines[i]-1);
			ols()->set_channels(chan_group, true);
			if (tm[i]) Sleep(tm[i]);
			}
		}
	else
		{
		for ( i = CntStep-1; i >= 0; i--)
			{
			curdev[0] &= ~(1 << (lines[i]-1));
			maska = mpr1|mpr2|mpsh1|mpsh2;
			chan_group.set_channels_mask(maska);
			ols()->set_channels(chan_group, true);
			if (tm[i]) Sleep(tm[i]);
			}
		}
		
}
//------------------------------------------------------------------------------------------
//	функция контроля включения/отключения комплектов резервирования устройств 14Н736/14Н737
//	sh - признак устройства 14Н736(true) или 14Н737(false)
//	KR - комплект резервирования
//	in - признак включения/отключения канала
//
DWORD SHRModuleDevice::CntrInOutDevice(bool sh, int KR, bool in)
{
	int lines_sh_1[5] = {CHAN_SET_BLOCK_1, CHAN_SET_INCLUDE_1, CHAN_SET_OK_1, CHAN_SET_CONNECT_1, CHAN_SET_WORK_1};
	int lines_sh_2[5] = {CHAN_SET_BLOCK_2, CHAN_SET_INCLUDE_2, CHAN_SET_OK_2, CHAN_SET_CONNECT_2, CHAN_SET_WORK_2};
	int lines_r_1[6]  = {CHAN_R_SET_BLOCK_1, CHAN_R_SET_INCLUDE_1, CHAN_R_SET_OK_1,	CHAN_R_SET_CONNECT_1, CHAN_R_SET_WORK_FK_1, CHAN_R_SET_WORK_1};
	int lines_r_2[6]  = {CHAN_R_SET_BLOCK_2, CHAN_R_SET_INCLUDE_2, CHAN_R_SET_OK_2, CHAN_R_SET_CONNECT_2, CHAN_R_SET_WORK_FK_2, CHAN_R_SET_WORK_2};
	DWORD dw[2] = {0,0};
	VERY_LONG * arr = (VERY_LONG*) &dw[0];
	int * lines;
	int i, CntLine = 5;
	DWORD  wait_data[2] = {0,0};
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
		else		 lines = &lines_r_1[0];	
		}

	for (i = 0; i < CntLine; i++)
		{
		if (lines[i] >= 32) wait_data[1] |= 1 << (lines[i] - 33);
		else				wait_data[0] |= 1 << (lines[i] - 1);
		}

	try
	{
		// чтение данных канала
		ols()->read_channels(1, arr);
	}
	catch (...)
	{
		SSignalClass::Instance().toProtocol("Данные о состоянии входных сигналов МПШ/МПР не были получены.");
		return 1;
	}
	
	if ((wait_data[0] != dw[0]) || (wait_data[1] != dw[1]))
		{
		if (KR) GetErrorsTxt(sh, dw[1]);
		else		GetErrorsTxt(sh, dw[0]);
		return 1;
		}

return 0;
}
//------------------------------------------------------------------------------------------
// функция журналирования перечня неполученных сигналов 14Н736/14Н737
// sh - признак устройства 14Н736(true) или 14Н737(false)
// dw - полученное значение линий
//
void SHRModuleDevice::GetErrorsTxt(bool sh, DWORD dw)
{
	std::map<int, QString> ErrTxt;
	ErrTxt[9]  = "Нет сигнала \"ГОТОВ К ЦУ\"";
	ErrTxt[14] = "Нет сигнала \"БЛОКИРОВКА УСТАНОВЛЕНА\"";
	ErrTxt[12] = "Нет сигнала \"ВКЛЮЧЕНО\"";
	ErrTxt[11] = "Нет сигнала \"ИСПРАВНО\"";
	ErrTxt[13] = "Нет сигнала \"ПОДКЛЮЧЕНО\"";
	ErrTxt[10] = "Нет сигнала \"РАБОТА УСТАНОВЛЕНА\"";
	ErrTxt[26] = "Нет сигнала \"ГОТОВ К ЦУ\"";
	ErrTxt[32] = "Нет сигнала \"БЛОКИРОВКА УСТАНОВЛЕНА\"";
	ErrTxt[30] = "Нет сигнала \"ВКЛЮЧЕНО\"";
	ErrTxt[28] = "Нет сигнала \"ИСПРАВНО\"";
	ErrTxt[31] = "Нет сигнала \"ПОДКЛЮЧЕНО\"";
	ErrTxt[25] = "Нет сигнала \"РАБОТА ФК УСТАНОВЛЕНА\"";
	ErrTxt[27] = "Нет сигнала \"РАБОТА УСТАНОВЛЕНА\"";
	ErrTxt[29] = "Нет сигнала \"ЗАХВАТ ПСП\"";

	int lines_sh[5] = {CHAN_SET_BLOCK_1,  CHAN_SET_INCLUDE_1,  CHAN_SET_OK_1,  CHAN_SET_CONNECT_1,  CHAN_SET_WORK_1};
	int lines_r[6]  = {CHAN_R_SET_BLOCK_1,CHAN_R_SET_INCLUDE_1,CHAN_R_SET_OK_1,CHAN_R_SET_CONNECT_1,CHAN_R_SET_WORK_FK_1,CHAN_R_SET_WORK_1};
	int i;
	//==========================================
	if (sh)
		{
		for (i = 0; i < 5; i++)
			{
			if (!(dw & (1 << (lines_sh[i]-1)))) 
				SSignalClass::Instance().toProtocol(ErrTxt[lines_sh[i]]);
			}
		}
	else
		{
		for (i = 0; i < 6; i++)
			{
			if (!(dw & (1 << (lines_r[i]-1)))) 
				SSignalClass::Instance().toProtocol(ErrTxt[lines_r[i]]);
			}
		}
}
//------------------------------------------------------------------------------------------
