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

///Класс описывающий ошибки ФОИ
class FOI_Err : public std::exception
{
public:

	FOI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

///Класс устройств ФОИ
class FOIModuleDevice : public QObject, public HWDevice
{
	Q_OBJECT
public:
	FOIModuleDevice(ViRsrc _addr);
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
	 * к исходному сообщению msg
	 *  
	 *  \param n - номер канала
	 *  \param line - основная/резервная линия
	 *  \param u - напряжение
	 *  \param t - длительность импульса
	 */
	int run_interrupt(short n, short line, double u, double t);
	bool check_interrupt(int n, int line, double u, double t);
	void selfTest();
	ViRsrc get_rsrc_addr()
	{
		return addr;
	}
public slots:
	void timer_timeout()
	{
		time_ended = true;
	}
private:
	ViRsrc addr;
	bool time_ended;
	///Связь с модулем
	friend class FOIModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	static eInterruptChan InterruptChans[];
};
