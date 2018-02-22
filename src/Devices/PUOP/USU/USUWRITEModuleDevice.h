#ifndef USUWRITE_DEV
#define USUWRITE_DEV

#include "OLSModule.h"
typedef QList<int> CHAN_LIST;

enum USU_WRITE_CHANS
{
	USU_WRITE_1 = 0,
	USU_WRITE_16 = 15
};


/**
*	\class KPRD_Err
*	\brief Класс обработки ошибок УСУ
*/
class USUWR_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса KPRD_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	USUWR_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class USUWRITEModuleDevice
*	\brief Класс устройства КПРД
*/
class USUWRITEModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса USUWRITEModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	USUWRITEModuleDevice(ViRsrc _addr);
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

	void set_data(bool RAZR, QString _filename);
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

	friend class USUWRITEModule;
	///Размер буфера для сообщения о результатах теста
	static const int max_buf_size = 256;
	///Группа номера выхода
	Chan_group write_group;
	QByteArray qbt_arr;
};

#endif