/**
*\file Application.h
* Главный файл
*/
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
#include "BKOIReceiver.h"
#include "Counters.hpp"
#include "cyclogram_vch.h"
#include "FrameKIAThread.h"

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
#include "MBASEModule.h"
#include "OMNIBUSModule.h"
#include "OMNIBUSModuleBU.h"
#include "STUFFModule.h"
#include "BKOIReceiver.h"
#include "MonitorThread.h"

#include "Settings.h"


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
	///Свойство MKO_buf содержит текущий буфер МКО
	Q_PROPERTY(QVariantList MKO_buf READ QueryMKOBuf)
	///Свойство OS содержит ответное слово последнего обмена по МКО
	Q_PROPERTY(int prop_OS READ get_OS)
	///Свойство EXCHANGE_FLAG содержит признак достоверности последнего обмена по МКО
	Q_PROPERTY(bool prop_EXCHANGE_FLAG READ get_exchange_flag)
	enum SRV_CON_RES {CON_CANCEL = 0, CON_SUCCESS = 1, CON_NEXT = 2};
#endif //TEST_ENV

//-------------------------------------------------------------
	
public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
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
	/**
	*  \brief Очистка списка модулей
	*
	*
	*/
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
	enum FrameSource {MKI = 0, MKPRM = 1, MKPRM_TH = 2};
	static HMODULE MCA_LIB;
	static int maxFrames(const QString& mode);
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

	int latest_bv;
	QFile frame_log_file;
	static QString settings_fname;
	
	BKOIReceiver bkoi_receiver;
	int frmcount;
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
	/**
	*  \brief Установка пути
	*
	*
	*/
	void setDefaultPath(const QString& path);
	/**
	*  \brief Остановка работы
	*
	*
	*/
	void stopWorking()
	{
		is_working = false;
	}
	/**
	*  \brief Проверка работы
	*
	*
	*/
	bool is_alive()
	{
		return true;
	}
	/**
	*  \brief Поддержание работы клиента
	*
	*
	*/
	void keepClientAlive(int& _code);
	/**
	 *	\brief Получение временной метки
	 *
	 *	Получение текущего времени в строковом формате
	 */
	QString time_stamp();
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(const QString& message)
	{
		qDebug() << message;
		std::cout << message.toStdString().c_str() << std::endl;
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
	/**
	*  \brief Переконфигурация модулей
	*
	*
	*/
	void ReconfigModules(QVariantList modules);

	/**
	 *	\brief Интерфейсная функция, осуществляющая тестирование всех утсройств всех модулей
	 *	\see #FireTestEvent
	 */
	void TestAllModules();


public slots:



	int USTANOVIT_OBMEN_MKO(int NOMER);
	int USTANOVIT_LINIYA_MKO(QString LINIYA);
	int USTANOVIT_ISKAZHENIYA_MKO(QString IMYA, int ZNACH, int CHISLO, int POZ, int BIT);
	int SNYAT_ISKAZHENIYA_MKO();
	int ZAPIS_AB_NEP(int A, int P_A, QVariantList SD1);
	int CHTENIE_AB_NEP(int A, int P_A, int CHSD);
	int VYDAT_OU_NEP(QString IMYA, int A);
	int ZADAT_NAPRYAZHENIE(int NAPR, int KANAL);
	int ZAPIS_AB_NEP_FAJL(int A, int P_A, QString IMYA_FAILA, int ZAD);
	int PEREZAGRUZIT_MONITOR();
	int UST_VYX_MFSK24E(QVariantList MASKA, QVariantList NOV_ZNACH);
	int IMP_KOM_MFSK24E(QVariantList MASKA, double T);

	int KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS);
	int KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS);
	int PREOBRAZ_KADR_V_KU10_BKOI(QString IMYA_VX_DIR, QString IMYA_VYX_DIR);
	int POBIT_SRAVN_KADR_BKOI(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N);
	int KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1);
	int SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM);
	int POBIT_SRAVN_FAJLY_BKOI(QString IMYA_FAJLA1, QString IMYA_FAJLA2, int NOMER, int CHBN);
	int KONTROL_SP_TEST_BKOI(QString IMYA_DIR, QString REZHIM, int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT);
	int KONTROL_SP_TEST_BKOI_FAJL(QString IMYA_DIR, QString REZHIM, int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT);
	int KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON);

	int REZHIM_PRIYOM_BKOI(QString REZHIM);
	int ZAPUSK_PRIYOM_BKOI(QString REZHIM, int KADROV);
	int VYGRUZKA_PRIYOM_BKOI(QString IMYA);

	int RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS);
	int RCVS_STOP_PRIYOM_CVS();
	int RCVS_OPROS(int& REZ);
	int VKLYUCHIT_NI_RTRCVS();
	int VYKLYUCHIT_NI_RTRCVS();
	int ISPOLZOVAT_BI_RTRCVS(QString FZU1, QString FZU2, QString FZU3, QString FZU4);
	int VKLYUCHIT_REG_RTRCVS(QString SHPK_OSN, QString SHPK_REZ, QString UPK_OSN, QString UPK_REZ);
	int ISTOCHNIK_RTRCVS(QString REAL_IMIT, QString RPR_RFS_IMIT);
	int DOSTAVKA_RTRCVS(QString DOSTAVKA);

private:
//#include "Operatory_analiza_prinyatoj_iz_USU_kadrovoj_informacii_impl.hpp"
//#include "Operatory_priyoma_iz_USU_kadrovoj_informacii_impl.hpp"
//#include "Operatory_sverki_i_zagruzki_dannyx_programmirovaniya_PLIS_USU_impl.hpp"
//#include "Operatory_upravleniya_MFSK_24E_impl.hpp"
//#include "Operatory_organizacii_obmena_po_MKO_impl.hpp"
/////////////////////////////////////////////////////////
public slots:
/////////////////////////////////////////////////////////

	void getStatus();	
	///Соединение с монитором
	bool connect_to_monitor();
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
private:

	FrameKIAThread kia_fr_thread;

	///переменная для хранения общего результата тестирования
	bool all_tested;

	
	///Список модулей
	MODULE_LIST lst_modules;
	//Command_Table command_table;
	QVariantList data_from_abonent;
	///Адрес МКПА на шине МКО по умолчанию
	static const int default_address = 1;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;

	time_t  getTimeStamp()
	{
		return time(nullptr);
	};

	FrameSource frame_source;
	SettingsManager m_config;
	bool is_working;
	QStringList startupErrors;
	//QSettings m_config;

	QString ustr_kpi;
	QVariantList frames_data_for_mode;
	bool checkFrameData(int type);
	Monitor_Thread* mon_thread;
	bool modules_ready;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif