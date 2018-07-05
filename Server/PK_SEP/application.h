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
#include "sep.h"

#include "SignalClass.h"
#include "kpa_mch_settings.h"


void QVariantListToQVariantHash(const QVariantList& m_list, QVariantHash* m_map);
void QVariantListToQVariantMap(const QVariantList& m_list,  QMap<int, QVariantList>* m_map);
void QVariantListToQVariantIntMap(const QVariantList& m_list, QMap<int, int>* m_map);
void QVariantListToQMapStringToInt(const QVariantList& m_list, QMap<QString, int>* m_map);
void QVariantListToQUIntList(const QVariantList& v_list, QList<quint16>* uint_list);

/**
 *	\brief Основной объект сервера, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой МКПА
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 */
class MApplication : public QObject
{
    Q_OBJECT

	enum SRV_CON_RES { CON_CANCEL = 0, CON_SUCCESS = 1, CON_NEXT = 2 };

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

	// Стойки ПК-СЭП
	Sep sep_;

	QThread ksusrack_thread_;

	// Монитор
	std::shared_ptr<RPC_monitor_SLOT_Object> mon;

	// Создание настроек 
	QMap<QString, QVariant> makeSettingsList();

	// Загрузка настроек из файла
	void loadSettings();

	// Проверка подключения стойки ПК-СЭП
	int checkKsusRackConnection(const KsusRack &rack);

	// Функция обработки показаний температурных датчиков ША1140
	double processTemperatureData(quint16 data);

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

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif