#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0)
#include <bitset>
#include <map>
#include <winsock2.h>
//#define _WINSOCKAPI_ 
#include <boost/shared_ptr.hpp>
#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>
#include <boost/unordered_map.hpp>
#include <boost/tuple/tuple.hpp>
#include <QTimer>
#include <QTime>
#pragma warning (pop)

#include "Counters.hpp"
#include "FrameReadThread.h"
#include "FrameKIAThread.h"
#include "../Srv1/comapp1_rpc.h"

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
#include "MBKUPIModule.h"
#include "MKPRMModule.h"
#include "MKIModule.h"

#include "BU_ArrayIDs.h"
#include <cyclogram_vch.h>
#include "Settings.h"
#include <iostream>
//#include "TmDbWriter.h"

//#include <windows.h>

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
	enum SRV_CON_RES { CON_CANCEL = 0, CON_SUCCESS = 1, CON_NEXT = 2 };
	///Тип списка подключенных модулей
	typedef boost::unordered_map<std::string, HWModule*> MODULE_LIST;
#ifndef TEST_ENV
	///Свойство Modules содержит список подключенных модулей
	Q_PROPERTY(QVariantList Modules READ QueryTestList)
	///Свойство RECEIVE_MKI_FRAMES_COUNT содержит текущее количество принятых кадров c МКИ
	Q_PROPERTY(int prop_RECEIVE_MKI_FRAMES_COUNT READ get_receive_frames_count)

	Q_PROPERTY(int CHBN READ get_CHBN)

#endif //TEST_ENV

public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
		frame_log_file.close();
		//CloseHandle(TPOErrorEvent);
	}

	/**
	 *	\brief Получение списка подключенных модулей
	 *
	 *	Формат списка: QVariantList<QVariantList<QString(имя модуля),QVariant(QStringList(Список подключенных устройств))>>
	 */
	QVariantList QueryTestList();
	void toProtocols_send(QString message)
	{
		emit toProtocols(message);
	}
	int get_receive_frames_count();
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
	static int maxFrames(const QString& mode);
	static int decode_bv_to_tick(const QString& bv);
private:
	QMutex vch_mtx;
	void prependDirToFileNames(QStringList& in_files, const QString& dirname);
	void setFileContents(const QString& fname, const QByteArray& data);

	QVariantList getOKKData(const QVariantList& NOMER1);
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

	//int decode_utc(const QString& utc);

	static const int BV_MAX = 0x7FFF;
	static int get_bv_seconds(const QString& bv);
	double get_bv_seconds_double(const QString& bv);
	static QString logFilePath();
	// НЕ операторы!
	bool KONTROL_MASSIVA(const QVariantList& refValues, const QVariantList& data,
		const QString& arrName = "");
	bool KONTROL_MASSIVA_ZNACH(const QString& BV, const QVariantList& refValues,
		const BU_Data::DataArrayId arrId);
	QVariantList GetValues(QString BV, QString M, bool isMBK04, bool makeFormatted);
	BKOIInfDescriptor* get_current_bkoi_desc();
	ProcessFrameInf* get_current_processframeinf();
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
	void toLog(const QString& message/*, ClientMessage::MsgTypes type = ClientMessage::msgOther*/)
	{
		qDebug() << message;
		signalObj->toLog(message/*, type*/);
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
	//////////////////////////////////////////////////////////////////////////

	int RCVS_NACHAT_PRIYOM_CVS(QString PUT, int CHIS_CVS);
	int RCVS_STOP_PRIYOM_CVS();
	int RCVS_OPROS(int& REZ);
	// Контроль массивов

	int CHTENIE_MASSIVA_MKO(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_MKO_SD(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_VCH_SD(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_UFK(QString BV, QString M, QVariantList& vals);
	int CHTENIE_MASSIVA_UFK_SD(QString BV, QString M, QVariantList& vals);

	int KONTROL_MASSIVA_MKO(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int KONTROL_MASSIVA_MKO_ZNACH(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int KONTROL_MASSIVA_UFK(QString BV, QString M, QVariantList NOM1_ZNACH1);
	int SRAVNIT_MASSIV_MKO_UFK(QString BV, QString M, QVariantList NOM1_ZNACH1);

	int KONTROL_UKP_VREMYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_UPR_INF(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_NAVIGACIYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_ORIENTACIYA(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_KORREKCII(QString BV, QVariantList NOM1_ZNACH1);

	int KONTROL_ASN_NAVIGACIYA(QString BV, QVariantList NOM1_ZNACH1);

	int KONTROL_UKP_TM(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_SM(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_IM(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_MIRPK(QString BV, QVariantList NOM1_ZNACH1);
	int KONTROL_UKP_TMCI(QString BV, QVariantList NOM1_ZNACH1);

	///////////////////// Операторы контроля кадровой информации
	int PRINYAT_KADR_BRTK(int N);
	int REZHIM_KONTR_KADRA(QString REZHIM);
	int PRINYAT_VCH(int N);
	int KONTROL_SP(int N, int CHBN, QVariantList ETALON1);
	int KONTROL_SCHBI(int N, QVariantList ETALON1);
	int CHTENIE_SCHBI(QVariantList& SCHBI, int N);
	int KONTROL_SCHBK(int N);
	int CHT_SCHBK(QVariantList& SCHBK, int N);
	int KONTROL_KADR_KVIT(int N);
	int KONTROL_INF_CBK(int N, int M, int CHBN);
	int KONTROL_DTK(int N);
	int KONTROL_KFK(int N, int M);
	int KONTROL_SHI(int N, int NOMER);
	int KONTROL_INFORMACII_BRTK(int TAKT1, int TAKT2, int TAKT3, int DANNYE);
	int POKAZAT_KADR(int N, int ST, int B);
	int NACHAT_PRIEM_VCH(int N, QString IMYA_PAPKI);
	int STOP_PRIEM_VCH();
	int POLUCHIT_STROKI_KADRA(int NOMER_KADRA, int I, int J, QVariantList& DANNYE);
	int VYDAT_PARAM_MKPRM(QString REZHIM, int NOMER, QVariant& IMYA_PARAM);
	int CHTENIE_FAJLOV_KADRA(QString REZHIM, QString PUT, int IMIT_PRIEMA);
	int STOP_CHTENIE_FAJLOV_KADRA();
	int KONTROL_SP_TEST(int KADR_NACH, int KADR_KON, int STR_NACH, int STR_KON, int CHBN, QVariantList ETALON1, int TAKT);
	int KONTROL_SP_TEST_FAJL(int KADR_NACH, int KADR_KON, int STR_NACH, int STR_KON, int CHBN, QString IMYA_FAJLA, int TAKT);
	int STOP_PRIEM_MKPRM();
	int MASSIV_PRINYATYX_BV(QVariantList& ZNACHENIYA);
	int TEK_REZHIM_PRIEMA_INF(QString& REZHIM);
	int KONTROL_STR_GAS(QString IMYA_DIR, QString ETALON);
	int KONTROL_SI_BAO(QString IMYA_DIR, QString ET_SHPK, QString ET_UPK, double MO_POGRESH, double SKO_POGRESH, QString IMYA_FAJLA_GAS);
	int KONTROL_SI_SPO_BO(QString IMYA_DIR, QVariantList ETALON1);
	int KONTROL_R1(QString IMYA_DIR, QString REZHIM, int POROG_KANALA, int START_KADR, int KOLICHESTVO_KADROV);
	int KONTROL_BAO_DEFEKT(QString IMYA_DIR, QVariantList D_SHPK1, QVariantList D_UPK1, int STOLB, int STR, int AMP, QString IMYA_FAJLA_GAS);
	int PREOBRAZ_KADR_V_KU10(QString IMYA_VX_DIR, QString IMYA_VYX_DIR);
	int POBIT_SRAVN_KADR(QString IMYA_KADRA, QString ETALON_SHPK, QString ETALON_UPK, int N, int PK, int PK_ET);

	int RASCHET_MASKA_DEFEKTY_BAO(QString IMYA_DIR, QString REZIM, QString GAS, double N_SIGMA, int KONTUR_STOLBEC, int KONTUR_STROKA, int PERCENTILE);
	int OBRABOTKA_SI_BAO(QString IMYA_DIR, QString GAS, QString REZIM, int AMIN, int AMAX, int PERCENTILE);
	int SRAVNIT_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MO, double SKO, int NESRAV_MERTV, int NESRAV_MO, int NESRAV_SKO);

	int VYVESTI_VCH(QString SOOBSHHENIE);
	int KONTROL_INF_KADRA(int KADR_NACH, int KADR_KON, QVariantList TIP_INF1, QVariantList ETALON1, int CHBN);
	int SRAVN_SI_BKOI(QString FAJL_ETALON, QString PUT_K_KADRAM);
	int PREOBRAZ_KIA_BAO_V_KU10(QString IMYA_VX_FAIL, QString REZHIM, QString IMYA_VYX_DIR);



	int POSTR_SPEKTR_SI_BAO(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS);
	int SRAVN_SPEKTR_SI_BAO(QString IMYA_DIR1, QString IMYA_DIR2, QString REZHIM, double MIN_CHAST, double MAX_CHAST, double OTL);
	int POSTR_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR, QString REZHIM, QString IMYA_FAJLA_GAS, int N_STR, int N_OTS, int N_KADR_SERIYA);
	int SRAVN_SPEKTR_SI_BAO_ETALON(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA);
	int SRAVN_SPEKTR_SI_BAO_ETALON2(QString IMYA_DIR_ETALON, QString IMYA_DIR_EKSPERIMENT, QString REZHIM, double MIN_CHAST, double MAKS_CHAST, double N_SIGMA);

	int KONTROL_MCHI(QString BV, QString REZHIM, QVariantList NOM_PAR1_ZNACH1);
	int KONTROL_MASSIVA_VCH(QString BV_NACH, QString BV_KON, QString IMYA_MASSIVA, QVariantList NOM1_ZNACH1, int& TIP_OSHIBKI);
	int KONTROL_MASSIVA_UFK_VCH(QString IMYA_MASSIVA, QString BV, QVariantList NOM1_ZNACH1);
	int PODKLYUCHIT_MKI();
	int OTKLYUCHIT_MKI();
	int UST_REZH_KADR_MKI(QString REZHIM);
	int SNYAT_REZH_KADR_MKI();
	int NACHAT_PRIEM_MKPRM(int N, QString IMYA_PAPKI);
	int SOBYTIYA_KB_VCH(QString BV, QString VID);
	int ZAPROS_PRINYATYX_MD_CBK(QString TBV_NACH, QString TBV_KON);
	
	int CIKLOGRAMMA_VCH_KONTROL(QString IMYA, QString SHAGI);
	int CIKLOGRAMMA_VCH_STOP();
	int CIKLOGRAMMA_VCH_OPROS();
	int CIKLOGRAMMA_VCH_SHAGI_OPROS(QString SHAGI);
	int CIKLOGRAMMA_VCH_BLOK_OPROS(QString BLOK);
private:
	ReadFramesThread rf_th;
	FrameKIAThread kia_fr_thread;
	QList<CtrlVchClass*> ctrl_vch_list;
	enum IMIT_IMF_TYPE	{II_CBK = 0, II_SCHBK = 1, II_KVIT = 2};
	//#include "Operatory_kontrolya_kadrovoj_informacii_impl.hpp"
	//#include "Operatory_kontrolya_i_chteniya_massivov_informacii_impl.hpp"
	//#include "Operatory_imitacii_informacii_impl.hpp"
/////////////////////////////////////////////////////////
public slots:
	void setDefaultPath(const QString& path);
	void stopSendFrameInf();
	void kpiSended();
	void fullKontrolInf(FrameInf* ind, bool sync_frame);
	///Соединение с монитором
	bool connect_to_monitor();
	void infToFile(QString str, bool with_time_mark = true);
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
	void imitInfUpdate(QVariantList new_inf, int type);
	int get_CHBN();
signals:
	void toFrameLog(QString str);
		/**
	 *	\brief Cигнал, запрашивающий метку времени
	 */
	void timeStamp(QString& tim_str);
	/**
	 *	\brief Асинхронный сигнал, информирующий клиента об окончании обмена по МКО
	 */
	void dataFromFrame(QVariantList frame_data);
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
	/**
	 *	\brief Асинхронный сигнал, , передающий клиенту запрос на переподключение к сервису (монитор МКО)
	 *	\param return_code - результат запроса; передается по ссылке
	 *	\param service_name - имя сервиса
	 */
	void emitAskReconnect(QString service_name, int& return_code);

	void emitRemoteCall(QString name, QVariantList& args, int& res);

	void keepAlive();
private:
	SrvData* srv1_connection;
	// МО, СКО, шаг по частоте
	std::tuple<double, double, double> ProcessSingleFFTs(double ref_resolution, QString et_path, const PictStruct* pict_data, double freq_min, double freq_max);
	int setParamsAndCheckData(QString& cur_mode, QList<int>& par_rez, int& N);
	void checkFramesCount(const QString& cur_mode, int& receive, int& N);
	void clearVchList();

	void checkFrameReceive();
	QString getPathForQ10Files(const QString& path);
	//frames_params: 0- количество отсчетов в строке ШПК, 1 - размер ШПК, 2- количество отсчетов в строке УПК, 3 - размер УПК
	int PREOBRAZ_KADR_V_KU10_With_Max_Limit(QString& IMYA_VX_DIR, 
											QString&  IMYA_VYX_DIR, 
											int max = -1);
	//frames_params: 0- количество отсчетов в строке ШПК, 1 - размер ШПК, 2- количество отсчетов в строке УПК, 3 - размер УПК
	bool convertFrameToQ10(	const QByteArray& ba, const QString& fname, 
							const QString& out_path);
	void frameDataForSync(const FrameInf& fi);
	bool compare_MKO_UFK(const QVariantList& mkoData, const QVariantList& ufkData);
	bool compare_UFK_VCH(const QVariantList& mkoData_full, const QMap<WORD, WORD>& vchData, \
									const ProcessFrameInf& pfi, int arrID);
	void GetVideoFromFile(QString fname, QLinkedList<VideoCadrInfo*>& vect);
	QStringList getMatchingFilenames(const QString& in_dir, const QString& name_mask);
	QByteArray getEffectiveMaskForFrames(const QString& in_frame_dir, const QString& gas, const PictStruct* pict_data);

	/*typedef QMap<QString, std::shared_ptr<Counter> > COUNTER_MAP;
	COUNTER_MAP m_counters;*/
	

	///переменная для хранения общего результата тестирования
	bool all_tested;
	///Список модулей
	MODULE_LIST lst_modules;
	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;
	FrameSource frame_source;
	SettingsManager m_config;
	QVariantList imit_inf_cbk;
	QVariantList imit_inf_schbk;
	unsigned int imit_kvit_word;
	bool is_working;
	QVariantList startCurrents;
	QStringList startupErrors;
	int latest_bv;
	QDateTime latest_UTC;
	QFile frame_log_file;
	static QString settings_fname;
	bool modules_ready;
	QMutex frame_log_mutex;
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif