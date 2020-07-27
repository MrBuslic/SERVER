#pragma once

#include "OLSModule.h"

//--------------------------------------------------------------------------
// ============ КАНАЛЫ ВКЛЮЧЕНИЯ УСТРОЙСТВ 14Н736/14Н737 ===================
//------------------------------------------------------------------------------
// сигналы включения 14Н736
#define CHAN_BLOCK_1		4	// канал выдачи сигнала "БЛОКИРОВКА"	1КР
#define CHAN_INCLUDE_1		2	// канал выдачи сигнала "ВКЛЮЧИТЬ"		1КР
#define CHAN_CONNECT_1		3	// канал выдачи сигнала "ПОДКЛЮЧИТЬ"	1КР
#define CHAN_WORK_1			1	// канал выдачи сигнала "РАБОТА"		1КР

#define CHAN_BLOCK_2		36	// канал выдачи сигнала "БЛОКИРОВКА"	2КР
#define CHAN_INCLUDE_2		34	// канал выдачи сигнала "ВКЛЮЧИТЬ"		2КР
#define CHAN_CONNECT_2		35	// канал выдачи сигнала "ПОДКЛЮЧИТЬ"	2КР
#define CHAN_WORK_2			33	// канал выдачи сигнала "РАБОТА"		2КР
//--------------------------------------------------------------------------
// каналы включения 14Н737
#define CHAN_R_BLOCK_1		21	// канал выдачи сигнала "БЛОКИРОВКА"	1КР
#define CHAN_R_INCLUDE_1	19	// канал выдачи сигнала "ВКЛЮЧИТЬ"		1КР
#define CHAN_R_CONNECT_1	20	// канал выдачи сигнала "ПОДКЛЮЧИТЬ"	1КР
#define CHAN_R_WORK_FK_1	17	// канал выдачи сигнала "РАБОТА ФК"		1КР
#define CHAN_R_WORK_1		18	// канал выдачи сигнала "РАБОТА"		1КР

#define CHAN_R_BLOCK_2		53	// канал выдачи сигнала "БЛОКИРОВКА"	2КР
#define CHAN_R_INCLUDE_2	51	// канал выдачи сигнала "ВКЛЮЧИТЬ"		2КР
#define CHAN_R_CONNECT_2	52	// канал выдачи сигнала "ПОДКЛЮЧИТЬ"	2КР
#define CHAN_R_WORK_FK_2	49	// канал выдачи сигнала "РАБОТА ФК"		2КР
#define CHAN_R_WORK_2		50	// канал выдачи сигнала "РАБОТА"		2КР
//----------------------------------------------------------------------------------
// =========== СИГНАЛЫ ПОДТВЕРЖДЕНИЯ ВКЛЮЧЕНИЯ УСТРОЙСТВ 14Н736/14Н737 =============
//----------------------------------------------------------------------------------
// сигналы подтверждения включения 14Н736
#define CHAN_READY_CU_1			9	// канал приема сигнала "ГОТОВ К ЦУ"					1КР
#define CHAN_SET_BLOCK_1		14	// канал приема сигнала "БЛОКИРОВКА УСТАНОВЛЕНА"		1КР
#define CHAN_SET_INCLUDE_1		12	// канал приема сигнала "ВКЛЮЧЕНО"						1КР
#define CHAN_SET_OK_1			11	// канал приема сигнала "ИСПРАВНО"						1КР
#define CHAN_SET_CONNECT_1		13	// канал приема сигнала "ПОДКЛЮЧЕНО"					1КР
#define CHAN_SET_WORK_1			10	// канал приема сигнала "РАБОТА УСТАНОВЛЕНА"			1КР

#define CHAN_READY_CU_2			41	// канал приема сигнала "ГОТОВ К ЦУ"					2КР
#define CHAN_SET_BLOCK_2		46	// канал приема сигнала "БЛОКИРОВКА УСТАНОВЛЕНА"		2КР
#define CHAN_SET_INCLUDE_2		44	// канал приема сигнала "ВКЛЮЧЕНО"						2КР
#define CHAN_SET_OK_2			43	// канал приема сигнала "ИСПРАВНО"						2КР
#define CHAN_SET_CONNECT_2		45	// канал приема сигнала "ПОДКЛЮЧЕНО"					2КР
#define CHAN_SET_WORK_2			42	// канал приема сигнала "РАБОТА УСТАНОВЛЕНА"			2КР
//-----------------------------------------------------------------------------------
// сигналы подтверждения включения 14Н737
#define CHAN_R_READY_CU_1		26	// канал приема сигнала "ГОТОВ К ЦУ"					1КР
#define CHAN_R_SET_BLOCK_1		32	// канал приема сигнала "БЛОКИРОВКА УСТАНОВЛЕНА"		1КР
#define CHAN_R_SET_INCLUDE_1	30	// канал приема сигнала "ВКЛЮЧЕНО"						1КР
#define CHAN_R_SET_OK_1			28	// канал приема сигнала "ИСПРАВНО"						1КР
#define CHAN_R_SET_CONNECT_1	31	// канал приема сигнала "ПОДКЛЮЧЕНО"					1КР
#define CHAN_R_SET_WORK_FK_1	25	// канал приема сигнала "РАБОТА ФК УСТАНОВЛЕНА"			1КР
#define CHAN_R_SET_WORK_1		27	// канал приема сигнала "РАБОТА УСТАНОВЛЕНА"			1КР
#define CHAN_R_PSP_1			29	// канал приема сигнала "ЗАХВАТ ПСП"					1КР

#define CHAN_R_READY_CU_2		58	// канал приема сигнала "ГОТОВ К ЦУ"					2КР
#define CHAN_R_SET_BLOCK_2		64	// канал приема сигнала "БЛОКИРОВКА УСТАНОВЛЕНА"		2КР
#define CHAN_R_SET_INCLUDE_2	62	// канал приема сигнала "ВКЛЮЧЕНО"						2КР
#define CHAN_R_SET_OK_2			60	// канал приема сигнала "ИСПРАВНО"						2КР
#define CHAN_R_SET_CONNECT_2	63	// канал приема сигнала "ПОДКЛЮЧЕНО"					2КР
#define CHAN_R_SET_WORK_FK_2	57	// канал приема сигнала "РАБОТА ФК УСТАНОВЛЕНА"			2КР
#define CHAN_R_SET_WORK_2		59	// канал приема сигнала "РАБОТА УСТАНОВЛЕНА"	2КР
#define CHAN_R_PSP_2			61	// канал приема сигнала "ЗАХВАТ ПСП"					2КР

//==========================================================================================
/**
*	\class SHR_Err
*	\brief	Класс описывающий ошибки при работе с ШР
*/
class SHR_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса GSCH_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	SHR_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

//==========================================================================================
/**
*	\class SHRModuleDevice
*	\brief Класс устройств 14H736/14H737
*/
class SHRModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса SHRModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	SHRModuleDevice(ViRsrc _addr);

	///Деструктор класса SHRModuleDevice
	~SHRModuleDevice()
	{
	};

	///Функция инициализации
	void init();

	///Функция деинициализации
	void deinit();

	/**
	*	\brief функция включения/отключения комплектов резервирования устройств 14Н736/14Н737
	*	\param sh - признак устройства 14Н736(true) или 14Н737(false)
	*	\param KR - комплект резервирования
	*	\param in - признак включения/отключения канала
	*/	
	void InOutDevice(bool sh, int KR, bool in, bool IsWorkFK);

	/**
	*	\brief функция контроля включения/отключения комплектов резервирования устройств 14Н736/14Н737
	*	\param sh - признак устройства 14Н736(true) или 14Н737(false)
	*	\param KR - комплект резервирования
	*	\param in - признак включения/отключения канала
	*/	
	DWORD CntrInOutDevice(bool sh, int KR, bool in, bool IsWorkFK);

	/**
	*	\brief Функция установки отдельного сигнала
	*	\param chan - номер канала значение которого мы хотим изменить
	*	\param val  - значение которое мы хотим установить в канале
	*/	
	void SetSignal(int chan, int val);

	/**
	* Функция получения установленных сигналов для устройства
	*	sh - признак устройства 14Н736(true) или 14Н737(false)
	*	KR - комплект резервирования
	*/
	int GetSignals(bool sh, int KR);

	/**
	*	\brief функция журналирования перечня неполученных сигналов 14Н736/14Н737
	*	\param sh - признак устройства 14Н736(true) или 14Н737(false)
	*	\param dw - полученное значение линий
	*/	
	void GetErrorsTxt(bool sh, bool in, DWORD dw);

	/**
	*	\brief Получение указателя на модуль ОЛС, выполняющий функции включения/отключения 14Н736/14Н737
	*	\return Указатель на модуль ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}

private:

	///Связь с модулем
	friend class SHRModule;

	///Размер строки для самотестирования
	static const int max_buf_size = 256;

	std::map<int, QString> SignTxt;
	VERY_LONG mask;
};
//==========================================================================================
/**
*	\class SHRModule
*	\brief Модуль устройств 14Н736/14Н737
*/
class SHRModule : public Dereferencer<SHRModuleDevice>
{
private:
	///Конструктор класса модуля включения устройств 14Н736/14Н737
	SHRModule();

	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	*/	
	void format_message(const char* msg, int err_code);
	
public:

	/**
	 *  \brief Самотестирование
	 *  \param device - имя устройства
	*/	
	bool selfTest(const QString& device);

	///Обновление списка устройств
	void RenewDevices(){}

	/**
	*	\brief Создание зависимости
	*	\param dep_name - имя зависимого модуля
	*	\param dev_name - имя устройства в модуле для проставления зависимости
	*	\param _dev - указатель на зависимое устройство
	*
	*	\return Ссылка на текущий модуль
	*/	
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);

	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/	
	static QString getNamePrefix()
	{
		return "МПШ МПР";
	}

	/**
	// функция включения/отключения комплектов резервирования устройств 14Н736/14Н737
	//	sh - признак устройства 14Н736(true) или 14Н737(false)
	//	KR - комплект резервирования
	//	in - признак включения/отключения канала
	*/	
	void InOutDevice(bool sh, int KR, bool in, bool IsWorkFK)
		{
		(**this)->InOutDevice(sh, KR, in, IsWorkFK);
		}

	/**
    *	\brief  функция контроля включения/отключения комплектов резервирования устройств 14Н736/14Н737
	*   \param 	sh - признак устройства 14Н736(true) или 14Н737(false)
	*   \param 	KR - комплект резервирования
	*   \param 	in - признак включения/отключения канала
	*/	
	DWORD CntrInOutDevice(bool sh, int KR, bool in, bool IsWorkFK)
		{
		return (**this)->CntrInOutDevice(sh, KR, in, IsWorkFK);
		}

	/**
	*	\brief Функция установки отдельного сигнала
	*	\param chan - номер канала значение которого мы хотим изменить
	*	\param val  - значение которое мы хотим установить в канале
	*/	
	void SetSignal(int chan, int val)
		{
		return (**this)->SetSignal(chan, val);
		}

	/**
	* Функция получения установленных сигналов для устройства
	*	sh - признак устройства 14Н736(true) или 14Н737(false)
	*	KR - комплект резервирования
	*/
	int GetSignals(bool sh, int KR)
		{
		return (**this)->GetSignals(sh, KR);
		}
	static SHRModule& Instance()
	{
		static SHRModule inst;
		return inst;
	}
	SHRModule(SHRModule const&) = delete;
	SHRModule& operator= (SHRModule const&) = delete;
};
//==========================================================================================
