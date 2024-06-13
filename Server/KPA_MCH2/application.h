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
#include "Tcp_Server.h"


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

//enum ERROR_CODES
//{
//	SUCCESS = 0,
//	OTHER_ERROR,
//	NOT_IMPLEMENTED,
//	LOGIC_ERROR,
//	ARGUMENT_ERROR,
//	DRIVER_ERROR,
//};

#include <windows.h>
#include "ikns.h"
#include "pkmt.h"
#include "mtools.h"
#include "SignalClass.h"
#include "kpa_mch_settings.h"

void QVariantListToQVariantHash(const QVariantList& m_list, QVariantHash* m_map);
void QVariantListToQVariantMap(const QVariantList& m_list, QMap<int, QVariantList>* m_map);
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
public:
	MApplication(QObject *parent = 0);


	/**
	*	\brief Запрос подтверждения у клиента
	*
	*	При отрицательном ответе выводится сообщение "прервано по запросу оператора"
	*	\param message - Содержание запроса
	*/
	bool ask_user(QString message);
	void toProtocols_send(QString message)
	{
		emit toProtocols(message);
	}
private:
	/*!
	* \brief Получение условного номера команды по ее имени
	* \param com_name - имя команды
	*/
	int get_num_by_name(QString com_name);

	///Объект для передачи сигналов всем подключенным клиентам
	SignalClass *signalObj;
	bool is_working;
	//Список адресов подключенных клиентов
	static QStringList client_addresses;

	// Настройки
	KpaMchSettings server_settings_;

	// Стойки КПА-МЧ
	Pkmt pkmt_;
	Ikns ikns_;

	// Поток ksusrack
	QThread ksusrack_thread_;

	// Монитор
	std::shared_ptr<RPC_monitor_SLOT_Object> mon;
	// Создание настроек 
	QMap<QString, QVariant> makeSettingsList();

	// Загрузка настроек из файла
	void loadSettings();

	// Вывод сообщений стойки КПА-МЧ
	void showKsusRackMessages(KsusRack &rack);

	// Проверка подключеня стойки КПА-МЧ
	int checkKsusRackConnection(const KsusRack &rack);

	// Таблица частот БРТК
	QMap<QString, int> freq_table_;

	// Список единиц измерения для анализаторов спектра
	QMap<QString, QString> unit_list_;

	// Проверка аргументов для операторов ОСБ ПК-МТ
	int checkOsbArg(QVariantList arg);

	// Проверка аргументов для операторов проверки частотной линейки ПК-МТ
	int checkFreqArg(int nomer_imss, int nomer_lin);

	//карта для подключенных приборов (анализаторы спектра и т.п.)
	QMap<QString, MTOOLS *> instruments_map_;
	//добавление нового инструмента в карту
	int addInstrument(QString name, QString ip, int port);
	//отключение и удаление инструмента из карты
	int removeInstrument(QString name);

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

	//Соединение с монитором
	bool connect_to_monitor();

	void proceedPI8data(QByteArray data)
	{
		TCP_Serv().sendToClient(data);
		emit newPI8datas(data);
	}

public slots:
	//новые_операторы_ПК-МТ
	int PODKLYUCHIT_PK_MT();
	int OTKLYUCHIT_PK_MT();
	int USTANOVIT_REZHIMY_IMSS_PR(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1);
	int USTANOVIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1_KLYUCH_SHPS1);
	int USTANOVIT_REZHIMY_IMSS_SIMPLEKS(QVariantList NOMER_IMSS1_NOMER_LIN1_KLYUCH1_POLOSA_PPRCH1);
	//int PROVERIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1, int VREMYA_OZHIDANIYA);
	//int ZAGRUZIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_STRUKTURA_SHPS1, int VREMYA_OZHIDANIYA);
	int OTKLYUCHIT_IMSS(QVariantList NOMER_IMSS1);
	int OTKLYUCHIT_PEVM_PK_MT();
	int USTANOVIT_REZHIM_KONTROLYA_IMSS(QVariantList NOMER_IMSS1);
	int ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1);
	int ZAPUSTIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1_ADRES_X1_ADRES_Y1_ADRES_Z1_KANALY1);
	int OSTANOVIT_KOMPLEKSNUYU_PROVERKU(QVariantList NOMER_IMSS1);
	//int POLUCHIT_REZULTATY_KOMPLEKSNOJ_PROVERKI(QVariantList& IMYA_MASSIVA, int VREMYA_OZHIDANIYA);
	int POLUCHIT_SOST_PK_MT(QVariantList& IMYA_MASSIVA);
	int USTANOVIT_DLINU_TESTA(QVariantList NOMER_IMSS1_DLINA_TESTA1);
	int USTANOVIT_TIP_IDCK(QVariantList NOMER_IDCK1_TIP_POSLEDOVATELNOSTI1);
	int USTANOVIT_ZATUXANIE_VYX_IMSS(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
	int USTANOVIT_ZATUXANIE_VYX_BPR(QVariantList NOMER_IMSS1_VELICHINA_ZATUXANIYA1);
	int VKLYUCHIT_OPORNYJ_SIGNAL_BPCH_PRD(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
	int VKLYUCHIT_OPORNYJ_SIGNAL_BPR(QVariantList NOMER_IMSS1_SOSTOYANIE_OPORNOGO_SIGNALA1);
	int POLUCHIT_DANNYE_PI8(QString IMYA_FAJLA, QString REZHIM_ZAPISI, int PERIODICHNOST_OPROSA);
	int OSTANOVIT_PRIYOM_DANNYX_PI8();
	int SBROSIT_BUFER_DANNYX_PI8();
	int USTANOVIT_CHASTOTU_BPR(int CHASTOTA_BPR);
	//int PROVERIT_DANNYE_PI8(QString DANNYE_PI8, QString ISXODNYE_DANNYE);


	//Операторы_управления_ИКНС
	int PODKLYUCHIT_IKNS();
	int OTKLYUCHIT_IKNS();
	int NACHAT_RABOTU_IKNS();
	int ZAVERSHIT_RABOTU_IKNS();
	int ZAGRUZIT_SCENARIJ_IKNS(int NOMER_SCENARIYA);
	int NACHAT_SEANS_IKNS();
	int ZAVERSHIT_SEANS_IKNS();
	int KONTROL_VYP_SCENARIYA_IKNS(int VREMYA_OZHIDANIYA);
	int VYPOLNIT_SCENARIJ_IKNS(int NOMER_SCENARIYA, int VREMYA_OZHIDANIYA);
	int PEREDAT_MASSIV_MDI(QVariantList SD1);
	int PEREDAT_MASSIV_MKI(QVariantList SD1);
	int PEREDAT_IOK_BALOI(QVariantList SD1);
	int KONTROL_BALOI_ZAVERSHEN(QString REZULTAT);
	int PEREDAT_MASSIV_KPI(QVariantList SD1);

	//Операторы_управления_КИП
	int PODKLYUCHIT_PRIBOR(QString IMYA_PRIBORA);
	int OTKLYUCHIT_PRIBOR(QString IMYA_PRIBORA);
	int DOBAVIT_PRIBOR(QString IMYA_PRIBORA, QString SETEVOJ_ADRES, int PORT);
	int UDALIT_PRIBOR(QString IMYA_PRIBORA);
	int ZAGRUZIT_KOMANDU(QString IMYA_PRIBORA, QString KOMANDA, int VREMYA_OZHIDANIYA);
	int POLUCHIT_SOOBSHHENIE(QString IMYA_PRIBORA, QVariantList& IMYA_STROKI);
	int USTANOVIT_MARKER(QString IMYA_PRIBORA, int NOMER_MARKERA, double SMESHHENIE_CHASTOTY, int CENTRALNAYA_CHASTOTA);
	//int IZMERIT_MOSHHNOST(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int POLOSA, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM);
	//int IZMERIT_UROVEN(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM);

private:
	//#include "Operatory_upravleniya_MCH_PK_MT_impl.hpp"
	//#include "Operatory_upravleniya_MCH_IKNS_impl.hpp"
	//#include "Operatory_upravleniya_KIP_impl.hpp"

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
		//exception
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

		void emitRemoteCall(QString name, QVariantList& args, int& res);

		void keepAlive();

		void newPI8datas(QVariant new_data);
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif