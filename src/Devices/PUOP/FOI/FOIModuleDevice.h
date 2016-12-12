#pragma once
#include "hwmodule.h"

enum eInterruptChan 
{
	cbkint0 = 0,
	cbkint1 = 1,
	cbkint2 = 0,
	cbkint3 = 0,
	cbkint4 = 0,
	cbkint5 = 0,
	cbkint6 = 0,
	cbkint7 = 0,
	cbkint8 = 8,
	cbkint9 = 0,
	cbkint10 = 10,
	cbkint11 = 11,
	cbkint12 = 12,
	cbkint13 = 3,
	cbkint14 = 0,
	cbkint15 = 0,
};

/**
*	\class FOI_Err
*	\brief Класс, описывающий ошибки ФОИ
*/
class FOI_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса FOI_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	FOI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class FOIModuleDevice
*	\brief Класс устройств ФОИ
*/
class FOIModuleDevice : public QObject, public HWDevice
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса FOIModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	FOIModuleDevice(ViRsrc _addr);
	///Деструктор класса FOIModuleDevice
	~FOIModuleDevice();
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
	 *  \brief Выдача прерываний
	 *  
	 *  Выдача прерывания по заданному каналу
	 *  
	 *  \param n - номер канала
	 *  \param line - основная/резервная линия
	 *  \param u - напряжение
	 *  \param t - длительность импульса
	 */
	int run_interrupt(short n, short line, double u, double t);
	/**
	 *  \brief Проверка выдачи прерываний
	 *  
	 *  \param n - номер канала
	 *  \param line - основная/резервная линия
	 *  \param u - напряжение
	 *  \param t - длительность импульса
	 *	\return Признак успешности проверки
	 */
	bool check_interrupt(int n, int line, double u, double t);
	///Самотестирование
	void selfTest();
	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
private:
	///Связь с модулем
	friend class FOIModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Массив каналов прерываний
	static eInterruptChan InterruptChans[];
};
