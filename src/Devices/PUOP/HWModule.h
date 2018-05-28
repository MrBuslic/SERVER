#pragma once

#pragma warning (push, 0) 

#include <winsock2.h>

#include <QMap>
#include <QList>
#include <QStringList>
#include <QVariantList>
#include <QFile>
#include <QTextStream>
#include <QSerialPort>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <Visa.h>
#include "../../COMMonitor/monitor_rpc.h"
#include "../../tools/log_message.hpp"

#pragma warning (pop)

#ifdef _TEST_FACILITY_
  #define TESTABLE virtual
#else
  #define TESTABLE
#endif

#include "RMinit.h"

///Общий класс для устройств
class HWDevice : public boost::noncopyable
{
public:
	///Конструктор класса HWDevice по умолчанию
	HWDevice();
	/**
	*	\brief Конструктор HWDevice с передачей адреса
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	HWDevice(ViRsrc _addr) : tested(false), addr(_addr) {}
	///Деструктор класса HWDevice
	virtual ~HWDevice(){};
	
	///Указатель на сеанс устройства
	ViSession handler;
	typedef QMap<QString, boost::shared_ptr<HWDevice> > WANTED_LIST;
	///Список требуемых устройств
	WANTED_LIST wanted_list;
	/**
	*	\brief Сохранение указателя на зависимое устройство
	*	\param dev_name - имя устройства
	*	\param val - указатель на устройство
	*/
	void set_Adr(const QString& dev_name, boost::shared_ptr<HWDevice> val)
	{
		wanted_list[dev_name] = val;
	}

	/**
	*	\brief Получение указателя на зависимое устройство
	*	\param _name - имя устройства
	*	\return Указатель на устройство
	*/
	template <class T>
	boost::shared_ptr<T> wanted_device(QString _name)
	{
		WANTED_LIST::iterator itr;
		if ((itr = wanted_list.find(_name)) == wanted_list.end())
			throw std::exception("Указанное устройство не ожидается");
		if (itr.value() == NULL)
			throw std::exception("Зависимость не указана");
		return boost::dynamic_pointer_cast<T, HWDevice>(itr.value());
	}
	///Признак протестированного устройства
	bool tested;
	///Возвращает VXI адрес устройства
	ViRsrc get_rsrc_addr()
	{
		return const_cast<ViRsrc>(addr.c_str());
	}
	///Инициализация устройства
	virtual void init() = 0;
	///Деинициализация устройства
	virtual void deinit() = 0;
private:
	///Логический адрес устройства на шине VXI
	std::string addr;
};

///Класс для SCPI устройств
class SCPIDevice : public QThread, public HWDevice
{
	Q_OBJECT
public:
	SCPIDevice(const char* _addr) : HWDevice(ViRsrc(_addr)), append_channel(true)
	{
		QString tmp_addr(_addr);
		QStringList tmp_addr_list = tmp_addr.split(":");
		scpi_addr = tmp_addr_list.at(0);
		scpi_port = tmp_addr_list.at(1).toInt();
		add_str = QString(", (@%1)").arg(tmp_addr_list.at(2));
	}
	///Сокет для соединения
	QTcpSocket scpi_socket;
	///Отправка команды с ответом
	QString queryCommand(QString command);
	///Отправка команды
	void sendCommand(QString command);
	///Адрес соединения
	QString scpi_addr;
	///Порт соединения
	int scpi_port;
	///Добавочная строка при выдаче команд (модульный Agilent требует передачи номера канала)
	QString add_str;
	QMutex ps_mutex;
protected:
	class ChannelSuffixDisabler
	{
		SCPIDevice* owner;
	public:
		ChannelSuffixDisabler(SCPIDevice* parent) : owner(parent)
		{
			owner->append_channel = false;
		}

		~ChannelSuffixDisabler()
		{
			owner->append_channel = true;
		}
	};

	bool append_channel;
public:
	ChannelSuffixDisabler GetChanSuffixDisabler()
	{
		return ChannelSuffixDisabler(this);
	}

	public slots:
	void sendCommandSlot(QString command);
	void queryCommandSlot(QString command, QString* result);
signals:
	void sendCommandSignal(QString command);
	void queryCommandSignal(QString command, QString* result);

protected:
	void run();
};

class COMObject : public QObject
{
	Q_OBJECT
public:
	COMObject(QString params);
	///Порт для соединения
	QSerialPort* sPort;
	///Имя порта
	QString port_name;
	int baud_rate;
	int parity;
	int data_bits;
	int stop_bits;
	int flow_control;
	QString device_name;
	bool search_finished = false;

public slots:
	void sendCommandSlot(QString command);
	void queryCommandSlot(QString command, QString* result);

private:
	void connect_com_port();
	void ensure_connection();
	void search_com_port();
	int err;
};

///Класс для COM устройств
class COMDevice : public QThread, public HWDevice
{
	Q_OBJECT
public:
	COMDevice(const char* _addr) : HWDevice(ViRsrc(_addr)), com_port(NULL)
	{

	}
	COMObject* com_port;
	///Отправка команды с ответом
	QString queryCommand(QString command);
	///Отправка команды
	void sendCommand(QString command);
	QMutex ps_mutex;

signals:
	void sendCommandSignal(QString command);
	void queryCommandSignal(QString command, QString* result);

protected:
	void run();
};


/**
*	\class HWMezonine
*	\brief Класс для мезонинов
*/
class HWMezonine : public HWDevice
{
public:
	/**
	*	\brief Конструктор HWMezonine
	*	\param _addr - логический адрес устройства на шине VXI
	*/
	HWMezonine(ViRsrc _addr) : HWDevice(_addr), connected_to_host(false) {}
	///Деструктор класса HWMezonine
	virtual ~HWMezonine(){}
	/**
	*	\brief Запоминание номера слота в носителе
	*	\param _slot - номер слота
	*/
	void set_slot(int _slot)
	{
		slot = _slot;
	}
	/**
	*	\brief Запрос номера слота в носителе
	*	\return Номер слота в носителе
	*/
	int get_slot()
	{
		return slot;
	}
	/**
	 *  \brief Возвращает сеанс связи с инструментом
	 *	\return Сеанс связи с инструментом
	 */ 
	ViSession get_base_handler() const
	{
		return base_handle;
	}
	/**
	 *  \brief Возвращает имя носителя 
	 *	\return Имя носителя
	 */ 
	QString get_base_name() const
	{
		return base_name;
	}
	/**
	*	\brief Установка связи с носителем
	*	\param handle - сеанс связи с носителем
	*	\param _base_name - имя носителя
	*/
	virtual void set_host(ViSession handle, QString _base_name) = 0;
	///Признак установленного соединения с носителем
	bool connected_to_host;
protected:
	///Сеанс связи с носителем
	ViSession base_handle;
	///Номер слота в мезонине
	int slot;
	///Имя носителя
	QString base_name;

};

#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;

//#define s(y) S##y::Instance()

/**
*	\class ErrorLog
*	\brief Класс для логирования
*/
class ErrorLog
{
public:
	/**
	*	\brief Запись строки
	*	\param msg - текст сообщения
	*/
	void writeln(const QString& msg)
	{
		err_out << msg << "\n";
		flush();
	}
	/**
	*	\brief Запись текста
	*	\param msg - текст сообщения
	*/
	void write(const QString& msg)
	{
		err_out << msg;
		flush();
	}
	///Запись буфера на диск
	void flush()
	{
		err_file.flush();
	}
private:
	///Конструктор класса ErrorLog
	ErrorLog() : err_file ("c:\\err_log.txt"), err_out(&err_file)
	{
		err_file.open(QIODevice::WriteOnly | QIODevice::Text);
		err_out.setCodec("UTF-8");
	}
	///Деструктор класса ErrorLog
	~ErrorLog()
	{
		err_file.close();
	}
	///Файл для записи
	QFile err_file;
	///Поток для записи
	QTextStream err_out;
	friend struct Loki::CreateUsingNew<ErrorLog>;
};

SINGLETON_DEF(ErrorLog);


///Класс для передачи сигналов всем подключенным клиентам
//Т. к. все клиенты создают свой экземпляр сервера, действия, вызванные одним клентом, не видны другим клиентам.
//Поэтому нужен объект, который будет общим у всех серверов, выдающий сигналы клиентам об изменении состояния устройств и сообщения в протокол и журнал
class SignalClass : public QObject, public boost::noncopyable
{
	Q_OBJECT
public:
	///Конструктор класса SignalClass
	SignalClass()
	{

	}
	std::shared_ptr<RPC_monitor_SLOT_Object> get_Monitor()
	{
		return monitor_slot_thr.get_monitor_obj();
	}
	std::shared_ptr<RPC_SLOT_Object> get_Slot_obj()
	{
		return monitor_slot_thr.get_obj();
	}
	std::shared_ptr<RPC_SIGNAL_Object> get_Signal_obj()
	{
		return monitor_signal_thr.get_obj();
	}
	bool Init(const QString& _addr, int _slot_port, int _signal_port)
	{
		if (!monitor_slot_thr.isRunning())
		{
			monitor_slot_thr.set_connection_params(_addr, _slot_port);
			monitor_slot_thr.start();
		}
		if (!monitor_slot_thr.wait_connected(3))
			return false;
		if (_signal_port)///не нужны сигналы во втором сервере и кадровом.
		{
			if (!monitor_signal_thr.isRunning())
			{
				monitor_signal_thr.set_connection_params(_addr, _signal_port);
				monitor_signal_thr.start();
			}
			if (!monitor_signal_thr.wait_connected(3))
				return false;
		}
		return true;
	}
	QString time_stamp()
	{
		QString tmp;
		if (monitor_slot_thr.isRunning() && monitor_slot_thr.get_obj()->is_connected())
			get_Monitor()->timeStamp(tmp);
		else
			tmp = QTime::currentTime().toString("hh:mm:ss.zzz ");
		return tmp;
	}
private:
	RPC_monitor_SLOT_Thread monitor_slot_thr;
	RPC_monitor_SIGNAL_Thread monitor_signal_thr;
public slots:
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(const QString& message)
	{
		emit toProtocols(time_stamp()+message);
	}
	void toFrameLog(const QString& message)
	{
		emit toFrameLogs(time_stamp()+message);
	}
	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(const QString& message, 
		ClientMessage::MsgTypes msgType = ClientMessage::msgDebugLogging)
	{
		emit toLogs(time_stamp()+message, static_cast<int>(msgType));
	}
	
	/**
	 *  \brief Изменение статуса устройств
	 *
	 *  \param key - имя устройств
	 *  \param status - статус устройства
	 *  \param time - временная привязка
	 */
	void changeStatusFunc(QString key, QString status, QString time)
	{
		emit changeStatus(key, status, time);
	}
signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в кадровый журнал
	 *	\param message - текст сообщения
	 */
	void toFrameLogs(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в протокол
	 *	\param message - текст сообщения
	 */
	void toProtocols(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLogs(QString message, int msgType);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение об изменении статуса устройства
	 *	\param key - имя устройства
	 *	\param status - статус
	 *  \param time - временная метка
	 */
	void changeStatus(QString key, QString status, QString time);
	/**
	 *
	 *  \brief Информирование клиентов о изменении списка адресов подключенных клиентов
	 *
	 *  \param addr_list - список адресов подключенных клиентов
	 */
	void client_list_updated(QStringList addr_list);
	void timeStamp(QString& tim_str);
};

SINGLETON_DEF(SignalClass);
/**
 *	\brief Базовый класс модулей устройств
 *
 *	На основе этого класса формируются классы-синглтоны модулей. Каждый модуль обеспечивает взаимодействие с реальным физическим устройством МКПА.
 *	Различные режимы или каналы с архитектурной точки зрения представляются в виде устройств и наследуются от #HWDevice - это уникальные настройки аппаратного обеспечения, 
 *	обеспечивающие возможность переключения между режимами, каналами, различными устройствами одно типа в рамках класса наследника HWModule.
 */
class HWModule : public boost::noncopyable
{
public:
	typedef QMap<QString, boost::shared_ptr<HWDevice> > DEVICE_LIST;
	///Конструктор класса HWModule
	HWModule(){};
	///Деструктор класса HWModule
	virtual ~HWModule(){};

	/**
	 *	\brief Интерфейсная функция вызова программы самотестирования устройства
	 *	\param device - идентификатор тестируемого устройства
	 */
	virtual bool selfTest(const QString& device) = 0;

	///Функция для выявления новых устройств и инициализации их
	virtual void RenewDevices() = 0;

	///добавление зависимости на устройство
	virtual HWModule& CreateDep(QString dep_name, QString dev_name, boost::shared_ptr<HWDevice> _dev)
	{
		switchDevice(dep_name);
		cur_device->set_Adr(dev_name, _dev);
		return *this;
	}

	/**
	 *	\brief Получение текущего сообщения об ошибке
	 */
	virtual QString getErrorMsg()
	{
		return err_msg;
	}

	/**
	 *	\brief Добавление устройства к списку устройтв
	 *
	 *	Требование к параметру функции - класс параметра должен быть отнаследован от #HWDevice
	 *	\param device_name - идентификатор добавляемого устройства
	 */
	template <class T>
	boost::shared_ptr<T> AddDevice(const QString& device_name, const char * addr)
	{
		DEVICE_LIST::iterator itr = lst_device.find(device_name);
		if (itr != lst_device.end())
			return boost::static_pointer_cast<T, HWDevice>(*itr);
		boost::shared_ptr<T> res = boost::shared_ptr<T>(new T(/*делается из-за странной необходимости VXI устройств потреблять неконстантный указатель на строку с адресом*/
																const_cast<ViRsrc>(addr)));
		lst_device[device_name] = res;
		cur_device = lst_device[device_name];
		return res;
	}
	/**
	*	\brief удалить устройство из списка
	*
	*	Требование к параметру функции - класс параметра должен быть отнаследован от #HWDevice
	*	\param device_name - идентификатор добавляемого устройства
	*/
	void DeleteDevice(const QString& device_name)
	{
		DEVICE_LIST::iterator itr = lst_device.find(device_name);
		if (itr != lst_device.end())
			lst_device.erase(itr);
	}
	/**
	 *  \brief Добавление устроства с именем dep_nmae в список зависимых
	 *
	 *  \param dep_name - имя устройства
	 */
	void add_dep(const QString& dep_name)
	{
		dep_list.push_back(dep_name);
	}


	/**
	 *	\brief Поиск устройств с соответствующим кодом модели
	 *
	 *	Требование к параметру функции - класс параметра должен быть отнаследован от #HWDevice
	 *	\param device_name - идентификатор добавляемого устройства
	 */
	template <class T>
	void SearchDevices(QString name_prefix, int model_num)
	{
		model_num = model_num&0xFFF;
		try
		{
			if(SRMinit::Instance().Empty(model_num))
				throw std::exception(QString("Не найдены устройства модуля %1").arg(name_prefix).toLocal8Bit());
			const RMinit::DEVS& devices = SRMinit::Instance().GetDeviceDesc(model_num);

#ifdef FIRST_SERVER
			QString crate_str = " крейт 1";
#elif SECOND_SERVER
			QString crate_str = " крейт 2";
#elif THIRD_SERVER
			QString crate_str = " крейт 3";
#elif BKOI1_SERVER
			QString crate_str = " БЭ104";
#elif BKOI2_SERVER
			QString crate_str = " БЭ105";
#else
			QString crate_str = "";
#endif //SECOND_SERVER
			for(RMinit::DEVS::const_iterator itr = devices.begin(); itr != devices.end(); ++itr)
			{
				try
				{
					QString tmp_name_prefix = name_prefix;
					if (itr->second != NOT_VXI_SLOT)
						tmp_name_prefix += QString(" слот %1").arg(itr->second);
					AddDevice<T>(QString("%1 л.а. %2").arg(tmp_name_prefix).arg(itr->first.c_str())+crate_str, itr->first.c_str());
				}
				catch(std::exception& err)
				{
					SErrorLog::Instance().writeln(QString(err.what()));
				}
			}
				//AddDevice<T>(name_prefix + QString().number(itr->second)+QString(" логический адрес ")+QString(itr->first.c_str()), itr->first.c_str());
		}
		catch(std::exception& err)
		{
			// FIXME
			//throw std::exception(QString("Ошибка поиска устройств. %1").arg(err.what()).toLocal8Bit());
			SErrorLog::Instance().writeln(QString(err.what()));
		}

	}
	

	/**
	 *	\brief Получение списка зарегистрированных устройств
	 *	\return Возвращает список идентификаторов зарегистрированных устройств
	 */
	virtual QStringList queryModules()
	{
		return lst_device.keys();
	}
	/**
	 *  \brief Получение полного списка
	 *
	 *  Получение полного списка: имена и списки требуемых устройств
	 */
	virtual QVariantList queryFullList()
	{
		QVariantList tmp_list;
		DEVICE_LIST::const_iterator itr = lst_device.begin();

		for(; itr != lst_device.end(); itr++)
		{
			QVariantList tmp_list2;
			tmp_list2.push_back(itr.key());
			tmp_list2.push_back(QVariant(itr.value()->wanted_list.keys()));
			tmp_list2.push_back(QVariant(itr.value()->tested));
			tmp_list.push_back(QVariant(tmp_list2));
		}
		return tmp_list;
	}
	/**
	*	\brief Установка признака протестированности устройства
	*	\param dev - имя устройства
	*/
	void switch_tested(const QString& dev)
	{
		switchDevice(dev);
		cur_device->tested = true;
	}

	/**
	 *	\brief Переключение режима функционирования на соответствующие настройкам #dev
	 *	\param dev - идетификатор устройства, настройки которого должны стать основными (#cur_device) для модуля
	 */
	virtual bool switchDevice(const QString& dev)
	{
		DEVICE_LIST::iterator itr = lst_device.find(dev);
		if(itr == lst_device.end())
		{	
			err_msg = dev + ": Устройство не найдено";
			return false;
		}

		cur_device = itr.value();

		return true;
	}
	///Статусы связанных устройств
	QMap<QString, QString> status;

	///Список настроек устройства
	DEVICE_LIST lst_device;
	///Список зависимых устройств
	QStringList dep_list;
	/**
	*	\brief Получение признака вывода в список устройств для тестирования
	*	\return Признак вывода в список устройств для тестирования
	*/
	bool getTestShow()
	{
		return test_show;
	}
	/**
	*	\brief Установка признака вывода в список устройств для тестирования
	*	\param _flag - признак вывода в список устройств для тестирования
	*/
	void setTestShow(bool _flag)
	{
		test_show = _flag;
	}
protected:
	///Текущие настройки модуля
	boost::shared_ptr<HWDevice> cur_device;
	///Текущее сообщение об ошибке
	QString err_msg;
	///Вывод в список устройств для тестирования
	bool test_show;
};

/**
*	\class Derefencer
*	\brief Класс, позволяющий легко получить доступ к текущему устройству модуля
*/
template <class T>
class Dereferencer : public HWModule
{
protected:
	typedef T RetType;
public:
	///Деструктор
	virtual ~Dereferencer() {}
	/**
	*	\brief Переопределение оператора * для получения указателя на текущее устройство модуля
	*	\return Указатель на текущее устройство модуля
	*/
	RetType* operator * () const
	{
		if (lst_device.isEmpty())
			throw std::exception("устройство не найдено в текущей конфигурации");
		return static_cast<RetType*>(cur_device.get());
	}
};
