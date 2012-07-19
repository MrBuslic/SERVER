#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 1) 
#include <bitset>
#include <winsock2.h>
#include <boost/shared_ptr.hpp>
#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>
#include <boost/unordered_map.hpp>
#include <QApplication>
//#include <QSettings>
#include <QAxFactory>
#include <QTimer>
#include <QTime>
#pragma warning (pop)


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
#include "Operatory_upravleniya_sredstvami_MKPA.hpp"
#include "Operatory_upravleniya_pitaniem_BKUPI.hpp"
#include "Operatory_upravleniya_ustrojstvami_BKUPI.hpp"
#include "Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema.hpp"
#include "Operatory_vydachi_komand_po_MKO.hpp"

#include "PSModule.h"
#include "KP50Module.h"
#include "FOIModule.h"
#include "KPRDModule.h"
#include "MBK02Module.h"
#include "OLSModule.h"
#include "MBASEModule.h"
#include "MFSKModule.h"
#include "OMNIBUSModule.h"

#include "Settings.h"

#include "table.h"
#include "kiak_table.h"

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
class MApplication : public QObject, public Operatory_upravleniya_sredstvami_MKPA, public Operatory_upravleniya_ustrojstvami_BKUPI, public Operatory_upravleniya_pitaniem_BKUPI,
	 public Operatory_vydachi_komand_po_MKO, public Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema
{
    Q_OBJECT

	///Тип списка подключенных модулей
	typedef boost::unordered_map<std::string, HWModule*> MODULE_LIST;
#ifndef TEST_ENV
	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{2DE1549B-3FB6-4E31-8315-CC5D1530B6E4}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{0F1ABC8D-363B-4C30-B6DF-DB9B1E21E36B}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{1EA39040-536A-44CA-8E77-1FF52E2EFF9D}")

	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)
	///Свойство MKO_buf содержит текущий буфер МКО
	Q_PROPERTY(QVariantList MKO_buf READ QueryMKOBuf)
	///Свойство OS содержит ответное слово последнего обмена по МКО
	Q_PROPERTY(int prop_OS READ get_OS WRITE write_OS)
	///Свойство EXCHANGE_FLAG содержит признак достоверности последнего обмена по МКО
	Q_PROPERTY(bool prop_EXCHANGE_FLAG READ get_exchange_flag WRITE set_exchange_flag)

#endif //TEST_ENV
public:
	MApplication(QObject *parent = 0);
	/**
	 *	\brief Получение списка подключенных модулей
	 *
	 *	Формат списка: QVariantList<QVariantList<QString(имя модуля),QVariant(QStringList(Список подключенных устройств))>>
	 */
	QVariantList QueryTestList();

	/**
	 *	\brief Получение текущего буфера МКО
	 *
	 */
	QVariantList QueryMKOBuf();
	///Получение ответного слова последнего обмена по МКО
	int get_OS();
	///Получение признака достоверности последнего обмена по МКО
	bool get_exchange_flag();
	///Запись ответного слова последнего обмена по МКО
	void write_OS(int _os);
	///Запись признака достоверности последнего обмена по МКО
	void set_exchange_flag(bool _flag);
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

	/*!
	*	\brief Чтение абонента
	*	В зависимости от флага обмены по МКО происходят непосредственно или через ТПО ЦБК
	*	\param tpo_flag - признак обмена через ТПО
	*	\param A - адрес абонента;  
	*	\param P_A - подадрес абонента 
	*	\param CHSD - число слов данных от абонента.  
	*/
	int CHTENIE_AB(int A, int P_A, int CHSD, bool tpo_flag)
	{
		return tpo_flag ? CHTENIE_AB_TPO(A, P_A, CHSD) : CHTENIE_AB_NEP(A, P_A, CHSD);
	}
private:
	int MApplication::KONTROL(const QVariantList& NOM1_ZNACH1, int  (MApplication::*Former)  (const QVariantList&, QVariantList*, QVariantList*), 
														   int  (MApplication::*Executer)(QVariantList&, QVariantList),
														   int (*Comp)(const QVariantList&, const QVariantList&));

	int MApplication::FormKeyVal(const QVariantList& src, QVariantList* K, QVariantList* V);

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

		return *static_cast<T*>(itr->second);
	}

	typedef std::bitset<5> tele_bitset;
	/*!
	*	\brief Запись в абонент
	*	В зависимости от флага обмены по МКО происходят непосредственно или через ТПО ЦБК
	*	\param tpo_flag - признак обмена через ТПО
	*	\param A - адрес абонента;  
	*	\param P_A - подадрес абонента 
	*	\param SD1 - до 32 -  х 16 -  разрядных слов данных для команды 
	*/
	int ZAPIS_AB(int A, int P_A, QVariantList SD1, bool tpo_flag)
	{
		if(tpo_flag)
			return  ZAPIS_AB_TPO(A, P_A, SD1);
		else
			return  ZAPIS_AB_NEP(A, P_A, SD1);
	}
	/*!
	* \brief Получение условного номера команды по ее имени
	* \param com_name - имя команды
	*/
	int get_num_by_name(QString com_name);
	//функция для контроля стыковки бкупи
	int check_arr(QList<int> arr);
public slots:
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
	void toProtocol(QString message)
	{
		signalObj->toProtocol(time_stamp()+message);
	}

	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(QString message)
	{
		signalObj->toLog(time_stamp()+message);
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

	/**
	 *	\brief Интерфейсная функция, осуществляющая тестирование всех утсройств всех модулей
	 *	\see #FireTestEvent
	 */
	void TestAllModules();


	public slots:

	//int KONTROL_CHASTOTY(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2) override; // FIXME - 2nd server

	int USTANOVIT_KPRM_PI8(int FM, int PSP) override;
	int USTANOVIT_KPRM_VTF() override;
	int USTANOVIT_KPRM_IM() override;
	int USTANOVIT_KPRM_VXOD(QString ANTENNA) override;
	int USTANOVIT_KPRM_LIT(int NOMER, int REZHIM) override;
	int USTANOVIT_MOSHHNOST_KPRD(int MOSHH) override;
	int PODKLYUCHIT_KPRD_VXOD(QString ANT) override;
	int USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA) override;
	int USTANOVIT_KPRM_PI15() override;
	int MKPA_KSH(int NOM) override;
	int MKPA_OU(int NOM) override;
	int MKPA_AB(int ADR, int NOM) override;

	//int VKL_BKUPI(QString SHINA, double MIN, double MAKS) override;
	//int KONT_MOSHH(const QList<QVariant>& SHINN_ZNACHN_DN_) override;

	int VKLYUCHIT_BECH(int KONF) override;

	int VYDAT_DIR(QVariantList SK1, QVariantList SD1) override;
	int ZADAT_DANNYE(int A, int P_A, QVariantList SDN_) override;
	///////////////
	int USTANOVIT_OBMEN_MKO(int NOMER) override;
	int USTANOVIT_LINIYA_MKO(QString LINIYA) override;
	int USTANOVIT_ISKAZHENIYA_MKO() override;
	int SNYAT_ISKAZHENIYA_MKO() override;
	int ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1) override;
	int CHTENIE_AB_NEP(int A, int P_A, int CHSD) override;
	int VYDAT_OU_NEP(QString IMYA, int A) override;
	int VYDAT_NEP_SP(QString IMYA, QVariantList SD1_ZNACHENIE1) override;
	int VYDAT_NEP_KOM(int KS, QVariantList SD1) override;
	int ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1) override;
	int CHTENIE_AB_TPO(int A, int P_A, int CHSD) override;
	int VYDAT_OU_TPO(QString IMYA, int A) override;
	int VYDAT_TPO_SP(QString IMYA, QVariantList SD1_ZNACHENIE1) override;
	int VYDAT_TPO_KOM(int KS, QVariantList SD1) override;
	int NOMER_KU(QVariantList IMYA, QVariantList& NOMER) override;
	int IMYA_KU(QVariantList NOMER, QVariantList& IMYA) override;
	int ZADAT_NAPRYAZHENIE(int voltage) override;

	//int KONT_CBK() override;
	//int VVOD_CBK(QString TIP, QString IMYA, const QList<QVariant>& VMI_) override;

	//int REZHIM_KONTR_KADRA(QString REZHIM) override;

	int VKLYUCHIT_MBK02(int KONF) override;//+
	int VYKLYUCHIT_MBK02() override;//+
	int VKLYUCHIT_14R732(int KONF) override;//+
	int VYKLYUCHIT_FM_14R732() override;
	int USTANOVIT_MBK02_LITERA(int NOMER_LITERY) override;//+
	int VKLYUCHIT_ASN(int KONF) override;
	int VYKLYUCHIT_ASN() override;
	int VKLYUCHIT_MBK04(int KONF) override;
	int VYKLYUCHIT_MBK04() override;
	int VKLYUCHIT_LKA05(int KONF) override;
	int VYKLYUCHIT_FM_LKA05() override;
	int VKLYUCHIT_14R733(int KONF1, int KONF2) override;
	int VYKLYUCHIT_14R733() override;
	int VKLYUCHIT_MBK07(int KONF) override;
	int VYKLYUCHIT_MBK07() override;
	int VKLYUCHIT_BUP_AFS(int KONF) override;
	int VYKLYUCHIT_BUP_AFS() override;
	int USTANOVIT_MBK07_LIT(int NOMER) override;
	int USTANOVIT_MBK04_PI15() override;
	int USTANOVIT_MBK04_PI8() override;
	int USTANOVIT_MBK04_VTF() override;
	int USTANOVIT_14R733_PI15(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI) override;
	int USTANOVIT_14R733_PI8(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI) override;
	int USTANOVIT_14R733_VTF(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI) override;
	int USTANOVIT_MBK07_PI15() override;
	int USTANOVIT_MBK07_PI8(int FM, int PSP) override;
	int USTANOVIT_MBK07_VTF() override;
	int USTANOVIT_MBK07_IM() override;
	int USTANOVIT_MBK07_VYXOD(QString ANTENNA) override;


	int USTANOVIT_SKOROST_KPI(QString SK) override;
	int USTANOVIT_DLINA_KPI(QString D) override;
	int USTANOVIT_ISKAZHENIE_KPI(int NR) override;
 	int USTANOVIT_NORMA_KPI() override;
	int USTANOVIT_NKL_SINXR(int NKL) override;
	int USTANOVIT_NKP_SINXR(int NKP) override;
	int USTANOVIT_NVS_SINXR(int NVS) override;
	int USTANOVIT_SCHZK_SINXR(int S1, int S2, int S3, int S4, int S5) override;
	int USTANOVIT_NK_KPI(int NK) override;
	int AVTO_SINXR(QString PK, int K) override;
	int USTANOVIT_PK1() override;
	int USTANOVIT_PK2(int K) override;
	int PEREDAT_PK1() override;
	int PEREDAT_PK2() override;
	int KONTROL_KPI1(int KPI, int SI) override;
	int KONTROL_KPI2(QString VS, int SLOVO) override;
	int KONTROL_NET_SCHZK(QString PR, QString SOB) override;
	int KONTROL_NET_KPI(QString KPI, QString SOB) override;
	int KONTROL_KPI2_DINAMIKA(QString NAPR, QString VS, int SLOVO) override;
	int KONTROL_RKN(QString IMYA, QString PR) override;
	int VYDAT_VX1_RKN(QString IMYA, int NK, QString PR_VNUTR) override;
	int VYDAT_KPRD(QString ZNACH) override;
	int VYDAT_KPI(int p1, int p2, int p3, int p4) override;
	int CHTENIE_PARAMETROV_KPI(QString IMYA) override;
	int CHTENIE_PARAMETROV_SINXR(QString IMYA);
	int CHTENIE_NK(QString IMYA);
	/////////////////операторы управления питанием бкупи//////////////////

	int VKLYUCHIT_IBP(double NAPRYAZHENIE) override;
	int OTKL_IBP() override;
	int PODAT_BS_BKUPI(QVariantList SH1) override;
	int SNYAT_BS_BKUPI(QVariantList SH1) override;
	int KONTROL_MOSHHNOSTI_BKUPI(int MOSHH1, int MOSHH2) override;
	int KONTROL_IZOLYACII_BKUPI(int MNK, int MK1, int MK2) override;
	int KONTROL_ZAMYKANIYA_BS() override;
	int CHTENIE_SOSTOYANIYA_PITANIYA(QString IMYA) override;
	int PODKLYUCHIT_NAGRUZKI_KU(QString TIP) override;
	int OTKLYUCHIT_NAG_KU() override;
	int USTANOVIT_POROG_AI(double L0P, double L1P, double L0M, double L1M) override;
	
	int VKLYUCHIT_STANDART() override;
	int VYKLYUCHIT_STANDART() override;

	int KONTROL_Rvx_KPRM() override;
	int KONTROL_Rvyx_KPRD() override;
/////////////////////////////////////////////////////////
public slots:
	void getStatus();	

	/**
	 * \brief Добавление адреса клиента в список подключенных
	 *
	 * \param addr - адрес клиента
	 */
	void add_client_IP(QString addr)
	{
		client_addresses << addr;
		signalObj->client_list_update(client_addresses);
	}

	/**
	 * \brief Получение списка подключенных устройств
	 *
	 */
	QStringList get_client_IP_list()
	{
		return client_addresses;
	}
	/**
	 * \brief Удаление адреса клиента в список подключенных
	 *
	 * \param addr - адрес клиента
	 */
	void remove_client_IP(QString addr)
	{
		client_addresses.removeOne(addr); 
		signalObj->client_list_update(client_addresses);
	}	
	void keepAliveTimerSlot()
	{
		emit keepAlive();
	}
signals:
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента об окончании обмена по МКО
	 */
	void dataReady();
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента о проваленном тесте данного устройства указанного модуля
	 *	\param module - имя тестируемого модуля
	 *	\param device - имя тестируемого устройства
	 *	\param Msg - сообщение об ошибке
	 */
	void SelfTestFailed(QString module, QString device, QString Msg);
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента о пройденном тесте данного устройства указанного модуля
	 *	\param module - имя тестируемого модуля
	 *	\param device - имя тестируемого устройства
	 *	\param Msg - обозначение установленного режима функционирования устройства
	 */
	void SelfTestPassed(QString module, QString device, QString Msg);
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

private:
	///Соединение с монитором
	void connect_to_monitor(OMNIBUSModule* omni);
	// Оператороподобные методы
	int OTKL_BKUPI(QString SHINA);
	int VYDAT_SP(QString IMYA, const QList<QVariant>& SDN_ZNACHENIEN_, bool kpi);
	int VYDAT_NEP(QString IMYA, int A, int P_A, const QList<QVariant>& SDN_);

    int SET_DIRECTIVE(int Code, QVariantList data = QVariantList(), int timeout = 60);
	QTimer keepAliveTimer;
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

	// Обёртка для запросов
	int int_KONTROL_ZAPROS(int T, const QVariantList& intSet1, const QVariantList& intSet2);

	// Вывод сообщения в лог + возврат кода
	int LogAndReturn(const QString& msg, int code = LOGIC_ERROR);

	int  timestamp()
	{
		return time(nullptr);
	};

	SettingsManager m_config;
	QVariantList imit_inf_cbk;
	unsigned int imit_kvit_word;
	//QSettings m_config;
};
#endif