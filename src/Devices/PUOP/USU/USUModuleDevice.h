#ifndef KPRD_DEV
#define KPRD_DEV

#include "OLSModule.h"
typedef QList<int> CHAN_LIST;

enum USU_CODE_CHANS
{
	USU_1 = 16,
	USU_2 = 17
};


/**
*	\class KPRD_Err
*	\brief Класс обработки ошибок УСУ
*/
class USU_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса KPRD_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	USU_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class KPRDModuleDevice
*	\brief Класс устройства КПРД
*/
class USUModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса KPRDModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	USUModuleDevice(ViRsrc _addr);
	/**
	*  \brief Иницализация
	*
	*
	*/
	void init();
	/**
	*  \brief деинициализация
	*
	*
	*/
	void deinit();
	/**
	*  \brief Установка каналов
	*  \param chan_group - список каналов
	*
	*/
	void set_channels(const Chan_group& chan_group);
	/**
	*  \brief Считывание данных
	*  \param count - число данных
	*  \param raz - флаг размера
	*/
	void read_data(QString pathname, int count, bool raz);
	/**
	*  \brief Сохранение данных в файл
	*  \param pathname - путь
	*
	*/
	void savetofile_data(QString pathname);
	/**
	*  \brief Установка кода усу
	*  \param n - номер усу
	*
	*/
	void set_code_usu(int n);
	/**
	*	\brief Получение указателя на связанный ОЛС
	*	\return указатель на связанный ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
private:
	/**
	*	\brief Обработка ошибок. Получает внутренний текст ошибки по коду
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	void format_message(const char* msg, int err_code) const;
	
	

private:

	friend class USUModule;
	///Размер буфера для сообщения о результатах теста
	static const int max_buf_size = 256;
	///Группа номера выхода
	Chan_group code_group;
	QByteArray qbt_arr;
};

#endif