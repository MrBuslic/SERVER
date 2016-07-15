#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0) 
#include <QApplication>

#include <ActiveQT/QAxFactory>
#include <QTimer>
#include <QMap>
#include <QTime>
#pragma warning (pop)
#include "MKO_Monitor.h"
class OKFormer;
/**
 *	\brief Основной объект монитора, предоставляющий клиентам интерфейсы для взаимодействия с аппаратурой OmniBusBox
 *
 *	Объект предоставляет доступ к функциям тестирования аппаратуры МКПА, операторам автоматического режима, директивам диалогового режима и другим ключевым функциям МКПА.
 *	Объект предоставляет интерфейс асинхронного взаимодействия через события (Events) средствами технологии DCOM
 */
class MonAppl : public QObject
{
	Q_OBJECT

	///Опеределение глобального идентификатора класса
	Q_CLASSINFO("ClassID",     "{E05BE27A-D9B9-4898-9589-5008B0CBED55}")
	///Опеределение глобального идентификатора интерфейса
	Q_CLASSINFO("InterfaceID", "{F30F69A2-89AD-4b46-A98C-88A68E6EBD72}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{466C278B-F61D-4f0b-B814-DC15986432AA}")
	///Указание о необходимости регистрации объекта
	Q_CLASSINFO("RegisterObject", "yes")

	Q_PROPERTY(double TBV READ getTBV);
	Q_PROPERTY(QDateTime UTC READ getUTC);
	Q_PROPERTY(QVariantList CBK_CONF READ getCBKConfig);

public:
	///Конструктор класса MonAppl
	MonAppl(QObject *parent = 0);
	///Деструктор класса MonAppl
	~MonAppl();

private:
	///Экземпяр монитора
	Mko_Monitor* mko_monitor;
	/// Описание ошибок на этапе инициализации монитора
	QString err_descr;
	bool client_answered;
	WriteLockedLogFile file_prof;

signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLogList(QVariantList message_list);
	void toProtocolList(QVariantList message_list);
	void NPKError(int code, QString msg);
	void TpoDataError(QString msg);
	void keepClientAlive(int& code);
	void KSFound(int KS, int chan, QVariantList data, int os);
	void OnboardTimeTick(int tickId, QDateTime utcStamp);
	void newPUPS(int pups);
	void BvStateChanged(int state);
	void tmChanged(QVariantList tm_list);
	

public slots:
	void getPanelNames(QStringList& panel_list);
	void getLastError(QString& errstr);

	void checkAlive();

	void setupOKsWatcher(bool activeFlag);
	void setupTPOWatcher(bool activeFlag);

	void getMArray_MBK04(QVariantList& outValues, const int arrayID, const double timeAt);
	void getMArray_MBK04_Full(QVariantList& outValues, const int arrayID, const double timeAt);
	void getMArray_MKO(QVariantList& outValues, const int arrayID, const double timeAt);
	void getOKs_MKO(QVariantList& outValues, const QVariantList& okIDs, const double timeAt);
	void getOKRawWord(int& outValue, const int& okId);

	void reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove);
	void reconfigMCAOkNPK(const QVariantList& oksToAdd, const QVariantList& oksToRemove, 
		bool& result);
	void configMCANPK(const QVariantList& cmdToAdd, const QVariantList& cmdToRemove, 
		bool& result);

	void setupMkoXChgWatch(int _line, int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, bool _rxFlag, int _swd, int& xchgId);

	void getMkoXChgMatchedMessages(int xchgId, bool& success, QVariantList& result);

	void terminateMkoXChgWatch(int xchgId, bool& success, int& outState);

	void getXChgState(int id, int& state);

	/**
	*	\brief Запрос метки времени
	*	\param tim_str - возвращаемая по ссылке строка, содержащая метку времени
	*/
	void timeStamp(QString& tim_str);

	void onboardTimeBW(QVariant& time); // double с числом секунд с запуска БВ
	void onboardTimeUTC(QVariant& utcTime); // QDateTime

	double getTBV();
	QDateTime getUTC();
	QVariantList getCBKConfig();

	void set_awaited_ks(int KS);
	void clear_awaited_ks(int KS);
	void set_spobu_timer_active(bool flag);

	void resetOnboardTimeTracker();
	bool startCyclogram(const QString& fname, const QVariantList& stepsToRun);
	bool stopCyclogram();
	bool isRunningCyclogram();
	bool getCyclogramResult(QVariantList& messages);
	bool getCyclogramStepsState(const QVariantList& steps);
	bool getCyclogramDeviceState(const QString& device);
	void reset_monitor();
};

#endif