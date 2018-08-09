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
#include <QTextCodec>
#include <QTimer>
#include <QTime>
#include <QFile>
#pragma warning (pop)

#include "Counters.hpp"

/*#if (_MSC_VER == 1600) // Studio 2010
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
#endif*/
/*
enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOT_IMPLEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR,
};
*/
#include <windows.h>
#include "pksep.h"
#include "ibkupi.h"
#include "icbk.h"

#include "SignalClass.h"
#include "kpa_mch_settings.h"


void QVariantListToQVariantHash(const QVariantList& m_list, QVariantHash* m_map);
void QVariantListToQVariantMap(const QVariantList& m_list,  QMap<int, QVariantList>* m_map);
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map);
void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map);
void QVariantListToQUIntList(const QVariantList& v_list, QList<quint16>* uint_list);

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

	///Свойство MKO_buf содержит текущий буфер МКО
	Q_PROPERTY(QVariantList MKO_buf READ QueryMKOBuf)
	///Свойство OS содержит ответное слово последнего обмена по МКО
	Q_PROPERTY(int prop_OS READ get_OS)
	//Q_PROPERTY(int IBEP_P READ get_OS)
	
	Q_PROPERTY(int SEP_P READ get_SEP_P)
	Q_PROPERTY(int SEP_I READ get_SEP_I)
	Q_PROPERTY(int SEP_U READ get_SEP_U)

public:
	MApplication(QObject *parent = 0);

	/**
	 *	\brief Запрос подтверждения у клиента
	 *
	 *	При отрицательном ответе выводится сообщение "прервано по запросу оператора"
	 *	\param message - Содержание запроса
	 */
	bool ask_user(QString message);

	/**
	 *	\brief Получение текущего буфера МКО
	 *
	 */
	QVariantList QueryMKOBuf();

	///Получение ответного слова последнего обмена по МКО
	int get_OS();

	// Сделано для оператора КОНТРОЛЬ_ОК
	int CHTENIE_AB(int A, int P_A, int CHSD)
	{
		return CHTENIE_AB_TPO(A, P_A, CHSD);
	}
	// Для возвращения данных ПК-СЭП в переменные скрипта
	float get_SEP_P();
	float get_SEP_U();
	float get_SEP_I();
	
private:
	QVariantList MApplication::getOKKData(const QVariantList& NOMER1);
	int MApplication::KONTROL(const QVariantList& NOM1_ZNACH1, int  (MApplication::*Former)  (const QVariantList&, QVariantList*, QVariantList*), 
														   int  (MApplication::*Executer)(QVariantList&, QVariantList),
														   int (*Comp)(const QVariantList&, const QVariantList&));

	int MApplication::FormKeyVal(const QVariantList& src, QVariantList* K, QVariantList* V);
	/*!
	* \brief Получение условного номера команды по ее имени
	* \param com_name - имя команды
	*/
	int get_num_by_name(QString com_name);

	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;
	bool is_working;
	///Список адресов подключенных клиентов
	static QStringList client_addresses;

	void ApplyCounterFunction(const QVariantList& counters_names, void (Counter::*func)(), bool check_name = false);
	void ApplyCounterFunction(const QVariantList& counters_names, void (Counter::*func)(const std::string& msg), const std::string& msg, bool check_name = false);
	template<class T>
	QList<std::shared_ptr<T> > FormCountersList(const QVariantList& counters_names, bool check_names = false);

	typedef QMap<QString, std::shared_ptr<Counter> > COUNTER_MAP;
	typedef std::map<QString/*имя счетчика*/, QString/*имя свойства*/ > NARABOTKI;
	COUNTER_MAP m_counters;
	static NARABOTKI narabs;

	// Настройки
	KpaMchSettings server_settings_;

	// Стойки КПА-МЧ
	Pksep pksep_;
	Ibkupi ibkupi_;
	Icbk icbk_;

	QThread ksusrack_thread_;

	// Монитор
	std::shared_ptr<RPC_monitor_SLOT_Object> mon;

	// Создание настроек 
	QMap<QString, QVariant> makeSettingsList();

	// Загрузка настроек из файла
	void loadSettings();

	// Проверка подключения стойки КПА-МЧ
	int checkKsusRackConnection(const KsusRack &rack);

	// Функция обработки показаний температурных датчиков ША1140
	double processTemperatureData(quint16 data);

	//Функция проверки аргументов оператора Начать_Передачу_ПИ8
	int checkPI8Arg(quint8 arg1, QVariantList arg2);

	int sendIbkupiCommand(QString name, QVariantList arg);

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
		QString tmp;
		emit timeStamp(tmp);
		return tmp.append(" ");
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

	//Соединение с монитором
	bool connect_to_monitor();
	
public slots:
	// Операторы управления ПК-СЭП
	int PODKLYUCHIT_PK_SEP();
	int OTKLYUCHIT_PK_SEP();
	int PODAT_PIT_SHA1140();
	int SNYAT_PIT_SHA1140();
	int IZMENIT_PARAMETRY_IP(double NAPRYAZHENIE, int TOK, QString ZASHHITA_PO_TOKU, int PERENAPRYAZHENIE);
	int CHTENIE_PARAMETROV_PK_SEP(QVariantList& IMYA_MASSIVA);

	// Операторы управления ИБКУПИ
	int PODKLYUCHIT_IBKUPI();
	int OTKLYUCHIT_IBKUPI();
	int PRIVESTI_IBKUPI_V_ISX();
	int PODKLYUCHIT_MKO_IBKUPI();
	int OTKLYUCHIT_MKO_IBKUPI();
	int USTANOVIT_LINIYA_MKO(QString LINIYA);
	int ZAPIS_AB_TPO(int A, int P_A, QVariantList SD1);
	int CHTENIE_AB_TPO(int A, int P_A, int CHSD);
	int VYDAT_OU_TPO(QString IMYA, int A);
	int VYDAT_KU_S(QString IMYA, QString VYX);
	int NACHAT_VYDACHU_SEK_METOK(QString KANAL);
	int OSTANOVIT_VYDACHU_SEK_METOK();
	int VYDAT_DIR(QVariantList KS1, QVariantList SD1, int VREMYA_OZHIDANIYA);
	int ZHDAT_SOOBSHHENIE_CBK(int KOD_SOOBSHHENIYA, QString INFO, int PODADRES, int VREMYA_OZHIDANIYA);
	int RAZRESHIT_PRERYV(QVariantList N1);
	
	// Новые операторы ИБКУПИ для ПИ-8
	int ZAGRUZIT_DANNYE_PI8(QString NAZVANIE_FAJLA);
	int NACHAT_PEREDACHU_PI8(QString REZHIM_VYDACHI, QVariantList NOMER_KANALA1_KODY_UPRAVLENIYA1);
	int OSTANOVIT_PEREDACHU_PI8();

	// Операторы контроля телеметрической информации
	int KONTROL_OK(QVariantList NOM1_ZNACH1);
	int KONTROL_OKK(QVariantList NOM1_ZNACH1);
	int CHTENIE_OK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int CHTENIE_OKK(QVariantList& IMYA_MASSIVA, QVariantList NOMER1);
	int KONTROL_TEMP(QVariantList DATCHIK1_MIN1_MAKS1);
	int CHTENIE_TEMP(QVariantList& IMYA_MASSIVA, QVariantList DATCHIK1);

	// Операторы счета времени
	int PUSK_NARABOTKI(QVariantList IMYA1);
	int PUSK(QString IMYA, QString EI);
	int PUSK_TAJMER(QString IMYA, int T, QString EI);
	int OSTANOV(QVariantList IMYA1);
	int OSTANOV_NARABOTKI(QVariantList IMYA1);
	int OZHIDANIE(double T, QString ED);
	int OBNULENIE_SCHETCHIKA(QVariantList IMYA1);
	int CHTENIE_SCHETCHIKA(QString IMYA_SCH, int& IMYA_PER);

	// Для отправки данных СЭП
	void newSEPdata(QString sep_string) { emit changeSPStatus(sep_string); }
	//Для вывода данных в клиент
	//emit changeSPStatus(QString("Напряжение: <font color=\"green\">%1</font>\nСила тока: <font color=\"green\">%2</font>").arg(27.2).arg(4.6));

private:
	//#include "Operatory_upravleniya_PK_SEP_impl.hpp"
	//#include "Operatory_upravleniya_IBKUPI_impl.hpp"
	//#include "Operatory_kontrolya_telemetricheskoj_informacii_impl.hpp"
	//#include "Operatory_scheta_vremeni_impl.hpp"

signals:
	/**
	 *	\brief Cигнал, запрашивающий метку времени
	 */
	void timeStamp(QString& tim_str);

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
	void emitRemoteCall(QString name, QVariantList args, int& res);

	void keepAlive();
	void changeSPStatus(QString state);
	void NPKError(int code, QString msg); //Сигнал для вывода сообщения в клиент о внутренней ошибке сервера
};

// Интерфейс к функциям ИБКУПИ и ИБЦК для работы конечных автоматов
class IcbkInterface : public StateMachineInterface
{
	Q_OBJECT
public:
	IcbkInterface(Ibkupi* ibkupi_ptr, Icbk* icbk_ptr);
	virtual ~IcbkInterface() {};
	// Отправляет команду в ИБКУПИ
	virtual quint16 sendCommand(QString command_name, QVariantList arg, int sender_id, bool chain = false) override;
	// Возвращает СД, полученные в последнем обмене по МКО
	const virtual QList<quint16> getMkoData() override;
	// Возвращает СД, полученные с последним сообщением БАЛОИ
	const virtual QList<quint16> getMessageData() override;
	// Возвращает значение переменной ИЦБК
	virtual quint16 getVariable(QString name, quint16 first_index = 0xFFFF, quint16 second_index = 0xFFFF, quint16 third_index = 0xFFFF) override;
	// Устанавливает значение переменной ИЦБК
	virtual void setVariable(QString name, quint16 value, quint16 first_index = 0xFFFF, quint16 second_index = 0xFFFF, quint16 third_index = 0xFFFF) override;
	// Формирует командное слово МКО
	virtual quint16 makeMkoCommandWord(bool read_mode, quint8 address, quint8 subaddress, quint8 sd_number) override;
	// Формирует сообщение БАЛОИ
	virtual QVariantList makeBaloiMessage(quint16 message_code, quint16 length) override;
	// Пишет в протокол
	virtual void toProtocol(QString message) override;
	// Пишет в журнал
	virtual void toLog(QString message) override;
	// Сброс признаков
	virtual void sbrosPriznakov() override;
	// Формирование СД К-БРТК-А
	virtual quint16 k_brtk_a(bool LPCH) override;
private:
	Ibkupi* ibkupi_;
	Icbk* icbk_;
};


// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif