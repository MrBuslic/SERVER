#pragma once

#pragma warning (push, 0) 

#include <winsock2.h>

#include <QMap>
#include <QList>
#include <QStringList>
#include <QVariantList>
#include <QFile>
#include <QTextStream>
#include <loki/Singleton.h>
#include <boost/noncopyable.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <Visa.h>

#pragma warning (pop)

#include "RMinit.h"

///Общий класс для устройств
class HWDevice : public boost::noncopyable
{
public:
	HWDevice() : tested(false), addr("") {}
	HWDevice(ViRsrc _addr) : tested(false), addr(_addr) {}
	virtual ~HWDevice(){};
		
	virtual void set_host(ViSession handle, int slot){};
	///Указатель на сеанс устройства
	ViSession handler;
	typedef QMap<QString, boost::shared_ptr<HWDevice> > WANTED_LIST;
	///Список требуемых устройств
	WANTED_LIST wanted_list;
	void set_Adr(const QString& dev_name, boost::shared_ptr<HWDevice> val)
	{
		wanted_list[dev_name] = val;
	}
	template <class T>
	boost::shared_ptr<T> wanted_device(QString _name)
	{
		WANTED_LIST::iterator itr;
		if ((itr = wanted_list.find(_name)) == wanted_list.end())
			throw std::exception("Указанное устройство не ожидается");
		if (itr.value() == NULL)
			throw std::exception("Зависимость не указана");
		return boost::shared_dynamic_cast<T, HWDevice>(itr.value());
	}
	bool tested;
	///Возвращает VXI адрес устройства
	ViRsrc get_rsrc_addr()
	{
		return const_cast<ViRsrc>(addr.c_str());
	}
private:
		std::string addr;
};

class HWMezonine : public HWDevice
{
public:
	HWMezonine(ViRsrc _addr) : HWDevice(_addr), connected_to_host(false) {}
	virtual ~HWMezonine(){}
	virtual void init() = 0;
	virtual void deinit() = 0;
	virtual void set_host(ViSession handle, QString _base_name) = 0;
	bool connected_to_host;
};

#define SINGLETON_DEF(x) typedef Loki::SingletonHolder<x,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> S##x;

//#define s(y) S##y::Instance()

class ErrorLog
{
public:
	void writeln(const QString& msg)
	{
		err_out << msg << "\n";
		flush();
	}
	void write(const QString& msg)
	{
		err_out << msg;
	}
	void flush()
	{
		err_file.flush();
	}
private:
	ErrorLog() : err_file ("c:\\err_log.txt"), err_out(&err_file)
	{
		err_file.open(QIODevice::WriteOnly | QIODevice::Text);
		err_out.setCodec("UTF-8");
	}
	~ErrorLog()
	{
		err_file.close();
	}
	QFile err_file;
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
	SignalClass(){}
public slots:
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(QString message)
	{
		emit toProtocols(message);
	}

	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(QString message)
	{
		emit toLogs(message);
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

	/**
	 *
	 *  \brief Информирование клиентов о изменении списка адресов подключенных клиентов
	 *
	 *  \param addr_list - список адресов подключенных клиентов
	 */
	void client_list_update(QStringList addr_list)
	{
		emit client_list_updated(addr_list);
	}
signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в протокол
	 *	\param message - текст сообщения
	 */
	void toProtocols(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLogs(QString message);
	void toLogsList(QVariantList message_list);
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

	HWModule(){};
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
			return boost::shared_static_cast<T, HWDevice>(*itr);
		boost::shared_ptr<T> res = boost::shared_ptr<T>(new T(/*делается из-за странной необходимости VXI устройств потреблять неконстантный указатель на строку с адресом*/
																const_cast<ViRsrc>(addr)));
		lst_device[device_name] = res;
		cur_device = lst_device[device_name];
		return res;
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
#ifdef SECOND_SERVER
			QString crate_str = " крейт 2";
#else
			QString crate_str = " крейт 1";
#endif //SECOND_SERVER
			for(RMinit::DEVS::const_iterator itr = devices.begin(); itr != devices.end(); ++itr)
			{
				QString tmp_name_prefix = name_prefix;
				if (itr->second != NOT_VXI_SLOT)
					tmp_name_prefix += QString(" слот %1").arg(itr->second);
				AddDevice<T>(QString("%1 л.а. %2").arg(tmp_name_prefix).arg(itr->first.c_str())+crate_str, itr->first.c_str());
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
	bool getTestShow()
	{
		return test_show;
	}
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

template <class T>
class Dereferencer : public HWModule
{
protected:
	typedef T RetType;
public:
	virtual ~Dereferencer() {}
	RetType* operator * () const
	{
		if (lst_device.isEmpty())
			throw std::exception("устройство не найдено в текущей конфигурации");
		return static_cast<RetType*>(cur_device.get());
	}
};
