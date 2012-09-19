#pragma once
#include "hwmodule.h"
#include <bitset>
#include <qt/qthread.h>

class MBKOI_Err : public std::exception
{
public:

	MBKOI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	int code;
};

class BKOI_Sender;

class MBKOIModuleDevice : public HWMezonine
{

public:
	/**
	 *  \brief Режим признака
	 *  MAJOR_2_3 - по мажоритарному сравнению 2 из 3 признаков всех каналов
     *  CHAN_1 - по признакам канала 1
     *  CHAN_2 - по признакам канала 2
     *  CHAN_3 - по признакам канала 3
	 */
    enum CHANNEL_TRANS_MODE 
    {
        MAJOR_2_3 = 0,
        CHAN_1,
        CHAN_2,
        CHAN_3
    };

    MBKOIModuleDevice(ViRsrc _addr);
    ~MBKOIModuleDevice()
	{
		deinit();
	}

	void init();

	void deinit();
	void set_host(ViSession handle, QString _base_name);
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	ViSession get_base_handler() const
	{
		return base_handle;
	}
	QString get_base_name() const
	{
		return base_name;
	}
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}

	/**
	 *  \brief Установка режима инверсии на каналах
	 *  
	 *  Установка инверсного режима на каналах, для которых аргумент == false
	 */
    void setInfoOutputMode(bool ch1, bool ch2, bool ch3);

	/**
	 *  \brief Задание объёма передаваемых данных
	 *  
	 *  Данная функция указывает общий размер данных на передачу.
	 *  
	 *  \param length - полное количество данных на передачу
	 */
    void setDataLength(int length);

	/**
	 *  \brief Передача данных
	 *  
	 *  Данная функция загружает в инструмент данные на передачу.
     *  При загрузке данная функция может вызываться несколько раз для загрузки 
     *  данных небольшими блоками, для чего указывается смещение текущего 
     *  блока данных относительно начала всех данных.
	 *  
	 *  \param data - массив данных на передачу
	 *  \param length - смещение указанного массива данных относительно начала блока данных на передачу
	 */
    void loadData(const std::vector<ViInt8>& data, int dataOffset = 0, bool doNotSave = false);

	/**
	 *  \brief Запуск передачи 
	 *  
	 *  Данная функция производит запуск передачи с предварительно установленными параметрами
	 *  \param cycle - режим передачи. False - однократная передача, 
     *  true - циклическая передача до вызова останова
	 */
    void start(bool cycle = true);

	/**
	 *  \brief Останов передачи 
	 *  
	 *  Данная функция производит останов запущенного процесса передачи.
	 */
    void stop();

	/**
	 *  \brief Сброс
	 *  
	 *  Данная функция производит сброс инструмента в состояние по умолчанию.
	 */
    void reset();

	/**
	 *  \brief Выбор каналов
	 *  
	 *  Данная функция указывает, какие каналы будут участвовать в обмене.
     *  Значение true задействует канал в обмене, false - исключает его.
	 */
    void enableOutputs(bool ch1, bool ch2, bool ch3);

	/**
	 *  \brief Управление передачей
	 *  
	 *  Данная функция определяет, от какого канала будет идти управление передачей. 
     *  При управлении передачей от какого-либо канала (либо по мажоритарному признаку) 
     *  выдача очередных данных производится тогда, когда нормально переданы данные по 
     *  указанному каналу (или по 2 из 3).
     *
	 *  \param mode - управляющий канал
	 */
    void setTransChannel(CHANNEL_TRANS_MODE mode);

	/**
	 *  \brief Синхронизация передачи
	 *  
	 *  Данная функция конфигурирует правила использования импульсов синхронизации 
     *  (строчных, тактовых, кадровых, стробов разрешения).
	 */
    void configSync(CHANNEL_TRANS_MODE ch1mode, CHANNEL_TRANS_MODE ch2mode, CHANNEL_TRANS_MODE ch3mode);
    bool IsBusy(); // true - свободен, false - занят


    // true - прямая информация, false - инверсная
    void StoreConfiguration(CHANNEL_TRANS_MODE syncSrc, bool ch1mode, bool ch2mode, bool ch3mode);
    bool ImSP_Set()  const 
	{ 
		return imSP; 
	};
    bool ParSP_Set() const 
	{ 
		return parSP; 
	};

    bool IsInTransmitCycle();

    bool StartTransmitCycle();
    void TransmitCycle();
    bool StopTransmitCycle();

	void ReapplyLatestConfig();

private:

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

private:
	friend class MBKOIModule;
	static const int max_buf_size = 256;

    ViSession          base_handle;
	ViRsrc             addr;
	int                slot;
	QString            base_name; 

    bool               imSP, parSP; // признаки ИМ_СП и ПАР_СП

    // Сохранённая конфигурация передачи
    CHANNEL_TRANS_MODE syncSource;
    std::bitset<3>     outputModes; 

    // Копия последнего загруженного блока данных
    std::vector<ViInt8> latestData;

    friend class BKOI_Sender;
    boost::shared_ptr<BKOI_Sender> dataSender;
};


class MBKOIModule : public Dereferencer<MBKOIModuleDevice>
{
private:
	MBKOIModule();

	void format_message(const char* msg, int err_code);
	friend struct Loki::CreateUsingNew<MBKOIModule>;
	static int getModelCode();
public:
	void connectExits(int exit1, int exit2);
	bool selfTest(const QString& device);
	void RenewDevices();
	static QString getNamePrefix() {return QString("МБКОИ");}
private:
	friend class MBASEModule;
};

class BKOI_Sender : public QThread
{
    Q_OBJECT
public:
    BKOI_Sender(MBKOIModuleDevice* pParent)
        : stopRequest(false), parent(pParent) {};

    void run();
    void resetAndPostData();
    void stop();

    void toLog(const QString& str);
private:
    MBKOIModuleDevice* parent;
    bool stopRequest;
};

SINGLETON_DEF(MBKOIModule);