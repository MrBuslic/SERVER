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
	UPI_CHAN_4 = 5
};
#define TICK_COUNT 2500608
///Класс описывающий ошибки ГСЧ
class GSCH_Err : public std::exception
{
public:

	GSCH_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

///Класс устройств ГСЧ
class GSCHModuleDevice : public HWDevice
{
public:
	GSCHModuleDevice(ViRsrc _addr);
	~GSCHModuleDevice()
	{
	}
	void init();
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
	bool check_gsch(int chan, unsigned int tick_count = TICK_COUNT*4, bool full_ctrl = true);
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
private:
	///Связь с модулем
	friend class GSCHModule;

	Chan_group upi_group;

	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

class GSCHModule : public Dereferencer<GSCHModuleDevice>
{
private:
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
	friend struct Loki::CreateUsingNew<GSCHModule>;
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	void RenewDevices(){}
	HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev);
	static QString getNamePrefix()
	{
		return "ГСЧ";
	}
};
SINGLETON_DEF(GSCHModule);

