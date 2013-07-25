#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0)
#include <bitset>
#include <map>
#include <winsock2.h>
#include <boost/shared_ptr.hpp>
#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>
#include <boost/unordered_map.hpp>
#include <boost/tuple/tuple.hpp>
#include <boost/lambda/lambda.hpp>
#include <boost/lambda/bind.hpp>
#include <QApplication>
#include <QAXBindable>
#include <QAxFactory>
#include <QTimer>
#include <QTime>
#pragma warning (pop)

namespace bl = boost::lambda;

#if (_MSC_VER == 1600) // Studio 2010
	#ifdef _DEBUG
	#pragma comment(lib, "libboost_system-vc100-mt-gd-1_47.lib")
	#pragma comment(lib, "libboost_thread-vc100-mt-gd-1_47.lib")
	#else
	#pragma comment(lib, "libboost_system-vc100-mt-1_47.lib")
	#pragma comment(lib, "libboost_thread-vc100-mt-1_47.lib")
	#endif
#else
	#ifdef _DEBUG
	#pragma comment(lib, "libboost_system-vc90-mt-gd.lib")
	#pragma comment(lib, "libboost_thread-vc90-mt-gd.lib")
	#else
	#pragma comment(lib, "libboost_system-vc90-mt.lib")
	#pragma comment(lib, "libboost_thread-vc90-mt.lib")
	#endif
#endif

enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR,
};

#include "HWModule.h"

#include "OLSModule.h"
#include "MBASEModule.h"
#include "MFSKModule.h"

#include "Settings.h"

#include <windows.h>

void QVariantListToQVariantHash(const QVariantList& m_list, QVariantHash* m_map);
void QVariantListToQVariantMap(const QVariantList& m_list,  QMap<int, QVariantList>* m_map);
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map);
void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map);

	/**
 *	\brief Основной объект сервера, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой МКПА и БКУПИ
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MApplication : public QObject, public QAxBindable
{
    Q_OBJECT

	///Тип списка подключенных модулей
	typedef boost::unordered_map<std::string, HWModule*> MODULE_LIST;

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{F9A1DBA0-C063-40EA-AD42-B106CB450D57}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{3D89DDE6-AA34-4555-B95F-6A2338D49639}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{70868650-AC9A-42CF-8BA3-1DA53C348A9D}")

	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)


public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
	}

	/**
	 *	\brief Получение списка подключенных модулей
	 *
	 *	Формат списка: QVariantList<QVariantList<QString(имя модуля),QVariant(QStringList(Список подключенных устройств))>>
	 */
	QVariantList QueryTestList();

	/**
	 *	\brief Добавление модуля к списку подключенных модулей
	 *
	 *	Каждый подлючаемый модуль является синглтоном, поэтому в списке модулей хранится укзатель но глобальный объект
	 *	\param str - Описатель модуля
	 */
	template <class T>
	T* addModule(bool _show = true)
	{
		try
		{
			typedef Loki::SingletonHolder<T,Loki::CreateUsingNew,Loki::DefaultLifetime, Loki::ClassLevelLockable> Obj;
			T* ptr = &Obj::Instance();
			lst_modules[T::getNamePrefix().toStdString()] = ptr;
			ptr->setTestShow(_show);
			return ptr;
		}
		catch(std::exception&)
		{
			//todo Куда-нибудь скинуть информацию о провалившемся устройстве
		}

		return NULL;
	}
	/**
	 *	\brief Запрос подтверждения у клиента
	 *
	 *	При отрицательном ответе выводится сообщение "прервано по запросу оператора"
	 *	\param message - Содержание запроса
	 */
	bool ask_user(QString message);

	/**
	*	\brief Получение указателя на модуль с именем obj
	*	
	*	При отсутствии искомого модуля выдается соответствующее исключение
	*	\param obj имя модуля
	*/
	template <class T>
	T& getModuleReference() const
	{
		MODULE_LIST::const_iterator itr = lst_modules.find(T::getNamePrefix().toStdString());
		if(itr == lst_modules.end())
			throw std::exception(QString("Модуль %1 не присоединен").arg(T::getNamePrefix()).toLocal8Bit());
		if (itr->second->lst_device.isEmpty())
			throw std::exception(QString("Список устройств модуля %1 пуст").arg(T::getNamePrefix()).toLocal8Bit());
		return *static_cast<T*>(itr->second);
	}
private:
	/**
	 *	\brief Вызов теста модуля и сообщение клиентам о результате выполнения теста
	 *
	 *	Результатом вызова функции является одно из двух возможных событий:
	 *	- #SelfTestPassed - тест прошел
	 *	- #SelfTestFailed - тест не прошел
	 *	\param module - указатель на тестируемых модуль
	 *	\param devices - список устройств подлежащих тестированию
	 */
	void FireTestEvent(HWModule* module, const QStringList& devices);
	/**
	 *	\brief Вызов тестов для всех устройств заданного модуля
	 *
	 *	Опрошивает модуль на наличие устройств и вызывает тест для каждого зарегистрированного устройства
	 *	\param module - указатель на тестируемых модуль
	 */
	void FireTestEvent(HWModule* module);


public slots:
	bool is_alive()
	{
		return true;
	}
	void keepClientAlive(int& _code);
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(QString message)
	{
		signalObj->toProtocol(message);
	}

	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(QString message)
	{
		signalObj->toLog(message);
	}
	/**
	 **	\brief Передача информации об изменении состояния устройства клиенту
	 *
	 *	\param key - имя устройства
	 *  \param status - состояние устройства
	 */
	void changeStatusFunc(QString key, QString status)
	{
		signalObj->changeStatusFunc(key, status, "");
	}

	/**
	 *	\brief Интерфейсная функция, осуществляющая тестирование модулей
	 *
	 *	\param modules - список модулей и устройств подлежащих тестированию
	 *	\remark Формат modules - QVariantList<QString(модуль),QVariantList<QString(Устройства)>>
	 *	\see #FireTestEvent
	 */
	void TestModules(QVariantList modules);

	/**
	 *	\brief Интерфейсная функция, осуществляющая зависимости между модулями
	 *
	 *	\param modules - список зависимостей
	 *	\remark Формат modules - QVariantList<QVariantList<QString>(исходный_модуль зависимый_модуль) >
	 */
	void SetDepModules(QVariantList modules);
	void ReconfigModules(QVariantList modules);

	/**
	 *	\brief Интерфейсная функция, осуществляющая тестирование всех утсройств всех модулей
	 *	\see #FireTestEvent
	 */
	void TestAllModules();


	public slots:

		int ZAGLUSHKA_BTO(int CHISLO, QString TEKST);
private:
	#include "Operatory_dlya_proverki_BTO_impl.hpp"

///////////////////////////////////////////////////////////
public slots:
	void getStatus();	


signals:
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента о начале тестирования данного устройства указанного модуля
	 *	\param msg - сообщение о начале тестирования устройства
	 */
	void SelfTestStart(QString msg);
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента о пройденном тесте данного устройства указанного модуля
	 *	\param msg - обозначение установленного режима функционирования устройства
	 */
	void SelfTestComplete(QString msg);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту запрос на подтверждение действий
	 *	\param message - текст запроса
	 *	\param accepted - решение клиента (передается по ссылке)
	 */
	void QueryOption(QString message, int& accepted);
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
	 *	\brief Асинхронный сигнал, , передающий клиенту запрос на переподключение к сервису (монитор МКО)
	 *	\param return_code - результат запроса; передается по ссылке
	 *	\param service_name - имя сервиса
	 */
	void emitAskReconnect(QString service_name, int& return_code);
//	/**
//	 *	\brief Асинхронный сигнал, информирующий клиента об обновлении списка адресов подключенных клиентов
//	 * 
//	 *  \param addr_list - Список адресов подключенных клиентов
//	 */
//
//	void emitRemoteCall(QString name, QVariantList args, int& res);

	void keepAlive();

private:
	///переменная для хранения общего результата тестирования
	bool all_tested;
	///Список модулей
	MODULE_LIST lst_modules;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;

	SettingsManager m_config;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif