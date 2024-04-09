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
#include "MCAPUOP.h"
#include "SHRFunc/MPSHMPR.h"
#include <BKOI\bkoi_imit.h>
#pragma warning (pop)

#include "Counters.hpp"
#include "../../MBK07/mbk07_rpc.h"
#include "../../Server/UKP/ukp_rpc.h"
#include "Tcp_TRX/Tcp_TRX.h"
#include "Tcp_TRX/cmn.h"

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

#include "PSModule.h"
#include "FOIModule.h"
#include "KPRDModule.h"
#include "KPRMModule.h"
#include "GSCHModule.h"
#include "LKAModule.h"
#include "OLSModule.h"
#include "MBASEModule.h"
#include "MDSModule.h"
#include "MT8K4LModule.h"
#include "MFSKModule.h"
#include "MVI102Module.h"
#include "RS422Module.h"
#include "OMNIBUSModule.h"
#include "OMNIBUSModuleBU.h"
//#include "ASN/ASNModule.h"
#include "CBKModule.h"
#include "OSC5Module.h"
#include "RFSWModule.h"
#include "STUFFModule.h"
#include "MSModule.h"
#include "MBKUPIModule.h"
#include "MBKOIModule.h"
#include "GSCHModule.h"
#include "SCHWARZModule.h"

#include "tpo_imit.h"
#include "bu_imit.h"
#include "ab_imit.h"
#include "ukp_imit.h"
#include "BU_ArrayIDs.h"

#include "Settings.h"
#include "BAOTempControl.h"
#include "TempControlResistance.h"
#include "SignalBreak13.h"

#include "table.h"
#include "kiak_table.h"

#include <windows.h>

#include <iostream>
#include <fstream>
#include <boost/spirit/home/qi/operator/alternative.hpp>
#include <boost/spirit/home/qi/operator/kleene.hpp>
#include <boost/spirit/home/qi/operator/sequence.hpp>
#include <boost/spirit/home/qi/string/lit.hpp>
#include <boost/spirit/include/qi_list.hpp>
#include <boost/spirit/include/qi_char_class.hpp>
#include <boost/spirit/include/qi_omit.hpp>
#include <boost/spirit/include/qi_raw.hpp>
#include <boost/spirit/include/qi_int.hpp>

#include <syncframes.h>
#include <IbepThread.h>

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
	Q_PROPERTY(int NORMA_NPK READ getNPK)
	///Свойство MKO_buf содержит текущий буфер МКО
	Q_PROPERTY(QVariantList MKO_buf READ QueryMKOBuf)
	///Свойство OS содержит ответное слово последнего обмена по МКО
	Q_PROPERTY(int prop_OS READ get_OS)
	///Свойство EXCHANGE_FLAG содержит признак достоверности последнего обмена по МКО
	Q_PROPERTY(bool prop_EXCHANGE_FLAG READ get_exchange_flag)
	///Свойство TBV содержит значение бортового времени в формате чч:мм:сс
	Q_PROPERTY(QString prop_TBV READ get_bv)
	///Свойство TBV содержит значение бортового времени в формате UTC
	Q_PROPERTY(QString prop_UTC READ get_utc)
	Q_PROPERTY(QVariantList Ab_Imitators READ getAbImitatorsList)
	#include "props.hpp"
	enum SRV_CON_RES {CON_CANCEL = 0, CON_SUCCESS = 1, CON_NEXT = 2};
#endif //TEST_ENV
#ifdef TEST_ENV
public:
	void set_test_imit_kvit_word(unsigned short word)
	{
		imit_kvit_word = word;
	}
	bool check_test_imit_kvit_word(unsigned short test)
	{
		return (imit_kvit_word == test);
	}
	void set_test_imit_inf_scbk(QVariantList inf)
	{
		imit_inf_schbk  = inf;
	}
	void set_test_imit_inf_cbk(QVariantList inf)
	{
		imit_inf_cbk = inf;
	}
#endif

#include "upravlenie_ibep.h"

private:

//-------------------------------------------------------------
	
	QString errorMCALIBStr;

	bool isCVK;
	bool isCVK_IBEP;
public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
		CloseHandle(TPOErrorEvent);
	}
	QVariantList get_imit_inf_schbk()
	{
		return imit_inf_schbk;
	}
	QVariantList get_imit_inf_cbk()
	{
		return imit_inf_cbk;
	}
	unsigned int get_imit_kvit_word()
	{
		return imit_kvit_word;
	}
// wstring -> QString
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
	QVariantList getAbImitatorsList();
	typedef std::pair<int, QVariantList> BKOI_PAIR;
	typedef QList< BKOI_PAIR > BKOI_LIST;
	/**
	*	\brief Разбор массива имитации обмена с ЦБК
	*	Лист пар. В паре first - формат сообщ., second - 32 слова данных
	*	\param FName - адрес фала
	*/
	BKOI_LIST pmiosCBK(QString FName);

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
	int getNPK()
	{
		return NPK;
	}
	int getNPK_power()
	{
		return NPK_power;
	}
	int getNPK_ai()
	{
		return NPK_ai;
	}
	QVariantList getStartCurrents()
	{
		return startCurrents;
	}
	///Получение ответного слова последнего обмена по МКО
	int get_OS();
	///Получение признака достоверности последнего обмена по МКО
	bool get_exchange_flag();
	///Запись ответного слова последнего обмена по МКО
	void write_OS(int _os);
	///Запись признака достоверности последнего обмена по МКО
	void set_exchange_flag(bool _flag);
	SyncFramesClass& getSyncFramesClass()
	{
		return sync_frames;
	}
	QString get_bv();
	QString get_utc();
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
			QCoreApplication::processEvents();
			SRPCSignalClass::Instance().toLog("addModule " + T::getNamePrefix());
			QCoreApplication::processEvents();
			T* ptr = &T::Instance();
			lst_modules[T::getNamePrefix().toStdString()] = ptr;
			ptr->setTestShow(_show);
			return ptr;
		}
		catch (std::exception& err)
		{
			SRPCSignalClass::Instance().toLog(err.what());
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
	bool UKP_conn = false;

	bool ask_user(QString message, int _default = -1);

	int read_ab(int A, int P_A, int CHSD, QVariantList& res);
	int write_ab(int A, int P_A, QVariantList data);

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
	enum FrameSource {MKI = 0, MKPRM = 1, MKPRM_TH = 2};
	static HMODULE MCA_LIB;

	enum MODE{ MODE_KSH = 0, MODE_TPO, MODE_SPO, MODE_ERR };

	MODE get_mode();
	//enum class CBK_SPO_TYPE : int
	enum CBK_SPO_TYPE_t
	{
		SPO_UNKNOWN = 0,
		SPO,
		TPO,
		FLASH,
		OTHER
	};

	static CBK_SPO_TYPE_t GetSPOTypeForName(const QString& name);
	typedef QMap<int, int> VM_SPO_MAP_t;
	void saveSpoType(int vm_idx, CBK_SPO_TYPE_t spo_type); // vm_idx [0,3]
	CBK_SPO_TYPE_t getSpoType(int vm_idx); // vm_idx [0,3]

	//*********************TRX*********************//
	QMap<int, int> LIT_KADR;

private:
	QMutex mko_buf_mutex;
	enum IMIT_IMF_TYPE	{II_CBK = 0, II_SCHBK = 1, II_KVIT = 2};
	struct styk_str
	{
		styk_str() : in1(0), in2(0), msg("") {}
		styk_str(int _in1, int _in2, QString _msg) : in1(_in1), in2(_in2), msg(_msg) {}
		int in1;
		int in2;
		QString msg;
	};
	typedef QMap<QString, styk_str> styk_map;
	QVariantList MApplication::getOKKData(const QVariantList& NOMER1);
	int MApplication::KONTROL(const QVariantList& NOM1_ZNACH1, int  (MApplication::*Former)  (const QVariantList&, QVariantList*, QVariantList*), 
														   int  (MApplication::*Executer)(QVariantList&, QVariantList),
														   int (*Comp)(const QVariantList&, const QVariantList&));

	int MApplication::FormKeyVal(const QVariantList& src, QVariantList* K, QVariantList* V);

	int test_var;
	QMutex mko_mutex;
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
	/*!
	* \brief Получение условного номера команды по ее имени
	* \param com_name - имя команды
	*/
	int get_num_by_name(QString com_name);
	/*!
	* \brief Проверка полученных по МКО слов КИАК
	* \param nom - условный номер команды
	* \param mask - маска для сравнения слов
	*/
	bool check_kiak_words(int nom, int mask);
	/*!
	*	\brief Проверка КИАК
	*	В зависимости от флага обмены по МКО происходят непосредственно или через ТПО ЦБК
	*	\param IMYA - имя проверяемой команды
	*	\param tpo_flag - признак обмена через ТПО
	*/
	int check_kiak(QString IMYA, bool tpo_flag);

	void init_pp();

	//int decode_utc(const QString& utc);

	static const int BV_MAX = 0x7FFF;
	int get_bv_seconds(const QString& bv);
	double get_bv_seconds_double(const QString& bv);
	int decode_bv_to_tick(const QString& bv);
	int form_vk(const QString& NOM_KOM, const QString& BV);
	int send_command(unsigned int KS, QList<unsigned int> IS, int receive_words = 0, QString KU_Mode = "МКО", int wait_time = 5000);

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
	int VYDAT_DIR(QVariantList SK1, QVariantList SD1)
	{
		return VYDAT_DIR(SK1, SD1, 3000);
	}

	///Формирование битсета для телеметрии ЦБК
	tele_bitset form_list_for_tele()
	{
		return tele_bitset((int)(*getModuleReference<CBKModule>())->getTele());
	}

	//функция для контроля стыковки бкупи
	int check_arr(QList<int> arr);
	void initial_state_test();
	
	void ApplyCounterFunction(const QVariantList& counters_names, void (Counter::*func)(), bool check_name = false);
	void ApplyCounterFunction(const QVariantList& counters_names, void (Counter::*func)(const std::string& msg), const std::string& msg, bool check_name = false);
	template<class T>
	QList<std::shared_ptr<T> > FormCountersList(const QVariantList& counters_names, bool check_names = false);

	AB_Imitator* get_ab_imitator(int MKO, int ADR);
	int BUP_E_9;
	int BUP_E_19;
	int BUP_E_20;
	QThread* bao_temp_ctrl;
	TempControlResThread* temp_ctrl_res;
	SignalBreak13Thread* signal13_thread;
	bool signal13_thread_running;

public slots:
	void set_imit_inf_schbk(QVariantList _schbk)
	{
		imit_inf_schbk = _schbk;
	}
	void set_imit_inf_cbk(QVariantList _inf)
	{
		imit_inf_cbk = _inf;
	}
	void get_imit_kvit_word(QVariantList _kvit)
	{
		imit_kvit_word = _kvit[0].toUInt();
	}
	void SetNPKError(int code, QString err)
	{
		NPK = code;
		this->toProtocol(err);
		emit NPKError(code, err);
	}
	void WaitTPOError(QString msg)
	{
		this->toProtocol(msg);
		SetEvent(TPOErrorEvent);
	}
	void SetAIError()
	{
		NPK_ai = 1;
		SetNPKError(1, "Неожидаемый АИ");
	}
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
		QString tmp;
		emit timeStamp(tmp);
		return tmp;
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

	void BV_OnboardTimeSlot(int bv, QDateTime UTC);

	QString getXML();

public slots:

	//int KONTROL_CHASTOTY(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2); // FIXME - 2nd server

	int VYDAT_KOMANDU_V_MBK07(QString BLOK, QString KOMANDA, QString REZHIM);
	int USTANOVIT_RM_MBK07_PI8(int FM, int PSP);
	int USTANOVIT_RM_MBK07_VTF();
	int USTANOVIT_RM_MBK07_IM();
	int USTANOVIT_RM_MBK07_VXOD(QString ANTENNA);
	int USTANOVIT_RM_MBK07_LIT(int NOMER, int REZHIM);
	int USTANOVIT_RM_MBK07_PI8BRTK(int PRIZNAK);
	int USTANOVIT_KPRM_LIT(int NOMER, int REZHIM);
	int SBROS_KOD_DEKOD_RM_MBK07();
	int USTANOVIT_MOSHHNOST_KPRD(int MOSHH);
	int USTANOVIT_USTROJSTVO_KPI(QString USTR);
	int USTANOVIT_USTROJSTVO_IK(QString USTR);
	int PODKLYUCHIT_KPRD_VXOD(QString ANT);
	int IMYA_DISKA_KPRD(QString IMYA_DISKA);
	int SFORMIROVAT_LITERY_KPRD(int KOD_0, int SHAG, int SDVIG_0, int SDVIG_1);
	int USTANOVIT_KPRD_CHASTOTA(int NOMER_LITERY, QString RASSTROJKA);
	int USTANOVIT_RM_MBK07_PI15();
	int MKPA_KSH(int NOM);
	int MKPA_OU(int NOM);
	int MKPA_AB(int ADR, int NOM);
	int MKPA_UDAL_AB(int ADR, int NOM);
	int SAMOKONTROL_MKPA_RK1();
	int SAMOKONTROL_MKPA_RK2();
	int PODKL_ATTEN_VXOD(QString NAPR, QString RAZ);
	int UST_ATTEN_OSL(QString NAPR, double OSL);
	int UST_PRED_MOSHH(QString NAPR, double NIZH, double VERX);
	int IZMER_MOSHH_MVI(QString NAPR, double& MOSHH);

	//int VKL_BKUPI(QString SHINA, double MIN, double MAKS);
	//int KONT_MOSHH(const QList<QVariant>& SHINN_ZNACHN_DN_);

	int VKLYUCHIT_BECH(int KONF);

	int VYDAT_DIR(QVariantList SK1, QVariantList SD1, int VREMYA);
	int ZADAT_DANNYE(int A, int P_A, QVariantList SDN_);
	int ZADAT_DANNYE_OS(int A, int P_A, QVariantList SDN_, int OS);
	///////////////
	int USTANOVIT_OBMEN_MKO(int NOMER);
	int USTANOVIT_LINIYA_MKO(QString LINIYA);
	int USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH, int CHISLO, int POZ, int BIT);
	int SNYAT_ISKAZHENIYA_MKO();
	int USTANOVIT_VREMYA_OTVETA(int A, int MKO, int T);
	int ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1);
	int ZAPIS_AB_NEP_FAJL(int A, int P_A, QString IMYA_FAILA, int ZAD);
	int CHTENIE_AB_NEP(int A, int P_A, int CHSD);
	int VYDAT_OU_NEP(QString IMYA, int A);
	int VYDAT_NEP_SP(QString IMYA, QVariantList SD1_ZNACHENIE1);
	int VYDAT_NEP_KOM(int KS, QVariantList SD1);
	int ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1);
	int CHTENIE_AB_TPO(int A, int P_A, int CHSD);
	int VYDAT_OU_TPO(QString IMYA, int A);
	int VYDAT_TPO_SP(QString IMYA, QVariantList SD1_ZNACHENIE1);
	int VYDAT_TPO_KOM(int KS, QVariantList SD1);
	int NOMER_KU(QVariantList IMYA1, QVariantList& NOMER);
	int IMYA_KU(QVariantList NOMER1, QVariantList& IMYA);
	int ZADAT_NAPRYAZHENIE(int voltage, int chan);
	int PEREZAGRUZIT_MONITOR();

	int PODKL_KPA_ASN();
	int VYPOLNIT_KPA_ASN(QString kom);
	int OTKLYUCHIT_KPA_ASN(QString TEKST);

	//int KONT_CBK();
	//int VVOD_CBK(QString TIP, QString IMYA, const QList<QVariant>& VMI_);

	//int REZHIM_KONTR_KADRA(QString REZHIM);

	int VKLYUCHIT_MBK02(int KONF);
	int VYKLYUCHIT_MBK02();
	int VKLYUCHIT_14R732(int KONF, int Tmu, int Tvchm);
	int VYKLYUCHIT_FM_14R732();
	int USTANOVIT_MBK02_LITERA(int NOMER_LITERY);
	int VKLYUCHIT_ASN(int KONF);
	int VYKLYUCHIT_ASN();
	int VKLYUCHIT_MBK04(int KONF);
	int VYKLYUCHIT_MBK04();
	int VKLYUCHIT_LKA05(int KONF, int Tmu);
	int VYKLYUCHIT_FM_LKA05();
	int VKLYUCHIT_14R733(int KONF1, int KONF2, int Tmu, int Tvchm);
	int VYKLYUCHIT_14R733(int VREMYA_OZH_MU);
	int VKLYUCHIT_MBK07(int KONF);
	int VYKLYUCHIT_MBK07();
	int VKLYUCHIT_BUP_AFS(int KONF);
	int VYKLYUCHIT_BUP_AFS();
	int USTANOVIT_MBK07_LIT(int NOMER);
	int USTANOVIT_MBK04_PI15();
	int USTANOVIT_MBK04_PI8();
	int USTANOVIT_MBK04_VTF();
	int USTANOVIT_14R733_PI15(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI);
	int USTANOVIT_14R733_PI8(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI);
	int USTANOVIT_14R733_VTF(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI);
	int USTANOVIT_MBK07_PI15();
	int USTANOVIT_MBK07_PI8(int FM, int PSP);
	int USTANOVIT_MBK07_VTF();
	int USTANOVIT_MBK07_IM();
	int USTANOVIT_MBK07_VYXOD(QString ANTENNA);

	int NOMER_OK(QVariantList IMYA1, QVariantList& NOMER);
	int IMYA_OK(QVariantList NOMER1, QVariantList& IMYA);
	int KONTROL_OK(QVariantList NOM1_ZNACH1);
	int USTANOVIT_OK(QVariantList NOM1_ZNACH1);
	int KONTROL_OK_MKO(QString BV, QVariantList NOM1_ZNACH1);
	int CHTENIE_OK_MKO(QString BV, QVariantList& IMYA_MASSIVA, QVariantList NOMER1);

	int USTANOVIT_NPK_OK_MON(QVariantList NOM1_ZNACH1);
	int SNYAT_NPK_OK_MON(QVariantList NOM1_ZNACH1);

	int USTANOVIT_NPK_KOMAND(QVariantList NOM1_ZNACH1);
	int SNYAT_NPK_KOMAND(QVariantList NOM1_ZNACH1);

	// Контроль циклограммы
	int CIKLOGRAMMA_SBROS_BV();
	int OZHIDANIE_BV(QString BV, int TAJMAUT);
	int CIKLOGRAMMA_KONTROL(QString IMYA, QString SHAG1);
	int CIKLOGRAMMA_STOP();
	int CIKLOGRAMMA_OPROS();
	int CIKLOGRAMMA_SOOBSHHENIYA();
	int CIKLOGRAMMA_SHAGI_OPROS(QString SHAGI);
	int CIKLOGRAMMA_BLOK_OPROS(QVariantList BLOK1);

	int KONTROL_OKK(QVariantList NOM1_ZNACH1);
	int KONTROL_OK_CO(QVariantList NOM1_ZNACH1);
	int CHTENIE_OK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int KONTROL_OKK_CO(QVariantList NOM1_ZNACH1);
	int CHTENIE_OKK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int CHTENIE_OK_CO(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int CHTENIE_OKK_CO(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int CHTENIE_ARU_MBK02(int NOM, QString LIN, int& IMYA);
	int CHTENIE_OKA_MBK07(QVariantList& OKA_MBK);
	int KONTROL_OKA_MBK07(QString PAR);
	int KONTROL_OKA_BECH_E();
	int KONTROL_KIAK(QString IMYA);
	int KONTROL_KIAK_NEP(QString IMYA);
	int KONTROL_ZAPROS(int N);
	int KONTROL_ZAPROS0(int T, int VREM_OZH, int DOPUSK, int KONTROL_VREMENI_MKO);
	int KONTROL_ZAPROS5(int T, int DOPUSK, QString PRIZNAK_FSHV, QString PRIZNAK_FINIK);
	int KONTROL_SM(QString IMYA_SM, QString L, double MIN, int T, int DOP);
	//int KONTROL_OOCH(int N, int T, int DOP, QString IMYA);
	//int KONTROL_SOCH(int N, int T, int DOP, QString IMYA);
	//int KONTROL_DZCH(int N, int T, int DOP, QString IMYA);
	int KONTROL_FSHV(int T, int DOP);
	int KONTROL_FINIK(int T, QString SM, int DOP);
	int KONTROL_OS(int ZNACHENIE);
	int KONTROL_SD(int NOMER, int ZNACHENIE, int MASKA);
	int KONTROL_NET_OS();
	int RAZRESHIT_PRERYV(QVariantList N1);
	int VYDAT_PRERYV(int n);
	int PODKLYUCHIT_VYX_BRTK(int VYX, QString SREDSTVO);
	int KONTROL_VYX_BRTK(QVariantList& IMYA_MASSIVA_ZAPISI, QVariantList MASSIV_MIN1, QVariantList MASSIV_MAKS1);
	int KONTR_SINXR_BKOI(int VX);
	int KONTROL_TM_CBK(QVariantList IMYA1_ZNACHENIE1);
	int KONTROL_TM_14R732(QVariantList IMYA1_ZNACHENIE1);
	int KONTROL_TM_14R733(QVariantList IMYA1_ZNACHENIE1);
	int KONTROL_TM_ONA(QVariantList IMYA1_ZNACHENIE1);
	int KONTROL_GSCH_14R733(int NK, QVariantList K1);
	int KONTROL_NALICHIYA_GSCH(int NALICHIE, int NK, QVariantList K1);
	int REZHIM_ZAPROS6(int N);
	int KONTROL_TERMODATCHIKOV(int STD_NIZH, int STD_VERX, QVariantList& STD_VYX);
	int KONTROL_TD_BSDK(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX);
	int KONTROL_TD_UKP(double STD_NIZH, double STD_VERX, QVariantList& STD_VYX);
	int KONTROL_NAGREVATELEJ(int SNAG_NIZH, int SNAG_VERX, QVariantList& SNAG_VYX);
	int KONTROL_TD_BAO(int FLAG);
	int ZADAT_TIP_BAO(QString TIP);
	int KONTROL_ANALOGOVYX_TD(int FLAG);
	int VKLYUCHIT_REG_SP13(QString chanel);
	int OTKLYUCHIT_REG_SP13();

	int USTANOVIT_REZHIM_KPI(QString REZH);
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
	int KONTROL_KPI1(QString VID, int KPI, int KOD_DONESENIA);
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

	int CHTENIE_PARAMETROV_KPI(QVariantList& IMYA);
	int CHTENIE_PARAMETROV_SINXR(QVariantList& IMYA);
	int CHTENIE_NK(int& IMYA);

	int KONTROL_CBK();
	int CHT_CBK(QString VM, int PROGR, int ADRES, int DLINA, QVariantList& DANNYE);
	int VVOD_CBK(QString TIP, QString IMYA, QVariantList VM1);
	int VVOD_CBK_MKO_VM(QString TIP, QString IMYA, QVariantList VM1);
	int VVOD_CBK_MKO_VM_MMO(QString IMYA, QVariantList VM1);
	int SRAVNIT_CBK(QString TIP, QString IMYA, QVariantList VM1);
	int STERET_CBK(QString VM, int NOMER);
	int VKLYUCHIT_VM_CBK(QString IMYA);
	int VYKLYUCHIT_VM_CBK(QString IMYA);
	int ZAMENA_VM_MKO(QString IMYA);
	int ZHDAT_SOOBSHHENIE_CBK(int KOD, QString INFO, int PADR, int SKOLKO);
	int POLUCHIT_KONFIG_CBK();
	int REKONFIG_CBK();
	int IZMENIT_ZAGRUZCHIK_CBK(QString IMYA_FAJLA);
	int SCHITAT_ZAGRUZCHIK_CBK(QString& IMYA_FAJLA);

//////////////операторы счета времени/////////////////////////

	int PUSK_NARABOTKI(QVariantList IMYA1);
	int PUSK(QString IMYA, QString EI);
	int PUSK_TAJMER(QString IMYA, int T, QString EI);
	int OSTANOV(QVariantList IMYA1);
	int OSTANOV_NARABOTKI(QVariantList IMYA1);
	int OZHIDANIE(double T, QString ED);
	int OBNULENIE_SCHETCHIKA(QVariantList IMYA1);
	int CHTENIE_SCHETCHIKA(QString IMYA_SCH, int& IMYA_PER);

/////////////////мониторинг мко//////////////////////////////////////

	int USTANOVIT_NPK_MKO(int& ID, int LINIYA, int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, int DLIT, QVariantList MASS1);
	int USTANOVIT_NPK_MKO_OS(int& ID, int LINIYA, int ADR, int PADR, int NAPR, QString BV_NACHALO, QString BV_KONEC, int DLIT, QVariantList MASS1, int OS);
	int SNYAT_NPK_MKO(int ID);
	int DA_NPK_MKO(int ID);
	int NET_NPK_MKO(int ID);
	int POLUCHIT_SD_NPK_MKO(int ID, QVariant& DANNYE);
	int POLUCHIT_VSE_SD_NPK_MKO(int ID, QVariantList& DANNYE);

/////////////////сервисные и технологические команды/////////////////

	int VKLYUCHIT_NI();
	int VYKLYUCHIT_NI();
	int VKLYUCHIT_NI_BKOI(double NAPR, int REG);
	int VYKLYUCHIT_NI_BKOI();
	int PODKLYUCHIT_NI(QString USTR);
	int OTKLYUCHIT_NI();
	int VKLYUCHIT_S_14R732(QString K);
	int VKLYUCHIT_S_LKA_14R733(QString K);
	int OTKLYUCHIT_S_14R732();
	int OTKLYUCHIT_S_LKA_14R733();
	int VKLYUCHIT_RBSH_14R733();
	int OTKLYUCHIT_RBSH_14R733();
	int VKLYUCHIT_S_CBK(QVariantList VM1);
	int OTKLYUCHIT_S_CBK(QVariantList VM1);
	int ZAZHAT_CBK(int MASKA);
	int ZAZHAT_CBK_VM(QVariantList VM1);
	int VYDAT_KU_S_MCA(QString IMYA, QString VYX);
	int VYDAT_KU_S(QString IMYA, QString VYX);

	/////////////////операторы имитации информации/////////////////
	int USTANOVIT_IMIT_SP(QVariantList ETALON1);
	int PARAMETRY_IMIT_SP(int VX, QVariantList VYX1);
	int VKLYUCHIT_IMIT_SP(int PRIZNAK_CIKLA); 
	int OTKLYUCHIT_IMIT_SP(); 
	int USTANOVIT_SCHBK(int SCHBK); 
	int USTANOVIT_SCHBI(QVariantList SCHBI1); 
	int VKLYUCHIT_IMIT_SCHBK(); 
	int OTKLYUCHIT_IMIT_SCHBK(); 
	int USTANOVIT_IMIT_KVIT(QVariantList IMYA1); 
	int VKLYUCHIT_IMIT_KVIT(); 
	int OTKLYUCHIT_IMIT_KVIT(); 
	int USTANOVIT_IMIT_INF_CBK(QVariantList IMYA); 
	int VKLYUCHIT_IMIT_INF_CBK(); 
	int OTKLYUCHIT_IMIT_INF_CBK(); 
	int VKLYUCHIT_IMIT_KADR_TAKTY(double CHASTOTA, int PERIODY, int DLINA, int FRONT);
	int PEREDAT_MASSIVY_BKOI(QString IMYA_FAJLA);
	int OCHISTIT_MASSIVY_BKOI();
	int SOSTOYANIE_IMIT_BKOI(QVariant& SOST);
	int VKLYUCHIT_IMIT_BKOI();
	int VYKLYUCHIT_IMIT_BKOI();

	/////////////////// Операторы непрерывного контроля
	int VKLYUCHIT_CIKLICHESKIJ_OPROS(QString IMYA);
	int VYKLYUCHIT_CIKLICHESKIJ_OPROS(QString IMYA);
	int USTANOVIT_NPK_PR(QVariantList N1);
	int SNYAT_NPK_PR(QVariantList N1);
	int USTANOVIT_NPK_ZAMYK();
	int SNYAT_NPK_ZAMYK();
	int USTANOVIT_NPK_MKO1(QVariantList ADR1);
	int SNYAT_NPK_MKO1(QVariantList ADR1);
	int USTANOVIT_NPK_OK(QVariantList N1);
	int SNYAT_NPK_OK(QVariantList N1);
	int USTANOVIT_NPK_CBK();
	int SNYAT_NPK_CBK();


	//////////////////// Операторы для имтатора ТПО
	int PODKLYUCHIT_IMIT_TPO();
	int OTKLYUCHIT_IMIT_TPO();
	int ZAPUSTIT_IMIT_TPO();
	int ZADAT_DANNYE_IMIT_TPO(int PODADR, QVariantList SD1);
	int ZADAT_PAUZA_IMIT_TPO(int PAUZA);
	int ZADAT_PRERYV_IMIT_TPO();
	int OCHISTIT_IMIT_TPO();

	int PODKLYUCHIT_IMIT_SPO_BU();
	int OTKLYUCHIT_IMIT_SPO_BU();
	int ZAPUSTIT_IMIT_SPO_BU();
	int ZADAT_CHTENIE_IMIT_SPO_BU(int ADR, int PODADR, int CHISLO_SD);
	int ZADAT_DANNYE_IMIT_SPO_BU(int ADR, int PODADR, QVariantList SD1);
	int ZADAT_PAUZA_IMIT_SPO_BU(int PAUZA);
	int ZADAT_PRERYV_IMIT_SPO_BU();
	int OCHISTIT_IMIT_SPO_BU();



	//////////////////// Операторы для имтатора абонента
	int PODKLYUCHIT_IMIT_AB(int MKO, int ADR);
	int OTKLYUCHIT_IMIT_AB(int MKO, int ADR);
	int ZAPUSTIT_IMIT_AB(int MKO, int ADR);
	int ZADAT_DANNYE_IMIT_AB(int MKO, int ADR, int PODADR, QVariantList SD1);
	int ZADAT_DANNYE_IMIT_AB_BV(int MKO, int ADR, int PODADR, QVariantList SD1, QString VREMYA);
	int ZADAT_PAUZA_IMIT_AB(int MKO, int ADR, int PAUZA);
	int OCHISTIT_IMIT_AB(int MKO, int ADR);
	int OBNARUZHIT_AB(int MKO, int ADR, int& REZ);
	int IMITACIYA_UKP(int VKL, QString BV);
	int ZADAT_DANNYE_IMIT_UKP(QString MASSIV, QString BV, QVariantList NOM1_ZNACH1);
	int ZADAT_DANNYE_IMIT_UKP_FAJL(QString FAJL);
	int OPROS_IMIT_UKP(int& SOST);
	int IGNOR_VREMYA_UKP();
	int ZADAT_DANNYE_IMIT_AB_OS(int MKO, int ADR, int PODADR, QVariantList SD1, int OS);
	int ZADAT_DANNYE_IMIT_AB_OS_BV(int MKO, int ADR, int PODADR, QVariantList SD1, int OS, QString VREMYA);
	int STARAYA_IMITACIYA_UKP(int VKL);
	///////////////////// Операторы для СПО-БУ

	int VYDAT_SK(QVariantList SLOVO1, QString KANAL);
	int VYDAT_KU(QString KOMANDA);
	int VYDAT_KU_VCH(QString KOMANDA);
	int VYDAT_MASSIV_KU_VCH(QVariantList KOMANDA1_BV1);
	int REZHIM_KOMAND_VCH(QString REZHIM);
	int USTANOVIT_FORMAT_KOMAND(QString FORMAT);
	int UST_BV(QString BV);
	int UST_BV_VCH(QString BV);
	int STOP_BV();
	int PUSK_BV();
	int ZAP_M(QString M, int NOMER, QVariantList SD1);
	int UE_M(QString M, int NOMER, int MASKA);
	int UN_M(QString M, int NOMER, int MASKA);
	int CHT_PZU(int ADR, QVariantList& IMYA_MASSIVA);
	int CHT_OZU(int ADR, QVariantList& IMYA_MASSIVA);
	int CHT_M(QString M, int NOMER, QVariantList& SOOBSHHENIE);
	int KU_F4(int ADR, QString KOMANDA);
	int VS_MCA();
	int REAL_MIP(int MIP);
	int ZAP_CHKU(int NOMER_CHKU, int UPR_SLOVO);
	int UE_CHKU(int NOMER_CHKU, int MASKA);
	int UN_CHKU(int NOMER_CHKU, int MASKA);
	int ZAP_ABN(int ADR, int PADR, int BAJT_DANNYX);
	int ZAP_CHIS(int NOMER_CHIS, int INFORMACIYA);
	int ZAP_CHKO(int NOMER_CHKO, double SLOVO_CHKO);
	int ZAP_CHKD(int NOMER_CHKD, double CHISLO);
	int MIP(QString IZDELIE, QVariantList SLOVO1);
	int ZAP_CHMP(int NOMER_CHMP, QVariantList SLOVO1);
	int UST_0_BV(QString VREMYA_UTC);
	int UST_UTC(QString VREMYA_UTC);
	int ISX_VV_VS();
	int CHT_AB(int ADR, int PADR, int CHISLO_SLOV);
	int ZAP_AB(int ADR, int PADR, QVariantList SLOVO1);
	int MCHT_AB(int ADR, int PADR, int CHISLO_SLOV, int CIKL);
	int MZAP_AB(int ADR, int PADR, QVariantList SLOVO1);
	int ZAP_CHMBO(int NOMER, QVariantList SLOVO1);
	int ZAP_CHMBR(int NOMER, QVariantList SLOVO1);
	int VK_ZAP(QString NOM_KOM, QString BV);
	int VKO_ZAP(QString NOM_KOM, QString BV);
	int VK_STIR(QString NOM_KOM, QString BV);
	int VK_STIR_ADR(int ADR);
	int VK_STIR_KMD(QString NOM_KOM);
	int VK_STIR_VSE();

	int _CHT_PZU(int ADR, QVariantList& IMYA_MASSIVA, bool _VCH);
	int _CHT_OZU(int ADR, QVariantList& IMYA_MASSIVA, bool _VCH);
	int _CHT_M(QString M, int _NOMER, QVariantList& SOOBSHHENIE, bool _VCH);
	int _KU_F4(int _ADR, QString KOMANDA, bool _VCH);
	int _VS_MCA(bool _VCH);
	int _REAL_MIP(int MIP, bool _VCH);
	int _ZAP_CHKU(int _NOMER_CHKU, int _UPR_SLOVO, bool _VCH);
	int _UE_CHKU(int _NOMER_CHKU, int _MASKA, bool _VCH);
	int _UN_CHKU(int _NOMER_CHKU, int _MASKA, bool _VCH);
	int _ZAP_ABN(int _ADR, int _PADR, int _BAJT_DANNYX, bool _VCH);
	int _ZAP_CHIS(int _NOMER_CHIS, int _INFORMACIYA, bool _VCH);
	int _ZAP_CHKO(int _NOMER_CHKO, double SLOVO_CHKO, bool _VCH);
	int _ZAP_CHKD(int _NOMER_CHKD, double CHISLO, bool _VCH);
	int _MIP(QString IZDELIE, QVariantList SLOVO1, bool _VCH);
	int _ZAP_CHMP(int _NOMER_CHMP, QVariantList SLOVO1, bool _VCH);
	int _UST_0_BV(QString VREMYA_UTC, bool _VCH);
	int _UST_UTC(QString VREMYA_UTC, bool _VCH);
	int _CHT_AB(int _ADR, int _PADR, int _CHISLO_SLOV, bool _VCH);
	int _ZAP_AB(int _ADR, int _PADR, QVariantList SLOVO1, bool _VCH);
	int _ZAP_CHMBO(int _NOMER, QVariantList SLOVO1, bool _VCH);
	int _ZAP_CHMBR(int _NOMER, QVariantList SLOVO1, bool _VCH);
	int _RAZRESH_MIP(int ADR_PPZU, int NOMER, bool _VCH);
	int _ZAPRET_MIP(int NOMER, bool _VCH);
	int _OTKL_VM_CBK(QVariantList VM1, bool _VCH);
	int _VK_ZAP(QString NOM_KOM, QString BV, bool _VCH);
	int _VKO_ZAP(QString NOM_KOM, QString BV, bool _VCH);
	int _VK_STIR(QString NOM_KOM, QString BV, bool _VCH);
	int _VK_STIR_ADR(int _ADR, bool _VCH);
	int _VK_STIR_KMD(QString NOM_KOM, bool _VCH);
	int _VK_STIR_VSE(bool _VCH);
	int _UST_BV(QString BV, bool VCH);

	int CHT_PZU_VCH(int ADR, QVariantList& IMYA_MASSIVA);
	int CHT_OZU_VCH(int ADR, QVariantList& IMYA_MASSIVA);
	int CHT_M_VCH(QString M, int NOMER, QVariantList& SOOBSHHENIE);
	int KU_F4_VCH(int ADR, QString KOMANDA);
	int VS_MCA_VCH();
	int REAL_MIP_VCH(int MIP);
	int ZAP_CHKU_VCH(int NOMER_CHKU, int UPR_SLOVO);
	int UE_CHKU_VCH(int NOMER_CHKU, int MASKA);
	int UN_CHKU_VCH(int NOMER_CHKU, int MASKA);
	int ZAP_ABN_VCH(int ADR, int PADR, int BAJT_DANNYX);
	int ZAP_CHIS_VCH(int NOMER_CHIS, int INFORMACIYA);
	int ZAP_CHKO_VCH(int NOMER_CHKO, double SLOVO_CHKO);
	int ZAP_CHKD_VCH(int NOMER_CHKD, double CHISLO);
	int MIP_VCH(QString IZDELIE, QVariantList SLOVO1);
	int ZAP_CHMP_VCH(int NOMER_CHMP, QVariantList SLOVO1);
	int UST_0_BV_VCH(QString VREMYA_UTC);
	int UST_UTC_VCH(QString VREMYA_UTC);
	int CHT_AB_VCH(int ADR, int PADR, int CHISLO_SLOV);
	int ZAP_AB_VCH(int ADR, int PADR, QVariantList SLOVO1);
	int ZAP_CHMBO_VCH(int NOMER, QVariantList SLOVO1);
	int ZAP_CHMBR_VCH(int NOMER, QVariantList SLOVO1);
	int RAZRESH_MIP(int ADR_PPZU, int NOMER);
	int RAZRESH_MIP_VCH(int ADR_PPZU, int NOMER);	
	int ZAPRET_MIP(int NOMER);
	int ZAPRET_MIP_VCH(int NOMER);
	int OTKL_VM_CBK(QVariantList VM1);
	int OTKL_VM_CBK_VCH(QVariantList VM1);
	int VK_ZAP_VCH(QString NOM_KOM, QString BV);
	int VKO_ZAP_VCH(QString NOM_KOM, QString BV);
	int VK_STIR_VCH(QString NOM_KOM, QString BV);
	int VK_STIR_ADR_VCH(int ADR);
	int VK_STIR_KMD_VCH(QString NOM_KOM);
	int VK_STIR_VSE_VCH();

	int PERIOD_TOKA_UTECHKI(int VREMYA);
	int VKL_KONTROL_TOKA_UTECHKI();
	int OTKL_KONTROL_TOKA_UTECHKI();
	int PODKL_K_CVK();
	int OTKL_CVK();
	int SNYAT_NPK_MOSHH();
	int USTANOVIT_NPK_IZOLYACII(int R, QString PR);
	int SNYAT_NPK_IZOLYACII();

	int PODKLYUCHIT_MPSH(int KR, int MKO);
	int OTKLYUCHIT_MPSH();
	int PODKLYUCHIT_MPR(int KR, int MKO, int FK);
	int OTKLYUCHIT_MPR();
	int VOJTI_SINXR(int KA, int KP, int SI, int PK, int KD, int NS, int PKOI, int KKK);
	int VYDAT_KPI_MCA(int KANAL, int KD, int VI, int CHSKPI, int RKN, int PKPI2, QVariantList KPI1);
	int REZHIM_PRIEMA_MCA(QString REZHIM);
	int ZAVERSHENIE_SEANSA_MPSH();
	int ZADANIE_RAB_KA(int KA, int SI);
	int VYBOR_UST_UPR_MPSH_MPR(QString UST);
	int VYBOR_UST_UPR_IBEP(QString UST);
	int UST_SIGNAL_MPSH_MPR(QString UST, int KR, QString SIGNAL);
	int SNYAT_SIGNAL_MPSH_MPR(QString UST, int KR, QString SIGNAL);
	int SCHIT_SOST_LINIJ_MPSH_MPR(QString UST, int KR);
	int VYDAT_KMD_MPSH_MPR(int ADR, int PODADR, QString NAPR, int CHSD, QVariantList SD1);

public:
	#include <SHRFunc\MSHRFNC.h>
private:
	//#include "Operatory_upravleniya_sredstvami_MKPA_impl.hpp"
	//#include "Operatory_upravleniya_ustrojstvami_BKUPI_impl.hpp"
	//#include "Operatory_upravleniya_nepreryvnym_kontrolem_impl.hpp"
	//#include "Operatory_vydachi_texnologicheskix_komand_i_signalov_impl.hpp"
	//#include "Operatory_imitacii_informacii_impl.hpp"
	//#include "Operatory_scheta_vremeni_impl.hpp"
	//#include "Operatory_kontrolya_vnekadrovoj_informacii_impl.hpp"
	//#include "Trebovaniya_k_operatoram_upravleniya_kontrolem_ASN_E_impl.hpp"
	//#include "Operatory_vydachi_informacii_po_VCH_vxodu_i_kontrolya_rezultatov_ee_priema_impl.hpp"
	//#include "Operatory_vydachi_komand_po_MKO_impl.hpp"
	//#include "Operatory_dlya_kontrolya_CBK_i_raboty_s_servisnymi_kanalami_CBK_i_LKA_impl.hpp"
	//#include "Operatory_kontrolya_ustrojstv_BKUPI_impl.hpp"
	//#include "Operatory_dlya_imitacii_soobshhenij_TPO_CBK_impl.hpp"
	//#include "Operatory_dlya_imitacii_soobshhenij_SPO_BU_CBK_impl.hpp"
	//#include "Operatory_dlya_imitacii_abonenta_MKO_impl.hpp"
	//#include "Operatory_dlya_vzaimodejstviya_s_SPO_BU_impl.hpp"
	//#include "Operatory_kontrolya_raboty_SPO_BU_impl.hpp"
	//#include "Operatory_upravleniya_BS_MCA_impl.hpp"
	//#include "Operatory_dlya_vydachi_KPI_cherez_PU_impl.hpp"
/////////////////////////////////////////////////////////
public slots:
/////////////////////////////////////////////////////////
	// слот получения сообщения МКО
	void slotWaitMsg(int KS, int chan, QVariantList data, int os);

	// слот получения информации о подаче питания
	void slotIBEPIncl();
/////////////////////////////////////////////////////////
	void ExecuteASNCmd(int cmd, QString str);

	void Interupt()
	{
		FOIModule::Instance().CBK_interupt();
	}
	void getStatus();	
	///Соединение с монитором
	bool connect_to_monitor();
	///Соединение с КПА МБК07
	bool connect_mbk07();
	bool connect_ukp();
	bool disconnect_ukp();
	void dataFromFrameSlot(QVariantList frame_data);
signals:
	void imitInfUpdated(QVariantList new_cbk_inf, int inf_type);
	void stopSendFrameInf();
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение об изменении статуса устройства
	 *	\param ibep_state - состояние ИБЭП
	 */
	void changeIbepStatus(QString state_str);
	void kpiSend();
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
	void keepAlive();
	void NPKError(int code, QString msg);
	void AbImitatorsListUpdate(QVariantList ab_list);
	void hasNewTdData(QVariantList data);
private:
	VM_SPO_MAP_t vm_spo_map;
	void storeSpoTypeMap();
	void loadSpoTypeMap();
	MODE mode;
	RPC_mbk07_SLOT_Thread mbk07_slot_thr;
	RPC_mbk07_SIGNAL_Thread mbk07_signal_thr;
	std::shared_ptr<RPC_mbk07_SLOT_Object> mbk07_obj;
	RPC_UKP_SLOT_Thread ukp_slot_thr;
	RPC_UKP_SIGNAL_Thread ukp_signal_thr;
	std::shared_ptr<RPC_UKP_SLOT_Object> ukp_obj;
	bool mbk07_connect(const QString& _addr, int _slot_port, int _signal_port);
	bool ukp_con(const QString& _addr, int _slot_port, int _signal_port);
	bool ukp_serv;
	QSettings cvk_settings;
	QString mca_dll_path;
	QString strByParams(double U, double I, double P, int Rmin, int Rmax);
	IbepStateThread ibep_thread;
	SyncFramesClass sync_frames;
	bool vch_mpsh;
	QList<int> oks_on_npk;
	///переменная для хранения общего результата тестирования
	bool all_tested;
	QString lit_disc_name;
	typedef QMap<QString, std::shared_ptr<Counter> > COUNTER_MAP;
	typedef std::map<QString/*имя счетчика*/, QString/*имя свойства*/ > NARABOTKI;
	COUNTER_MAP m_counters;
	static NARABOTKI narabs;
	QList<int> make_rek_mid_pyro(int i_1, QList<int>& source);
	//boost::shared_ptr<MBK07Lib::MBK07Appl> mbk07_obj;
	static int FormRKNKPI32(int adr, int sub_adr, unsigned short data_word);
	template<int modeCode>
	int USTANOVIT_14R733_MODE(int V1, int V2, int V3, int V4, int PKV, int NSCHBI, int NK, int PI);
	void connectToIbep();
	int SET_DIRECTIVE(int Code, QVariantList data = QVariantList(), int timeout = 60);

	typedef bool (CBKModuleDevice::*tpMethod)(RomInteractionInterface* pRom, QString romname);
	int OPERATE_SPO_CBK(CBKModuleDevice::RomInterfaceType channel, tpMethod operation, QString TIP, QString IMYA, QVariantList VM1);

	///Список модулей
	MODULE_LIST lst_modules;
	//Command_Table command_table;
	QVariantList data_from_abonent;
	///Адрес МКПА на шине МКО по умолчанию
	static const int default_address = 1;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;

	// Обёртка для запросов
	int int_KONTROL_ZAPROS(int T, const QVariantList& intSet1, const QVariantList& intSet2);

	time_t  getTimeStamp()
	{
		return time(nullptr);
	};

	FrameSource frame_source;
	SettingsManager m_config;
	QVariantList imit_inf_cbk;
	QVariantList imit_inf_schbk;
	unsigned int imit_kvit_word;
	bool is_working;
	int NPK;
	int NPK_power;
	int NPK_ai;
	HANDLE TPOErrorEvent;
	QVariantList startCurrents;
	QStringList startupErrors;
	//QSettings m_config;
	std::shared_ptr<RPC_monitor_SLOT_Object> mon;
	boost::shared_ptr<TPO_Imitator> tpo_imitator;
	boost::shared_ptr<BU_Imitator> bu_imitator;
	boost::shared_ptr<UKP_Imitator> ukp_imitator;
	QMap<QString, int> ukp_map;
	typedef QMap<int, boost::shared_ptr<AB_Imitator> > AB_MAP;
	typedef QMap<int, AB_MAP> AB_FULL_MAP;
	AB_FULL_MAP ab_imitators;
	QVariantList ab_imitators_state;
	int latest_bv;
	QDateTime latest_UTC;
	QString ustr_kpi = "КПРД";
	QString ustr_ik = "РМ_МБК07";
	bool new_bu;
	QVariantList frames_data_for_mode;
	bool checkFrameData(int type);
	bool schwarz_found;
	QList<int> bkoi_numbers;
	BKOI_Imitator bkoi_imitator;
	bool modules_ready;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif