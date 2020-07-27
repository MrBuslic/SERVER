#pragma once
#include "hwmodule.h"
#pragma warning (push, 0)
#include <QTcpSocket>
#pragma warning (pop)
/**
*	\class NRPZ_Err
*	\brief Класс описывающий ошибки NRP-Z
*/
class SCHWARZ_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса SCHWARZ_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	SCHWARZ_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


enum SCHWARZ_SIG
{
	SCHWARZ_P,
	SCHWARZ_0,
	SCHWARZ_1
};

/**
*	\class NRPZModuleDevice
*	\brief Класс устройств NRP-Z
*/
class SCHWARZModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса SCHWARZModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	SCHWARZModuleDevice(ViRsrc _addr);
	ViStatus rssmf_init2(ViRsrc  resourceName,
    ViBoolean   idQuery,
    ViBoolean   resetDevice,
    ViSession*  instrSession);
	///Деструктор класса SCHWARZModuleDevice
	~SCHWARZModuleDevice();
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
	*	\brief Функция запуска и получения результата измерения мощности
	*	\return Результат измерения мощности
	*/
	void set_power(double _power);
	void set_chan_on();
	void set_chan_off();
	void set_freq(double _freq);
	void config_list(QList<double> _freqs);
	void start_list();
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	bool selfTest();
private:
	///Связь с модулем
	friend class SCHWARZModule;
	double power;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Сокет связи с устройством
	QTcpSocket rs_socket;
};


/**
*	\class SCHWARZModule
*	\brief Класс модуля устройств Rohde Schwarz
*/
class SCHWARZModule : public Dereferencer<SCHWARZModuleDevice>
{
private:
	///Конструктор класса NRPZModule
	SCHWARZModule();

	QMap<SCHWARZ_SIG, double> freqs;
public:
	///Обновление списка устройств
	void RenewDevices();
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "Rohde Schwarz";
	}
	static bool found;

	void set_freq(int _code_0, int _code_1, int _code_p);
	void set_power(double _power);
	void send_kpi(unsigned char* msg);
	void set_signal(SCHWARZ_SIG _signal);
	static SCHWARZModule& Instance()
	{
		static SCHWARZModule inst;
		return inst;
	}
	SCHWARZModule(SCHWARZModule const&) = delete;
	SCHWARZModule& operator= (SCHWARZModule const&) = delete;

};
