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

#include <windows.h>
#include "ikns.h"
#include "pkmt.h"
#include "e4440a.h"

#include "SignalClass.h"
#include "Settings.h"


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

	///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{064C00C3-4C62-434D-887D-654DBC3E5E93}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{D732F40E-AFF9-4E88-892C-511E79AC7E0E}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{D5D43485-170B-43B1-AC9A-94A725016C19}")

	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")

	
public:
	MApplication(QObject *parent = 0);


	/**
	 *	\brief Запрос подтверждения у клиента
	 *
	 *	При отрицательном ответе выводится сообщение "прервано по запросу оператора"
	 *	\param message - Содержание запроса
	 */
	bool ask_user(QString message);
	
	
private:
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

	SettingsManager m_config;

	// Стойки КПА-МЧ
	Pkmt pkmt_;
	Ikns ikns_;

	// Анализаторы спектра для МТ и АТ
	E4440A e4440a_m_;
	E4440A e4440a_a_;

	// Вывод сообщений стойки КПА-МЧ
	void showKsusRackMessages(KsusRack &rack);

	// Проверка подключеня стойки КПА-МЧ
	int checkKsusRackConnection(const KsusRack &rack);

	// Получение указателя для управления анализатором спектра МТ или АТ
	//E4440A * getSaPointer(const QString & trakt) { return (trakt == "МТ" ? &e4440a_m_ : &e4440a_a_); }

	QMap<QString, int> freq_table_;

	// Список единиц измерения для анализаторов спектра
	QMap<QString, QString> unit_list_;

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
		signalObj->toProtocol(time_stamp()+message);
	}

	/**
	 *	\brief Вывод сообщения клиенту в журнал
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toLog(const QString& message)
	{
		signalObj->toLog(time_stamp()+message);
	}
	
public slots:
	// Операторы управления ПК-МТ
	int PODKLYUCHIT_PK_MT();
	int OTKLYUCHIT_PK_MT();
	int NACHAT_RABOTU_PK_MT();
	int ZAVERSHIT_RABOTU_PK_MT();
	int ZAGRUZIT_REZHIMY_IMSS_PR(QVariantList NOMER_IMSS1_SMESHHENIE_CHASTOTY_PRD1_SKOROST_GS_PRD1_SMESHHENIE_CHASTOTY_PRM1_SKOROST_GS_PRM1_DEKODER1);
	int ZAGRUZIT_REZHIMY_IMSS_OSB(QVariantList NOMER_IMSS1_NOMER_LIN1_SKOROST_GS1_REZHIM_PR1_CHASTOTA_SHPS1_KLYUCH_SHPS1_STRUKTURA_SHPS1);
	int ZAGRUZIT_DANNYE_KANALOV(QVariantList TIP_KANALA1_NOMER_IMSS1_SKOROST1_ADRES_X1_ADRES_Y1_ADRES_Z1_TIP_SIGNALA1);
	int OTKLYUCHIT_IMSS(QVariantList NOMER_IMSS1);
	int NACHAT_SEANS_PK_MT();
	int ZAVERSHIT_SEANS_PK_MT(int& KOL_VO_OSHIBOK);
	int NACHAT_SEANS_SXOS(int NOMER_SXOS);
	int PROVERKA_CHAST_LIN(int NOMER_IMSS, int NOMER_LIN, int ADRES_X, int ADRES_Y, int ADRES_Z, QVariantList& IMYA_MASSIVA);
	int NACHAT_PRIEM_IK8();
	int ZAVERSHIT_PRIEM_IK8();

	// Операторы управления ИКНС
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

	// Операторы управления КИП
	int IZMERIT_MOSHHNOST(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int POLOSA, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM);
	int IZMERIT_UROVEN(QString TRAKT, double ZATUXANIE, QString CHASTOTA, int SMESHHENIE, int ATTENYUACIYA, int KOL_VO_IZMERENIJ, QString EDINICA_IZM, double& IMYA_PEREM);

private:
	#include "Operatory_upravleniya_MCH_PK_MT_impl.hpp"
	#include "Operatory_upravleniya_MCH_IKNS_impl.hpp"
	#include "Operatory_upravleniya_KIP_impl.hpp"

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
	void toLogs(QString message);
	void toLogsList(QVariantList message_list);
	
	void emitRemoteCall(QString name, QVariantList& args, int& res);

	void keepAlive();
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif