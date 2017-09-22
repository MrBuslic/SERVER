#ifndef MBK4_DEV
#define MBK4_DEV

#include "HWModule.h"
#include "OLSModule.h"

/**
*	\class MBK4_Err
*	\brief Класс обработки ошибок КПРД
*/
class MBK4_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса KPRD_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MBK4_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class MBK04ModuleDevice
*	\brief Класс устройства КПРД
*/
class MBK04ModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса KPRDModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	MBK04ModuleDevice(ViRsrc _addr);
	///Инициализация
	void init();
	void deinit();
	/**
	*	\brief Установка частоты управляющего ОЛС
	*	\param _freq - частота для установки
	*/
	bool set_output_freq(float _freq);

	/**
	*	\brief Получение указателя на связанный ОЛС
	*	\return указатель на связанный ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols(int num)
	{
		return olses[num];
	}
	void set_ols_by_num(int num, boost::shared_ptr<HWDevice> _dev)
	{
		olses[num] = boost::dynamic_pointer_cast<OLSModuleDevice, HWDevice>(_dev);
		olses[num]->mbk04_init();
	}
	void set_ols_data(int num, int _periods, const QByteArray& _mask, const QByteArray& _values);
	void start_gen();
	void wait_received(int _periods, int _devices);
	void get_state();
	QList<QByteArray> read_data(int _periods, int _devices);
private:
	QMap <int, boost::shared_ptr<OLSModuleDevice> > olses;
	
	/**
	*	\brief Обработка ошибок. Получает внутренний текст ошибки по коду
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	void format_message(const char* msg, int err_code) const;
	/**
	*	\brief Обработка ошибок. По коду выполнения определяет дальнейшие действия
	*/
	void throw_error(int stat);

private:
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	friend class MBK04Module;
	///Текущая частота связанного ОЛС
	float cur_ols_freq;

};

#endif