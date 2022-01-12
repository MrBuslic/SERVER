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
#include "Counters.hpp"
#include "cyclogram_vch.h"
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

#include "OLSModule.h"
#include "PSModule.h"
#include "STUFFModule.h"

#include "Settings.h"

///////////////to do  найи

////////////////

#include <windows.h>

#include <iostream>
#include <fstream>

#include "HWModule.h"
#include "USUModule.h"
#include "USUWRITEModule.h"
#include "BKOIReceiver.h"
#include "PSThread.h"
#include "FrameKIAThread.h"

void QVariantListToQVariantHash(const QVariantList& m_list, QVariantHash* m_map);
/*void QVariantListToQVariantMap(const QVariantList& m_list,  QMap<int, QVariantList>* m_map);
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map);
void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map);
*/
	/**
 *	\brief Основной объект сервера, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой МКПА и БКУПИ
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MApplication : public QObject
{
    Q_OBJECT

	///Тип списка подключенных модулей
	typedef boost::unordered_map<std::string, HWModule*> MODULE_LIST;
	enum SRV_CON_RES {CON_CANCEL = 0, CON_SUCCESS = 1, CON_NEXT = 2};

	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)
	Q_PROPERTY(double BKOI_U READ getBKOI_U)
	Q_PROPERTY(double BKOI_I READ getBKOI_I)
	Q_PROPERTY(double SERVICE_U READ getSERVICE_U)
	Q_PROPERTY(double SERVICE_I READ getSERVICE_I)
public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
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
			T* ptr = &T::Instance();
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
	static int maxFrames(const QString& mode);
	double getBKOI_U() { return ps_thread.getBKOI_U(); }
	double getBKOI_I() { return ps_thread.getBKOI_I(); }
	double getSERVICE_U() { return ps_thread.getSERVICE_U(); }
	double getSERVICE_I() { return ps_thread.getSERVICE_I(); }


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

	//void time_stamp(QString& _time_stamp)
	//{
	//	_time_stamp = time_stamp();
	//}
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

public slots:

	int ZAGRUZKA_VYDACHA_BKOI(QString IMYA, QString REZHIM, QString VYX_NAPR);
	int ZAGRUZKA_VYDACHA_BKOI_PARAL(QString IMYA_SHPK, QString IMYA_UPK, QString VYX_NAPR_SHPK, QString VYX_NAPR_UPK);
	int ZAPUSK_VYDACHA_BKOI();
	int SBROS_VYDACHA_BKOI();

	int VKL_PIT_BKOI(QString NAPR);
	int VKL_PIT_POMEXA_BKOI();
	int VYKL_PIT_POMEXA_BKOI();
	int VYKL_PIT_BKOI();
	int VKL_PIT_SERVIS();
	int VYKL_PIT_SERVIS();
	int TOK_BKOI();
	int TOK_SERVIS();

	int ZAPIS_KADR_USU(QString RAZR, QString IMYA);
	int ZAPUSK_PRIYOM_USU(int KOD, QString RAZR, int GLUB, QString IMYA);

	int PREOBRAZ_KADR_V_KU10_USU(QString IMYA_VX_DIR, QString IMYA_VYX_DIR);
	int POBIT_SRAVN_KADR_USU(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N);
	int POBIT_SRAVN_FAJLY_USU(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN);

	int RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS);
	int RCVS_STOP_PRIYOM_CVS();
	int RCVS_OPROS(int& REZ);
	int VKLYUCHIT_NI_RTRCVS();
	int VYKLYUCHIT_NI_RTRCVS();
	int ISPOLZOVAT_BI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4);
	int VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ);
	int ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT);
	int DOSTAVKA_RTRCVS(QString DOSTAVKA);

	/////////////////////////////////////////////////////////
public slots:
	void setDefaultPath(const QString& path);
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
	void changeSPStatus(QString state);
private:
	///////////////////////////ДЛЯ АНАЛИЗА КАДРОВ !!!!!!!! Может перенести в отдельный модуль?
	QString getPathForQ10Files(const QString& path);
	//frames_params: 0- количество отсчетов в строке ШПК, 1 - размер ШПК, 2- количество отсчетов в строке УПК, 3 - размер УПК
	int PREOBRAZ_KADR_V_KU10_With_Max_Limit(QString& IMYA_VX_DIR,
		QString&  IMYA_VYX_DIR,
		int max = -1);
	//frames_params: 0- количество отсчетов в строке ШПК, 1 - размер ШПК, 2- количество отсчетов в строке УПК, 3 - размер УПК
	bool convertFrameToQ10(const QByteArray& ba, const QString& fname,
		const QString& out_path);
	///////////////////////////// КОНЕЦ ДЛЯ АНАЛИЗА
private:

	FrameKIAThread kia_fr_thread;

	BKOIReceiver bkoi_receiver;
	///переменная для хранения общего результата тестирования
	bool all_tested;

	///Список модулей
	MODULE_LIST lst_modules;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;
	SettingsManager m_config;
	bool is_working;
	QStringList startupErrors;
	int latest_bv;
	QFile frame_log_file;
	static QString settings_fname;
	int frmcount;
	PSThread ps_thread;
	bool modules_ready;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif