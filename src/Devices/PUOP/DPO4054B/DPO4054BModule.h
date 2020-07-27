#pragma once
#include "hwmodule.h"
#pragma warning (push, 0)
#include <QTcpSocket>
#pragma warning (pop)
#include <QTimer>
/**
*	\class DPO4054B_Err
*	\brief Класс описывающий ошибки DPO4054B
*/
class DPO4054B_Err : public std::exception
{
public:
	/**
	*	\brief Конструктор класса N9010A_Err
	*	\param msg - текст сообщения
	*	\param err_code - код ошибки
	*/
	DPO4054B_Err(const char* msg, int err_code) : std::exception(msg), code(err_code){}
	///Код ошибки
	int code;
};

/**
*	\class NRPZModuleDevice
*	\brief Класс устройств NRP-Z
*/
class DPO4054BModuleDevice : public QObject, public HWDevice
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса DPO4054BModuleDevice
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	DPO4054BModuleDevice(ViRsrc _addr);
	ViStatus rssmf_init2(ViRsrc  resourceName,
    ViBoolean   idQuery,
    ViBoolean   resetDevice,
    ViSession*  instrSession);
	///Деструктор класса N9010AModuleDevice
	~DPO4054BModuleDevice();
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
	*	\brief Функция запуска и получения результата измерения мощности
	*	\return Результат измерения мощности
	*/

	///Инициализация устройства
	void init();
	///Деинициализация устройства
	void deinit();
	bool selfTest();
private:
	///Связь с модулем
	friend class DPO4054BModule;
	double power;
	///Размер строки для самотестирования
	static const int max_buf_size = 256;
	///Сокет связи с устройством
	QTcpSocket rs_socket;
public:

	void autoset();
	void scale_hor(int val, QString units);
	void scale_vert(int ch, int val, QString units);
	void TriggerLevel(int ch, int val, QString units);
	void singleSeq();
	void save_oscill(QString name, int ch);
	void set_trigger(QString mode);
	void save_image(QString fname);
	void select_channel(QString sost, int ch);
	void stop_pusk(QString SOSTOYANIE);
	void default_setup();
	void singleSeqPause(int val);
public slots:
	void SlotSingleSeq();
};


/**
*	\class DPO4054BModule
*	\brief Класс модуля устройств Tektronix DPO4054B
*/
class DPO4054BModule : public Dereferencer<DPO4054BModuleDevice>
{
private:
	///Конструктор класса DPO4054BModule
	DPO4054BModule();

public:
	///Обновление списка устройств
	void RenewDevices();
	/**
	 *  \brief Самотестирование
	 *  
	 *  \param device - имя устройства
	 */
	bool selfTest(const QString& device);
	/**
	*	\brief Возвращает текстовое имя модуля для его идентификации
	*	\return Имя модуля
	*/
	static QString getNamePrefix()
	{
		return "DPO4054B";
	}
	static bool found;
	static DPO4054BModule& Instance()
	{
		static DPO4054BModule inst;
		return inst;
	}
	DPO4054BModule(DPO4054BModule const&) = delete;
	DPO4054BModule& operator= (DPO4054BModule const&) = delete;
};
