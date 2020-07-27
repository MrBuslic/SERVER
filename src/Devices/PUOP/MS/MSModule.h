#ifndef MSDEVICE_H
#define MSDEVICE_H

#include "hwmodule.h"
#include <QObject>
#include "../OSC5/OSC5Module.h"

/**
*	\class MN8_Err
*	\brief Класс описывающий ошибки МН8И
*/
class MS_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MS_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	MS_Err(const char* msg, int err_code = -1) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class MSModuleDevice
*	\brief Класс устройств МС
*/
class MSModuleDevice : public HWMezonine
{
public:
	enum channel
	{
		CH_ALL = 0,
		CH_1,
		CH_2,
		CH_3,
		CH_4
	};

	enum syncSlope
	{
		SLOPE_UP = 0,  // TODO: confirm
		SLOPE_DOWN = 1 // TODO: confirm
	};
	/**
	*	\brief Конструктор класса MSModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	MSModuleDevice(ViRsrc _addr);
	///Деструктор класса MSModuleDevice
	~MSModuleDevice()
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
	
	void allow_input(bool allowFlag);
	void set_input(channel chan, syncSlope slope, bool startTimer, bool translateOut);

	void start(bool autoReset);

	void config_IRQ(channel chan, bool state);
	void reset_IRQ();
	bool is_ready(channel chan);
	
	long long int getTime(channel chan);
	int  queryTime(channel chan); // toProtocol
	//void waitForMeasurement();
	//void setMeasurementReady();
	OSC5Options getSMOSC5OptionsByFile(QString fname);
private:
	void defaultSMOSCOptionsToFile(QString fname);
	///Статус последней операции с драйвером
	ViStatus stat;

	HANDLE hWaitSignal;

	//static consts go here

	// максимальное время ожидания результата измерения
	static const int measurement_timeout = 1500; //INFINITE
	///Размер строки для самотестирования
	static const int max_buf_size = 255;
	friend class MSModule;
	OSC5Options def_osc5_opt;
};


/**
*	\class MSModule
*	\brief Класс модуля устройств МС
*/
class MSModule : public Dereferencer<MSModuleDevice>
{
private:
	///Конструктор класса MSModule
	MSModule();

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
	*	\brief Код модели из драйвера
	*	\return Код модели
	*/
	static int getModelCode();
	///Обновление списка устройств
	void RenewDevices();
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix() 
	{
		return "МС";
	}
	/**
	*	\brief Самотестирование
	*  
	*	\param device - имя устройства
	*/
	bool selfTest(const QString& device);
	static MSModule& Instance()
	{
		static MSModule inst;
		return inst;
	}
	MSModule(MSModule const&) = delete;
	MSModule& operator= (MSModule const&) = delete;
};

#endif