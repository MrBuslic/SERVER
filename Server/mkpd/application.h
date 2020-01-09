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
#include <boost/assign/list_of.hpp>
#include <QApplication>
#include <QTimer>
#include <QTime>
#pragma warning (pop)
#pragma once


//#if (_MSC_VER == 1600) // Studio 2010
//	#ifdef _DEBUG
//	#pragma comment(lib, "libboost_system-vc100-mt-gd-1_47.lib")
//	#pragma comment(lib, "libboost_thread-vc100-mt-gd-1_47.lib")
//	#else
//	#pragma comment(lib, "libboost_system-vc100-mt-1_47.lib")
//	#pragma comment(lib, "libboost_thread-vc100-mt-1_47.lib")
//	#endif
//#else
//	#ifdef _DEBUG
//	#pragma comment(lib, "libboost_system-vc90-mt-gd.lib")
//	#pragma comment(lib, "libboost_thread-vc90-mt-gd.lib")
//	#else
//	#pragma comment(lib, "libboost_system-vc90-mt.lib")
//	#pragma comment(lib, "libboost_thread-vc90-mt.lib")
//	#endif
//#endif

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


#include "MBASEModule.h"
#include "MFSKModule.h"
#include "STUFFModule.h"
#include "PSH3620Module.h"
#include "Settings.h"


#include <windows.h>

#include <iostream>
#include <fstream>
#include <socket_rpc.h>

void QVariantListToQVariantHash(const QVariantList& m_list, QVariantHash* m_map);
void QVariantListToQVariantMap(const QVariantList& m_list,  QMap<int, QVariantList>* m_map);
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map);
void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map);
	/**
 *	\brief Основной объект, предоставляющий интерфейсы для взаимодействия с аппаратурой РМ АТА МКПД
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры РМ АТА МКПД, управления источником питания PSH3620, МФСК24 и другим ключевым функциям РМ АТА МКПД.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MApplication : public QObject
{
    Q_OBJECT

	///Тип списка подключенных модулей
	typedef boost::unordered_map<std::string, HWModule*> MODULE_LIST;
#ifndef TEST_ENV

	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)
	enum SRV_CON_RES {CON_CANCEL = 0, CON_SUCCESS = 1, CON_NEXT = 2};
#endif //TEST_ENV



public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
	}
// wstring -> QString
	///флаг завершения самотестирования
	bool test_complete;
	QStringList startupErrors;
	///переменная для хранения общего результата тестирования
	bool all_tested;
	QString ws2qs(const std::wstring& str)
	{
		return (QString((const QChar*)str.c_str(), str.length()));
	}
// QString -> wstring
	std::wstring qs2ws(const QString& str)
	{
		return (std::wstring((wchar_t*)str.unicode(), str.length()));
	}

	void toProtocols_send(QString message)
	{
		emit toProtocols(message);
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
			typedef Loki::SingletonHolder<T,Loki::CreateUsingNew,Loki::NoDestroy> Obj;
			T* ptr = &Obj::Instance();
			lst_modules[T::getNamePrefix().toStdString()] = ptr;
			ptr->setTestShow(_show);
			return ptr;
		}
		catch(const std::exception& e)
		{
			startupErrors.push_back(QString(e.what()));
		}

		return NULL;
	}
	void ClearModules()
	{
		lst_modules.clear();
	}
	/**
	 *	\brief Запрос подтверждения у клиента
	 *
	 *	При отрицательном ответе выводится сообщение "прервано по запросу оператора"
	 *	\param message - Содержание запроса
	 */
	bool ask_user(QString message, int _default = -1);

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
	/**
	*	\brief Получение текущей установленной силы тока
	*	\return Текущая установленная сила тока
	*/
	double GetCurrent();
	/**
	*	\brief Получение текущего установленного напряжения
	*	\return Текущее установленное напряжение
	*/
	double GetVoltage();
	/**
	*	\brief Измерение силы тока
	*	\return Измеренная сила тока
	*/
	double MeasureCurrent();
	/**
	*	\brief Измерение напряжения
	*	\return Измереннное напряжение
	*/
	double MeasureVoltage();
	/**
	*	\brief Коммутация каналов
	*	\param MASKA Массив каналов
	*	\param T Время
	*	\return Код ошибки
	*/
	int KOM_MFSK24E(QVariantList MASKA, int line, int T);
	/**
	*	\brief Коммутация каналов
	*	\param MASKA Массив каналов
	*	\param T Время
	*	\return Код ошибки
	*/
	int KOMUT_MFSK24E(QVariantList MASKA, int line, bool _state);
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
	void stopWorking()
	{
		is_working = false;
	}
	bool is_alive()
	{
		return true;
	}
	void keepClientAlive(int& _code);
	/**
	 *	\brief Получение временной метки
	 *
	 *	Получение текущего времени в строковом формате
	 */
	QString time_stamp()
	{
		return QTime::currentTime().toString("hh:mm:ss.zzz ");
	}

	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(const QString& message)
	{
		signalObj->toProtocol(message);
	}

	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(const QString& message)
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
		signalObj->changeStatusFunc(key, status, time_stamp());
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
	/**
	*	\brief Установка силы тока
	*	\param current - требуемая сила тока
	*/
	void SetCurrent(double current);
	/**
	*	\brief Установка напряжения
	*	\param volt - требуемое напряжение
	*/
	void SetVoltage(double volt);
	/**
	*	\brief Включение выдачи напряжения
	*/
	void StartOutput();
	/**
	*	\brief Отключение выдачи напряжения
	*/
	void FinishOutput();
/////////////////////////////////////////////////////////
public slots:
/////////////////////////////////////////////////////////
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
	//exception
	void toProtocols(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLogs(QString message, int msgType);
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

	void emitRemoteCall(QString name, QVariantList& args, int& res);
private:
	///Список модулей
	MODULE_LIST lst_modules;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;
	SettingsManager m_config;
	bool is_working;

	boost::shared_ptr<MFSKModuleDevice> first_mfsk;
	boost::shared_ptr<MFSKModuleDevice> second_mfsk;
};

/**
*	\class TestThread
*	\brief Класс потока проведения самотестирования устройств 
*/
class TestThread : public QThread
{
public:
	/**
	*	\brief Конструктор класса TestThread
	*	\param _app - application, из которого будут вызываться функции устройств
	*/
	TestThread(MApplication* _app) : app(_app){}
	///запуск потока
	void run();
private:
	///application, из которого будут вызываться функции устройств
	MApplication* app;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }


#endif