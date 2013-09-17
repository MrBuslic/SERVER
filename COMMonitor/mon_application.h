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

public:
	///Конструктор класса MonAppl
	MonAppl(QObject *parent = 0);
	///Деструктор класса MonAppl
	~MonAppl();

signals:
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение в журнал
	 *	\param message - текст сообщения
	 */
	void toLog(QString message);
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту пакет сообщений в журнал
	 *	\param message_list - пакет сообщений
	 */
	void toLogList(QVariantList message_list);
	void NPKError(int code, QString msg);
	void TpoDataError(QString msg);
	void keepClientAlive(int& code);
	void KSFound(int KS, QVariantList data);
	void OnboardTimeTick(unsigned short tickId);
private:
	///Экземпяр монитора
	Mko_Monitor& mko_monitor;
	bool client_answered;
public slots:
	void checkAlive();

	void setupOKsWatcher(bool activeFlag);
	void setupTPOWatcher(bool activeFlag);
	void reconfigOKsWatcher(const QVariantList& oksToAdd, const QVariantList& oksToRemove);
	void configMCANPK(const QVariantList& cmdToAdd, const QVariantList& cmdToRemove, bool& result);

	void setupXChgMonitor(int _mkoLine, int _addr, int _saddr, 
		double _timeStart, double _timeEnd, double _waitTime, 
		const QVariantList& _dataWords, int& xchgId);

	void getXChgState(int id, int& state);

	/**
	*	\brief Запрос метки времени
	*	\param tim_str - возвращаемая по ссылке строка, содержащая метку времени
	*/
	void timeStamp(QString& tim_str);

	void onboardTimeStamp(QVariant& time);
	/**
	*	\brief Установка признака ожидания сообщения
	*	\param chan - номер канала, на котором ожидается сообщение
	*/
	void set_awaited_msg(int chan);
	/**
	*	\brief Получение зарегистрированного сообщения
	*	\param cwd - возвращаемое по ссылке командное слово сообщения
	*	\return Ответное слово сообщения
	*/
	int retrieve(int& cwd);
	void set_awaited_ks(int KS);
	void clear_awaited_ks(int KS);
	void set_spobu_timer_active(bool flag);
};

#endif