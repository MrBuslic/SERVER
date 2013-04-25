#pragma once
#include "hwmodule.h"
#include "OLSModule.h"
typedef QList<int> CHAN_LIST;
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

/**
*	\class KPRMModuleDevice
*	\brief Класс устройства КПРМ
*	Оставлено для КПРМ, если он появится
*/
class KPRMModuleDevice : public HWDevice
{
public:
	/**
	*	\brief Конструктор класса KPRMModuleDevice
	*	\param _addr - адрес устройства. в данном случае заглушка
	*/
	KPRMModuleDevice(ViRsrc _addr);
	~KPRMModuleDevice(){}
	///Инициализация КПРМ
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
	void format_message(const char* msg, int err_code)
	{
		char tmp[max_buf_size];
		//unkprm_error_message (handler, err_code, tmp); В каркасе нет места ошибкам
		throw KPRM_Err((boost::format(msg) % err_code % tmp).str().c_str(), err_code);
	}
	///Выдача группы каналов через ОЛС
	void set_channels(const Chan_group& chan_group);
	///Суммирование групп каналов для сохранения установленных значений
	void add_channels(Chan_group& _group, int n = 0);
	/**
	*	\brief Переключение антенны
	*	\param channels - массив каналов для переключения антенны
	*/
	bool toggle_ant(const CHAN_LIST& channels);
	/**
	*	\brief Переключение режима работы (ПИ15, ПИ8, ВТФ)
	*	\param channels - массив каналов для переключения антенны
	*/
	bool toggle_rezh(const CHAN_LIST& channels);
	/**
	*	\brief Установка литеры КПРМ
	*	\param code_0 - частота КПРМ
	*/
	void set_kprm_freq(int code_0);
	/**
	*	\brief Получение указателя на связанный ОЛС
	*	\return указатель на связанный ОЛС
	*/
	boost::shared_ptr<OLSModuleDevice> ols()
	{
		return wanted_device<OLSModuleDevice>("ОЛС");
	}
private:
	///Группа каналов для переключения антенн
	Chan_group ant_group;
	///Группа каналов для установки литеры
	Chan_group freq_group;
	///Группа каналов для переключения режимов
	Chan_group rezh_group;

	///Связь с модулем
	friend class KPRMModule;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
};

/**
*	\class KPRDModule
*	\brief Класс модуля КПРМ
*/
class KPRMModule : public Dereferencer<KPRMModuleDevice>
{
private:
	///Конструктор класса KPRMModule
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
	///Соответствия названий антенн номерам каналов ОЛС
	QMap<QString, OLS3_CHANNELS> vhod_ant;
	///Соответствия названий режимов номерам каналов ОЛС
	QMap<QString, CHAN_LIST> rezh_arr;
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
		return "КПРМ";
	}
	/**
	*	\brief Переключение антенны
	*	\param ANT - имя антенны
	*	\return Признак успешности операции
	*/
	bool toggle_ant(QString ANT);
	/**
	*	\brief Переключение режима
	*	\param REZH - имя режима
	*	\return Признак успешности операции
	*/
	bool toggle_rezh(QString REZH);
	/**
	*	\brief Переключение литеры
	*	\param code - код частоты
	*	\return Признак успешности операции
	*/
	bool set_kprm_freq(int code);
};
SINGLETON_DEF(KPRMModule);

