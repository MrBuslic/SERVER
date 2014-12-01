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
SHRModuleDevice::SHRModuleDevice(ViRsrc _addr): HWDevice()
{
	wanted_list.insert("ОЛС", boost::shared_ptr<HWDevice>());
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
	int lines_sh_1[5] = {CHAN_BLOCK_1,   CHAN_INCLUDE_1,   CHAN_CONNECT_1,   CHAN_WORK_FK_1, CHAN_WORK_1};
	int lines_sh_2[5] = {CHAN_BLOCK_2,   CHAN_INCLUDE_2,   CHAN_CONNECT_2,   CHAN_WORK_FK_2, CHAN_WORK_2};
	int lines_r_1[4]  = {CHAN_R_BLOCK_1, CHAN_R_INCLUDE_1, CHAN_R_CONNECT_1, CHAN_R_WORK_1};
	int lines_r_2[4]  = {CHAN_R_BLOCK_2, CHAN_R_INCLUDE_2, CHAN_R_CONNECT_2, CHAN_R_WORK_2};
	int CntStep;
	int * lines;
	int i;
	int tm[5] = {0, 40000, 100, 100, 0};
	//=====================
	
	if (sh)
		{
		if (KR) lines = &lines_sh_2[0];
		else	lines = &lines_sh_1[0];
		CntStep = 5;
		}
	else
		{
		if (KR) lines = &lines_r_2[0];
		else	lines = &lines_r_1[0];
		CntStep = 4;
		}

	if (in)
		{
		for ( i = 0;  i < CntStep; i++)
			{
			ols()->set_channel( lines[i], 1);
			if (tm[i]) Sleep(tm[i]);
			}
		}
	else
		{
		for ( i = CntStep-1; i >= 0; i--)
			{
			ols()->set_channel( lines[i], 0);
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
bool SHRModuleDevice::CntrInOutDevice(bool sh, int KR, bool in)
{
	int lines_sh_1[5] = {CHAN_SET_BLOCK_1,	 CHAN_SET_INCLUDE_1,   CHAN_SET_CONNECT_1, CHAN_SET_WORK_1,		 CHAN_SET_WORK_FK_1};
	int lines_sh_2[5] = {CHAN_SET_BLOCK_2,	 CHAN_SET_INCLUDE_2,   CHAN_SET_CONNECT_2, CHAN_SET_WORK_2,		 CHAN_SET_WORK_FK_2};
	int lines_r_1[5]  = {CHAN_R_SET_BLOCK_1, CHAN_R_SET_INCLUDE_1, CHAN_R_SET_OK_1,    CHAN_R_SET_CONNECT_1, CHAN_R_SET_WORK_1};
	int lines_r_2[5]  = {CHAN_R_SET_BLOCK_2, CHAN_R_SET_INCLUDE_2, CHAN_R_SET_OK_2,    CHAN_R_SET_CONNECT_2, CHAN_R_SET_WORK_2};
	DWORD dw[2];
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
		if (KR)	 lines = &lines_r_2[0];
		else	 lines = &lines_r_1[0];	
		}

	for (i = 0; i < CntLine; i++)
		{
		if (lines[i] >= 32) wait_data[1] = 1 << (lines[i] - 32);
		else				wait_data[0] = 1 <<  lines[i];
		}

	// чтение данных канала
	ols()->read_channels(1, arr);
	
	if ((wait_data[0] == dw[0]) && (wait_data[1] == dw[1]))
		return true;
	
return false;
}
//------------------------------------------------------------------------------------------
