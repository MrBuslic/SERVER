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
#include <QAXBindable>
#include <QAxFactory>
#include <QTimer>
#include <QTime>
#pragma warning (pop)

#include "Counters.hpp"

#include "common.h"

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

#include "RRC101Module.h"
#include "RbStdModule.h"
#include "PSModule.h"
#include "KP50Module.h"
#include "VVKModule.h"
#include "IS4Module.h"
#include "OLSModule.h"
#include "MBASEModule.h"
#include "MN8Module.h"
#include "MN3Module.h"
#include "MFSKModule.h"
#include "RS422Module.h"
//#include "ASN/ASNModule.h"
#include "OSC5Module.h"
#include "ADSModule.h"
#include "NRPZModule.h"
#include "Test_1003.h"
#include "FRAMEModule.h"
#include "STUFFModule.h"
#include "N9010AModule.h"
#include "DPO4054BModule.h"

#include "Settings.h"

#include "table.h"
#include "kiak_table.h"

#include <windows.h>

class KP100_thread : public QThread
{
	Q_OBJECT
public:
	KP100_thread() : QThread(), running(false){}
	void set_kp50_handler(KP50ModuleDevice* _kp50_handler) 
	{
		kp50_handler = _kp50_handler;
	}
	void stop_thread()
	{
		running = false;
	}
	void run();
private:
	bool running;
	KP50ModuleDevice* kp50_handler;
signals:
	void kp100_u(double u);
};


class ResistUIKsoi_thread : public QThread
{
	Q_OBJECT
public:
	ResistUIKsoi_thread() : QThread(), running(false), is4(0), vvk(0), 
		etalon_resist(100000), izm_delay(3000), izm_resist(14000), puop_minus(10e9), puop_plus(10e9)
	{}

	void setHandlers(IS4ModuleDevice* is4, VVKModuleDevice* vvk)
	{
		this->is4 = is4;
		this->vvk = vvk;
	}
	void stop_thread()
	{
		running = false;
	}
	void measure(double& U1, double& U2, double& Rplus, double& Rmin);
	QMutex mtx;
	void run();
	void setEtalonResist(const double& etalon_resist);
	void set_params(int etalon, int delay, double izm)
	{
		etalon_resist = etalon * 1000;
		izm_delay = delay * 1000;
		izm_resist = izm * 1000;
	}
private:
	double etalon_resist;
	double izm_delay;
	double izm_resist;
	double puop_minus;
	double puop_plus;
	double et_minus;
	double et_plus;
	IS4ModuleDevice* is4;
	VVKModuleDevice* vvk;
	bool running;
signals:
	void toProtocol(QString msg);
	void toLog(QString msg);
	void resistChanged(double Rp, double Rm, double et_p, double et_m);
	void resistMeasureErr();
};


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
#ifndef TEST_ENV
	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{3158DF8D-954E-407f-A6AB-AE135F387102}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{2FDB417B-BADF-444c-8713-4F502930EC26}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{4AC78242-0F31-4b0b-B3CE-6646B88590D0}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)
	Q_PROPERTY(double AI_U_MINUS READ getAI_U_minus)
	Q_PROPERTY(double AI_U_PLUS READ getAI_U_plus)
	Q_PROPERTY(double AI_t READ getAI_t)
	Q_PROPERTY(int NORMA_NPK_MOSCH READ getNPK_power)
	Q_PROPERTY(int NORMA_NPK_AI READ getNPK_ai)
	Q_PROPERTY(QVariantList TOKI READ getStartCurrents)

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
public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
		resist_th.stop_thread();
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
	double getAI_U_minus();
	double getAI_U_plus();
	double getAI_t();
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
	bool need_I_ctrl;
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

	void init_pp();

	//функция для контроля стыковки бкупи
	int check_arr(QList<int> arr);
	void initial_state_test();
	
	void ApplyCounterFunction(const QVariantList& counters_names, void (Counter::*func)(), bool check_name = false);
	void ApplyCounterFunction(const QVariantList& counters_names, void (Counter::*func)(const std::string& msg), const std::string& msg, bool check_name = false);
	template<class T>
	QList<std::shared_ptr<T> > FormCountersList(const QVariantList& counters_names, bool check_names = false);

public slots:
	void set_i_ctrl(bool _ctrl)
	{
		need_I_ctrl = _ctrl;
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
	void toLog(const QString& message, ClientMessage::MsgTypes type = ClientMessage::msgOther)
	{
		signalObj->toLog(message, type);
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


	//int SVYAZ_TEST1003();
	//int VKLYUCHIT_TEST1003();
	int VREMYA_TEST1003();
	int SAMOKONTROL_TEST1003();
	int SBROS_TEST1003();
	int PROGRAMMA_TEST1003(int N, QString IMYA);
	int PUSK_TEST1003(int NOMER, int CIKL);
	int STOP_TEST1003();
	int ZAPROS_TEST1003();

	int USTANOVIT_NPK_AI(QVariantList UN1);
	int SNYAT_NPK_AI(QVariantList UN1);

	int NACHAT_KONTROL_AI(int DLIT);
	int KONTROL_AI(QVariantList NOMER1);
	int NACHAT_KONTROL_AI_ADS(int DLIT);
	int KONTROL_AI_ADS(QVariantList NOMER1);
	int KONTROL_AI_LINIYA(QString LINIYA, QVariantList NOMER1);
	int kontrol_ai_local(QVariantList NOMER1, int line = 3/*ОР*/);
	int PRIZNAK_KOM_BKUPI(int NOMER_KOMANDY);
	int KONTROL_STYKOVKI_MCA();
	int KONTROL_STYKOVKI_BKUPI(int ETALON1, int ETALON2);
	int KONTROL_STYKOVKI_PUOP(QVariantList ETALON1);
	int KONTROL_BS_RX120();
	int NACHAT_KONTROL_PODRYVA(double NAPR_NIZH, double NAPR_VERX);
	int KONTROL_PODRYVA(QString IMYA_GRUPPY, QString REZHIM);
	int KONTROL_PIROPATRONOV(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX);
	int KONTROL_PIROPATRONOV_4P(QVariantList PP1, double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX);
	int KONTROL_DOZ_BSDK(double NAPR_VERX, QVariantList& NAPR_VYX, QVariantList& SOPR_VYX);
	int KONTROL_TM_AFS(QVariantList IMYA1_ZNACHENIE1);
	int KONTROL_TM_BAU(QVariantList IMYA1_ZNACHENIE1);
	int SAMOKONTROL_MKPA_PIRO(double SPP_NIZH, double SPP_VERX, int SIZ, int SPPRAZ, QVariantList& SPP_VYX, QVariantList& SIZ_VYX);
	int KONTROL_CHASTOTY(int N, int T, int DOP1, int DOP2, double& IMYA1, double& IMYA2); //FIXME

	/////////////////операторы управления питанием бкупи//////////////////

	int VKLYUCHIT_IBP(double NAPRYAZHENIE, int PRIZNAK_VYKLYUCHENIYA_KP100_30);
	int IZMERENIE_NAPRYAZHENIYA_IBP(double& NAPRYAZHENIE);
	int OTKL_IBP();
	int PODAT_BS_BKUPI(QVariantList SH1);
	int SNYAT_BS_BKUPI(QVariantList SH1);
	int KONTROL_MOSHHNOSTI_BKUPI(int MOSHH1, int MOSHH2);
	int KONTROL_IZOLYACII_BKUPI(int MSI, double& IMYA_PEREM);
	int KONTROL_ZAMYKANIYA_BS();
	int CHTENIE_SOSTOYANIYA_PITANIYA(QVariantList& IMYA);
	int VKL_OPROS_KP100();
	int VYKL_OPROS_KP100();
	

	int PODKLYUCHIT_NAGRUZKI_KU(QString TIP);
	int OTKLYUCHIT_NAG_KU();
	int USTANOVIT_POROG_AI(double L0P, double L1P, double L0M, double L1M);
	/////////////////операторы имитации информации/////////////////
	int PODAT_BS_UKP_LKA05(int KOD); 
	int SNYAT_BS_UKP_LKA05();
	int IZMERIT_SOPR_UT_KSOI();
	int VYDAT_KU_S_MCA_SH(int PSHM, int MSHM, QString VYX);
	int VYDAT_RKU_S_MCA_SH(int RSH, QString VYX);
	int N9010A_SBROS_NASTROEK();
	int N9010A_UST_DIAPAZON_CHASTOT(double NACH_CHASTOTA, QString ED_IZM1, double KONECH_CHASTOTA, QString ED_IZM2);
	int N9010A_UST_POLOSY_CHASTOT(double ZNACHENIE, QString ED_IZM);
	int N9010A_UST_REZHIM_NAKOPL_MAKSIMUMA();
	int N9010A_SNIMOK_EKRANA(QString IMYA_FAJLA);
	int N9010A_UST_ED_IZMER_VERT_SHKALY(QString ED_IZM);
	int N9010A_IZMERIT_UROVEN_SIGNALA(double& UR_SIG);
	int VKL_KONTROL_SOPR_UTECHKI();
	int OTKL_KONTROL_SOPR_UTECHKI();
	int RAZRESH_KONTROL_SOPR_UTECHKI(bool RAZRESH);
	int SOXR_SOPR_UTECHKI_PUOP(double SOPR_MINUS, double SOPR_PLYUS);
	int PARAMETRY_SOPR_UTECHKI(int ETALON, int VREMYA, double SOPR_IZM);

	int OSCIL_AVTOUSTANOVKA();
	int OSCIL_MASHTAB_GORIZONTALNO(int ZNACHENIE, QString ED_IZM);
	int OSCIL_MASHTAB_VERTIKALNO(int KANAL, int ZNACHENIE, QString ED_IZM);
	int OSCIL_UROVEN(int KANAL, int ZNACHENIE, QString ED_IZM);
	int OSCIL_ODINOCHNYJ_ZAPUSK();
	int OSCIL_SOXRANIT_SIGNAL(QString IMYA, int ISTOCHNIK);
	int OSCIL_ZAXVAT_SXS(int TRIGER);
	int OSCIL_SNIMOK_EKRANA(QString IMYA_FAJLA);
	int OSCIL_VYBOR_KANALA(QString SOSTOYANIE, int KANAL);
	int OSCIL_STOP_PUSK(QString SOSTOYANIE);
	int OSCIL_NASTR_PO_UMOLCH();
	int OSCIL_ODINOCHNYJ_ZAPUSK_ZADERZHKA(int ZNACHENIE);
		
	int VKLYUCHIT_STANDART();
	int VYKLYUCHIT_STANDART();
	
	int KONTROL_Rvx_RM_MBK07(double& IMYA_PEREM);
	int KONTROL_Rvyx_KPRD(double& IMYA_PEREM);


	/////////////////операторы для имитации кадра/////////////////
	int ZADAT_IMIT_SP(QVariantList ETALON1);
	int ZADAT_IMIT_SCHBK(int SCHBK);
	int ZADAT_IMIT_SCHBI(QVariantList SCHBI1);
	int ZADAT_IMIT_KVIT(QString IMYA);
	int ZADAT_IMIT_INF_CBK(QVariantList IMYA1);
	int VKLYUCHIT_IMIT_KADR();
	int SOSTOYANIE_IMIT_KADR();
	int OTKLYUCHIT_IMIT_KADR();
	int OCHISTIT_IMIT_KADR();
	int REZHIM_IMIT_KADR(QString REZH);
	int PSP_IMIT_KADR(int PSP);
	int FAJL_IMIT_KADR(QString IMYA);
	int ZAGRUZKA_IMIT_BKOI(QString IMYA, QString REZHIM);
	int ZAPUSK_IMIT_BKOI(double VYX_NAPR, int CIKL);
	int SBROS_IMIT_BKOI();
	int OPROS_IMIT_BKOI(int& SOST);
	int STOP_IMIT_BKOI();

protected:
	enum IMIT_IMF_TYPE	{II_CBK = 0, II_SCHBK = 1, II_KVIT = 2};
	#include "Operatory_dlya_izmereniya_parametrov_impl.hpp"
	#include "Operatory_dlya_vzaimodejstviya_s_TEST1003_impl.hpp"
	#include "Operatory_upravleniya_pitaniem_BKUPI_impl.hpp"
	#include "Operatory_dlya_imitacii_kadra_impl.hpp"

/////////////////////////////////////////////////////////
public slots:
	void getStatus();	
	///Соединение с монитором
	bool connect_to_monitor();
signals:
	void resistMeasureErr();
	void resistChanged(double Rp, double Rm, double et_p, double et_m);
	void imitInfUpdated(QVariantList new_cbk_inf, int inf_type);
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
	void toLogs(QString message, int message_type);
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

	void emitRemoteCall(QString name, QVariantList& args, int& res);

	void keepAlive();
	void NPKError(int code, QString msg);
	void kp100_u(double u);
private:
	QList<int> oks_on_npk;
	QMap<int, int> kontrol_ads_chans;
	QString KU_Mode;
	typedef QMap<QString, QList<int> > PYRO_MAP;
	PYRO_MAP pp_chans;
	PYRO_MAP tm_chans;
	PYRO_MAP bau_chans;
	PYRO_MAP pp_ads_chans;
	///переменная для хранения общего результата тестирования
	bool all_tested;
	QString lit_disc_name;
	typedef QMap<QString, std::shared_ptr<Counter> > COUNTER_MAP;
	typedef std::map<QString/*имя счетчика*/, QString/*имя свойства*/ > NARABOTKI;
	COUNTER_MAP m_counters;
	static NARABOTKI narabs;
	QList<int> make_rek_mid_pyro(int i_1, QList<int>& source);
	boost::shared_ptr<NPK_Power_Thread> npk_power_thread;

	// Оператороподобные методы
	int OTKL_BKUPI(QString SHINA);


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

	time_t  getTimeStamp()
	{
		return time(nullptr);
	};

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
	//QSettings m_config;
	QStringList startupErrors;
	KP100_thread kp100_thread;
	ResistUIKsoi_thread resist_th;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif