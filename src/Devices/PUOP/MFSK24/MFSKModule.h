#pragma once
#include "hwmodule.h"
#include "MBASEModule.h"

/**
*	\class MFSK_Err
*	\brief Класс описывающий ошибки МФСК24
*/
class MFSK_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MFSK_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MFSK_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};


/**
*	\class MFSKModuleDevice
*	\brief Класс устройств МФСК24
*/
class MFSKModuleDevice : public HWMezonine
{
public:
	/**
	*	\brief Конструктор класса MFSKModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MFSKModuleDevice(ViRsrc _addr) : HWMezonine(_addr)
	{
		init();
	}
	///Деструктор класса MFSKModuleDevice
	~MFSKModuleDevice()
	{
		//deinit();
	}
	/**
	*	\brief Инициализация устройства
	*	\detail Инициализация и деинициализация производятся при тестах ЦБК через ТПО ВК, 
	*	т.к. носители мезонинов не поддерживают одновременные сеансы
	*/
	void init();
	/**
	*	\brief Деинициализация устройства
	*	\detail Инициализация и деинициализация производятся при тестах ЦБК через ТПО ВК, 
	*	т.к. носители мезонинов не поддерживают одновременные сеансы
	*/
	void deinit();
	/**
	*	\brief Установка связи с носителем
	*	\param handle - сеанс связи с носителем
	*	\param _base_name - имя носителя
	*/
	void set_host(ViSession handle, QString _base_name);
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
	*	\brief Выдача импульса на канал
	*	\param channel - номер канала
	*	\param time - длительность импульса
	*	\return Признак успешности операции
	*/
	bool PulseChannel(int channel, int time=500);
	/**
	*	\brief Опрос канала
	*	\param channel - номер канала
	*	\return Признак успешности операции
	*/
	bool PollChannel(int channel);
	/**
	*	\brief Опрос маски каналов
	*	\param channelMask - маска каналов для опроса
	*	\return Признак успешности операции. (логическое умножение результатов)
	*/
	bool PollChannels(int channelMask);
	/**
	*	\brief Опрос маски каналов
	*	\param channelMask - маска каналов для опроса
	*	\return Признак успешности операции. (логическое сложение результатов)
	*/
	bool PollChannels2(int channelMask);
	/**
	*	\brief Выдача импульса на маску каналов
	*	\param channelMask - маска машин в виде битов, соответствующих парам контактов - до 24
	*	\param time - длительность импульса
	*	\return Признак успешности операции
	*/
	bool PulseChannels(int channelMask, int time=500);		
	/**
	*	\brief Подключение канала
	*	\param channel - номер канала
	*	\return Признак успешности операции
	*/
	bool SetChannel(int channel);
	/**
	*	\brief Подключение маски каналов
	*	\param channelMask - маска машин в виде битов, соответствующих парам контактов - до 24
	*	\return Признак успешности операции
	*/
	bool SetChannels(int channelMask);
	/**
	*	\brief Выдача импульса на маску каналов
	*	\param channelMask - маска машин в виде битов, соответствующих парам контактов - до 24
	*	\param time - длительность импульса
	*	\return Признак успешности операции
	*/
	bool PulseChannelsAsync(int channelMask, int time=500);
	/**
	*	\brief Отключение канала
	*	\param channel - номер канала
	*	\return Признак успешности операции
	*/
	bool UnsetChannel(int channel);
	/**
	*	\brief Отключение маски каналов
	*	\param channelMask - маска машин в виде битов, соответствующих парам контактов - до 24
	*	\return Признак успешности операции
	*/
	bool UnsetChannels(int channelMask);
private:
	///Статус последней операции с драйвером
	ViStatus stat;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Физическое число каналов устройства
	static const int CHANNELS = 24;

	friend class MFSKModule;
};

/**
*	\class MFSKModule
*	\brief Класс модуля устройств МФСК24
*/
class MFSKModule : public Dereferencer<MFSKModuleDevice>
{
private:
	///Конструктор класса MFSKModule
	MFSKModule();

	friend struct Loki::CreateUsingNew<MFSKModule>;
	friend class MBASEModule;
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
	
public:
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
	*/
	bool selfTest(const QString& device);
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Код модели из драйвера
	*	\return Код модели
	*/
	static int getModelCode();
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix() {return "МФСК24";}

};

SINGLETON_DEF(MFSKModule);