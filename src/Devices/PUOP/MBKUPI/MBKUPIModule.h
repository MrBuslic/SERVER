#pragma once
#include "hwmodule.h"
#include <tuple>

#pragma warning (push, 0)
#include <QVector>
#include <qtimer.h>
#pragma warning (pop)

#ifdef TEST_ENV
#include <bitset>
#endif

/**
 *!\class MKPRM_Err
 *	\brief Генератор исключений
 *	
 */
class MBKUPI_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса MKPRM_Err
	*/
	MBKUPI_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код исключения
	int code;
};
/**
 *!\class MKPRMModuleDevice
 * \brief Устройство МКПРМ
 */
class MBKUPIModuleDevice : public QObject, public HWMezonine
{
public:
	/**
	*	\brief Конструктор класса MKPRMModuleDevice
	*/
	MBKUPIModuleDevice(ViRsrc _addr);
	~MBKUPIModuleDevice()
	{
		deinit();
	}
	/**
	 *  \brief Инициализиция и подключение к носителю
	 */ 
	void init();
	/**
	 *  \brief Отключение от носителя
	 */ 
	void deinit();
	/**
	 *  \brief Присоединение мезонина к носителю
	 *	\param handle - сеанс связи с носителем
	 *	\param _base_name - имя носителя
	 */ 
	void set_host(ViSession handle, QString _base_name);
	/**
	 *  \brief задает номер носителя в мезонине
	 */
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	/**
	 *  \brief Возвращает сеанс связи с инструментом
	 */ 
	ViSession get_base_handler() const
	{
		return base_handle;
	}
	/**
	 *  \brief Возвращает имя носителя 
	 */ 
	QString get_base_name() const
	{
		return base_name;
	}
	/**
	 *  \brief Возвращает VXI адрес носителя
	 */ 
	ViRsrc get_rsrc_addr() const
	{
		return addr;
	}
	/*
	*	\brief Запуск приема данных
	*/
	void start();
	/*
	*	\brief Останов приема данных
	*/
	void stop();
	///Режимы чтения данных
	enum modes {BLOCK = 0, CYCLE};
	/*
	*	\brief Задание режима чтения данных
	*	\param mode - режим
	*	\param size - размер блока(для блочного / пакета (для непрерывного) режима) в байтах
	*/
	void setWorkMode(int mode, int size);
	/*
	*	\brief Сброс в состояние по умолчанию
	*/
	void reset();
	/*
	*	\brief Запрос готовности данных
	*	\param need_data - требуемое количество принятых данных
	*/	
	bool readyData(int need_data);
	/*
	*	\brief Чтение данных принятых в блочном режиме
	*	\param size - размер приемного буфера
	*	\param start_byte - индекс первого байта
	*	\param byte_count - количество байт
	*	\param data1 - массив данных канала 1
	*	\param data2 - массив данных канала 2
	*	\param data3 - массив данных канала 3
	*/	
	void readBlock(const int& size, int start_byte, int byte_count,  ViInt8* data1, ViInt8* data2, ViInt8* data3);
	/*
	*	\brief Чтение очередного принятого пакета данных
	*	\param size - размер приемного буфера
	*	\param byte_count - количество принятых байт
	*	\param data1 - массив данных канала 1
	*	\param data2 - массив данных канала 2
	*	\param data3 - массив данных канала 3
	*/	
	void readPacket(ViInt32 size, long& byte_count, ViInt8* data1, ViInt8* data2, ViInt8* data3);
	/*
	*	\brief Выделение памяти
	*	\param bytes - размер памяти в байтах
	*/	
	void allocMemory(long bytes);
	/*
	*	\brief Конфигурация источника сигнала сопровождения приема
	*	\param src1 - сигнал сопровождения канала 1
	*	\param src2 - сигнал сопровождения канала 2
	*	\param src3 - сигнал сопровождения канала 3
	*/
	void configSync(int src1, int src2, int src3);
private:
	boost::shared_array<BYTE> basic_frames_data;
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
	///Сеанс связи с инструментом
	ViSession base_handle;
	///VXI адрес носителя
	ViRsrc addr;
	///Номер слота в мезонине
	int slot;
	///Базовое имя
	QString base_name; 
	///Вспомогательный буфер
	static const int max_buf_size = 256;
	friend class MBKUPIModule;
};

/**
 *!\class MKPRMModule
 *	\brief Модуль для устройств (контроллер КПРМ)
 *	
 */
class MBKUPIModule : public Dereferencer<MBKUPIModuleDevice>
{
private:
	/**
	*	\brief Конструктор класса MKPRMModule
	*/
	MBKUPIModule();

	friend struct Loki::CreateUsingNew<MBKUPIModule>;
public:
	void RenewDevices();
	/*
	*	\brief Возвращает строковое имя модуля
	*	\return Строковое имя модуля
	*/
	static QString getNamePrefix()
	{
		return QString("МБКУПИ");
	}
	/*
	*	\brief Самоконтроль
	*	\param device - имя устройства
	*	\return Флаг успешности самоконтроля
	*/
	bool selfTest(const QString& device);
	/*
	*	\brief Возвращает код носителя
	**	\return код носителя
	*/
	static int getModelCode();
private:
	friend class MBASEModule;
};

SINGLETON_DEF(MBKUPIModule);