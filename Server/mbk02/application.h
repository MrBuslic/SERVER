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
#include <QApplication>
#include <QTimer>
#include <QTime>
#pragma warning (pop)

//#include "Counters.hpp"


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

#include "KP50Module.h"
//#include "FOIModule.h"
#include "KPRDModule.h"
#include "OLSModule.h"
#include "MBASEModule.h"
#include "MFSKModule.h"
//#include "OMNIBUSModule.h"
//#include "ASN/ASNModule.h"
#include "STUFFModule.h"
#include "MBK02Module.h"
#include "MN8Module.h"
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
#ifndef TEST_ENV

	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)

#endif //TEST_ENV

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

	///Получение режима приема МКПА
	QString QueryReceiveMode();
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
			typedef Loki::SingletonHolder<T, Loki::CreateUsingNew, Loki::NoDestroy> Obj;
			T* ptr = &Obj::Instance();
			lst_modules[T::getNamePrefix().toStdString()] = ptr;
			ptr->setTestShow(_show);
			return ptr;
		}
		catch (const std::exception& e)
		{
			startupErrors.push_back(QString(e.what()));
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
		if (itr == lst_modules.end())
			throw std::exception(QString("Модуль %1 не присоединен").arg(T::getNamePrefix()).toLocal8Bit());
		if (itr->second->lst_device.isEmpty())
			throw std::exception(QString("Список устройств модуля %1 пуст").arg(T::getNamePrefix()).toLocal8Bit());
		return *static_cast<T*>(itr->second);
	}
private:
	struct styk_str
	{
		styk_str() : in1(0), in2(0), msg("") {}
		styk_str(int _in1, int _in2, QString _msg) : in1(_in1), in2(_in2), msg(_msg) {}
		int in1;
		int in2;
		QString msg;
	};
	typedef QMap<int, styk_str> styk_map;


	int test_var;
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

	typedef std::bitset<5> tele_bitset;

	///Формирование битсета для телеметрии ЦБК

	//функция для контроля стыковки бкупи
	int check_arr(QList<int> arr);
	bool check_map(styk_map& _map, int _ETALON);
	void initial_state_test();

public slots:
	void stopWorking()
	{
		is_working = false;
	}
	bool is_alive()
	{
		return true;
	}
	/**
	 *	\brief Получение временной метки
	 *
	 *	Получение текущего времени в строковом формате
	 */
	QString time_stamp()
	{
		return QTime::currentTime().toString("hh:mm:ss.zzz ");
		/*
		QString tmp;
		emit timeStamp(tmp);
		return tmp;
		*/
	}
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

	int USTANOVIT_MOSHHNOST_KPRD(int MOSHH);
	int PODKLYUCHIT_KPRD_VXOD(QString ANT);
	int IMYA_DISKA_KPRD(QString IMYA_DISKA);
	int SFORMIROVAT_LITERY_KPRD(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1);
	int USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA);


	int USTANOVIT_SKOROST_KPI(QString SK);
	int USTANOVIT_DLINA_KPI(QString D);
	int USTANOVIT_ISKAZHENIE_KPI(int NR);
	int USTANOVIT_NORMA_KPI();
	int USTANOVIT_NKL_SINXR(int NKL);
	int USTANOVIT_NKP_SINXR(int NKP);
	int USTANOVIT_NVS_SINXR(int NVS);
	int USTANOVIT_SCHZK_SINXR(int S1, int S2, int S3, int S4, int S5);
	int USTANOVIT_NK_KPI(int NK);
	int AVTO_SINXR(QString PK, int K);
	int USTANOVIT_PK1();
	int USTANOVIT_PK2(int K);
	int PEREDAT_PK1();
	int PEREDAT_PK2();
	int KONTROL_KPI1(int KPI, int SI);
	int KONTROL_KPI2(QString VS, int SLOVO);
	int KONTROL_NET_SCHZK(QString PR, QString SOB);
	int KONTROL_NET_KPI(QString KPI, QString SOB);
	int KONTROL_KPI2_DINAMIKA(QString NAPR, QString VS, int SLOVO);
	int KONTROL_RKN(QString IMYA, QString PR);
	int VYDAT_VX1_RKN(QString IMYA, int NK, QString PR_VNUTR);
	int VYDAT_KPRD(QString ZNACH);
	int VYDAT_KPI_NEPRER(int S1, int Tv);
	int VYDAT_KPI(int p1, int p2, int p3, int p4);
	int VYDAT_KPI_TEXN(int CHISLO, int Tz, QString SIMV, int Tv);
	int KONFIG_PAUZA_KPRD(int CHISLO);
	int MOSHHNOST_KPRD_DINAMIKA(QString NAPR, QString SIMVOL);

	int CHTENIE_PARAMETROV_KPI(QVariantList& IMYA);
	int CHTENIE_PARAMETROV_SINXR(QVariantList& IMYA);
	int CHTENIE_NK(int& IMYA);

	int VKLYUCHIT_PIT_MBK02();
	int VYKLYUCHIT_PIT_MBK02();
	int VKLYUCHIT_MBK02(int NOMER, QString LIN);
	int VYKLYUCHIT_MBK02(QString LIN);
	int IZMERIT_TOK(double& TOK);
	int USTANOVIT_LITERU_MBK02(int NOM, QString LIN);
	int USTANOVIT_LITERU_MBK02_KOD(int KOD, QString LIN);
	int SMENIT_ANTENNU_MBK02();
	int CHTENIE_LITERY_MBK02(int& NOM, QString LIN);
	int CHTENIE_LITERY_MBK02_KOD(int& KOD, QString LIN);
	int CHTENIE_OK_MBK02(int& OK, QString LIN);
	int START_REG_MBK02();
	int STOP_REG_MBK02();
	int STAT_MBK02(int& NULI, int& EDINICY);
	int SLOVO_MBK02(QString& SLOVO);
	int OZHIDANIE(int VREMYA);
	int CHTENIE_ARU_MBK02(QVariantList& ARU);

private:
	//#include "Operatory_dlya_upravleniya_MBK02_impl.hpp"
	//#include "Operatory_upravleniya_sredstvami_MKPA_impl.hpp"
	//#include "Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.hpp"

/////////////////////////////////////////////////////////
public slots:

	void getStatus();	

	///**
	// * \brief Добавление адреса клиента в список подключенных
	// *
	// * \param addr - адрес клиента
	// */
	//void add_client_IP(QString addr)
	//{
	//	client_addresses << addr;
	//	signalObj->client_list_update(client_addresses);
	//}

	///**
	// * \brief Получение списка подключенных устройств
	// *
	// */
	//QStringList get_client_IP_list()
	//{
	//	return client_addresses;
	//}
	///**
	// * \brief Удаление адреса клиента в список подключенных
	// *
	// * \param addr - адрес клиента
	// */
	//void remove_client_IP(QString addr)
	//{
	//	client_addresses.removeOne(addr); 
	//	signalObj->client_list_update(client_addresses);
	//}	


signals:
	/**
	 *	\brief Cигнал, запрашивающий метку времени
	 */
	void timeStamp(QString& tim_str);
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента об окончании обмена по МКО
	 */
	void dataReady();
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
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента об обновлении списка адресов подключенных клиентов
	 * 
	 *  \param addr_list - Список адресов подключенных клиентов
	 */
	void client_list_updated(QStringList addr_list);

	void emitRemoteCall(QString name, QVariantList args, int& res);

	void keepAlive();
	void NPKError(int code, QString msg);
private:
	QList<int> oks_on_npk;

	///переменная для хранения общего результата тестирования
	bool all_tested;
	QString lit_disc_name;

	static int FormRKNKPI32(int adr, int sub_adr, unsigned short data_word);

    ///Список модулей
    MODULE_LIST lst_modules;
	//Command_Table command_table;
	QVariantList data_from_abonent;
	///Адрес МКПА на шине МКО по умолчанию
	static const int default_address = 1;
	///Список адресов подключенных клиентов
	static QStringList client_addresses;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;

	time_t  getTimeStamp()
	{
		return time(nullptr);
	};

	SettingsManager m_config;
	bool is_working;

	//QSettings m_config;
	QStringList startupErrors;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif