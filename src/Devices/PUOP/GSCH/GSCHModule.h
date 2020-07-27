#pragma once
#include "hwmodule.h"
#include "OLSModule.h"

typedef QList<int> CHAN_LIST;
enum OLS1_CHANNELS
{
	INF        = 0,

	UPI_CHAN_1 = 2,
	UPI_CHAN_2 = 3,
	UPI_CHAN_3 = 4,
	UPI_CHAN_4 = 5,

	T_CHAN_1 = 32,
	T_CHAN_2 = 33,
	OSC_CHAN_1 = 34,
	OSC_CHAN_2 = 35,
	OSC_CHAN_3 = 36,
	OSC_CHAN_4 = 37
};
// FIXME: Oleg: static const int 
#define TICK_COUNT 2500608
/**
*	\class GSCH_Err
*	\brief	Класс описывающий ошибки ГСЧ
*/
class GSCH_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса GSCH_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	GSCH_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class GSCHModuleDevice
*	\brief Класс устройств ГСЧ
*/
class GSCHModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса GSCHModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	GSCHModuleDevice(ViRsrc _addr);
	///Деструктор класса GSCHModuleDevice
	~GSCHModuleDevice()
	{
	}
	void init();
	void deinit();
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
	/**
	*	\brief Проверка ГСЧ
	*	\param chan - номер канала для проверки
	*	\param tick_count - число периодов для проверки
	*	\full_ctrl - признак полного/сокращенного контроля
	*
	*	\return Признак успешности контроля
	*/
	bool check_gsch(int chan, unsigned int tick_count = TICK_COUNT*4, 
		bool full_ctrl = true, bool kprd_rezh = false);
	void generate_frame(float _freq, int _periods, int length, bool _forward);
	/**
	*	\brief Получение указателя на модуль ОЛС, соответствующий ГСЧ
	*	\return Указатель на модуль ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		// TODO: Oleg: закешировать результат, т.к. каждый раз ищет заново
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
private:
	///Связь с модулем
	friend class GSCHModule;
	///Группа каналов для ГСЧ
	Chan_group upi_group;
	Chan_group osc_group;
	bool oscilator_running;
	float osc_freq;
	int periods;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	boost::shared_array<BYTE> arr;
};
/**
*	\class GSCHModule
*	\brief Модуль устройств ГСЧ
*/
class GSCHModule : public Dereferencer<GSCHModuleDevice>
{
private:
	///Конструктор класса ГСЧ
	GSCHModule();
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
	 *  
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
		return "ГСЧ";
	}
	static GSCHModule& Instance()
	{
		static GSCHModule inst;
		return inst;
	}
	GSCHModule(GSCHModule const&) = delete;
	GSCHModule& operator= (GSCHModule const&) = delete;
};
