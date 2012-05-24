#pragma once
#include "hwmodule.h"

///Класс описывающий ошибки коммутатора RF SWITCH
class KPRM_Err : public std::exception
{
public:

	KPRM_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

enum OLS3_SPEED
{
	LIT_FREQ      = 50
};

enum OLS3_CHANNELS
{
	FREQ_CLOCK    = 0,
	FREQ_DATA     = 1,
	FREQ_ENABLE   = 2,

	MNA_MINUS_U   = 16,
	MNA_PLUS_U    = 17,
	ONA           = 18,
	RES_ANT       = 19,

	PI15     = 20,
	VTF      = 21,
	FM1      = 22,
	FM2      = 23,
	PSP1     = 24,
	PSP2     = 25,
	IM       = 26,
	RES_REZH = 27,
};

///Класс устройств ФОИ
class KPRMModuleDevice : public HWDevice
{
public:
	KPRMModuleDevice(ViRsrc _addr);
	~KPRMModuleDevice()
	{
		//unkprm_close(handler); В каркасе нечего выключать
	}
	void init();
	QMap<QString, QString> addr_map;
	void switch_devices();
	/**
	 *  \brief Выдача сообщения об ошибке
	 *  
	 *  Получение текстового сообщения об ошибке по коду ошибки err_code и присоединение его
	 * к исходному сообщению msg
	 *  
	 *  \param msg - исходное сообщение
	 *  \param err_code - код ошибки
	 */
	void format_message(const char* msg, int err_code)
	{
		char tmp[max_buf_size];
		//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
		throw KPRM_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
	}

private:
	///Указатель на сеанс устройства
	ViSession handler;
	///Связь с модулем
	friend class KPRMModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

class KPRMModule : public Dereferencer<KPRMModuleDevice>
{
private:
	KPRMModule();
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
	friend struct Loki::CreateUsingNew<KPRMModule>;
public:
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	HWModule& CreateDep(QString dep_name, QString dev_name, QString rsrc);
	static QString getNamePrefix()
	{
		return "КПРМ";
	}
	//bool toggle_ant(QString ANT);
	//bool set_kprm_freq(int code);
};
SINGLETON_DEF(KPRMModule);

