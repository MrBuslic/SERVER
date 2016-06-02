#pragma once
#include "hwmodule.h"
#pragma warning (push, 0)
#include <QTcpSocket>
#pragma warning (pop)
/**
*	\class NRPZ_Err
*	\brief Класс описывающий ошибки NRP-Z
*/
class N9010A_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса N9010A_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	N9010A_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class NRPZModuleDevice
*	\brief Класс устройств NRP-Z
*/
class N9010AModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса N9010AModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	N9010AModuleDevice(ViRsrc _addr);
	ViStatus rssmf_init2(ViRsrc  resourceName,
    ViBoolean   idQuery,
    ViBoolean   resetDevice,
    ViSession*  instrSession);
	///Деструктор класса N9010AModuleDevice
	~N9010AModuleDevice();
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

	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	bool selfTest();
private:
	///Связь с модулем
	friend class N9010AModule;
	double power;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Сокет связи с устройством
	QTcpSocket rs_socket;
	QMap<QString, QString> convert_map;
public:
	void mode_preset();
	void set_freq(int level, double znach, QString ed_izm);
	void res_bw(double znach, QString ed_izm);
	void set_trace_max(int way = 1);
	void set_ed_izm(QString ed_izm);
	void copy_save(QString fname);
	double pick_search();
};


/**
*	\class N9010AModule
*	\brief Класс модуля устройств Rohde N9010A
*/
class N9010AModule : public Dereferencer<N9010AModuleDevice>
{
private:
	///Конструктор класса NRPZModule
	N9010AModule();
	friend struct Loki::CreateUsingNew<N9010AModule>;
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
		return "N9010A";
	}
	static bool found;
};
SINGLETON_DEF(N9010AModule);

