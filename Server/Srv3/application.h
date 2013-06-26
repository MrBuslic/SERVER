#ifndef APPLICATION_H
#define APPLICATION_H

#pragma warning (push, 0)
#include <QApplication>
#include <QAXBindable>
#include <QAxFactory>
#include <qthread.h>
#include "MCAPUOP.h"
#include <loki/Singleton.h>
#include <boost/shared_ptr.hpp>
#pragma warning (pop)

enum ERROR_CODES
{
	SUCCESS = 0,
	OTHER_ERROR,
	NOTEMENTED,
	LOGIC_ERROR,
	ARGUMENT_ERROR,
	DRIVER_ERROR,
};

class NPK_IBEP_Thread : public QThread
{
	Q_OBJECT
public:
	NPK_IBEP_Thread(HMODULE _MCA_LIB) : MCA_LIB(_MCA_LIB) {}
	void run();
	void setMaxPower(int _max_power)
	{
		max_power = _max_power;
	}
	void stopThread()
	{
		execute = false;
	}
private:
	bool execute;
	HMODULE MCA_LIB;
	int max_power;
signals: 
	void overPower();
	void changeStatus(QString key, QString status, QString time);
};



class MApplication : public QObject, public QAxBindable
{
    Q_OBJECT

		///Опеределение глобального идентификатора класса
    Q_CLASSINFO("ClassID",     "{91451CB3-370D-4F9E-A559-F76D67A6B990}")
		///Опеределение глобального идентификатора интерфейса
    Q_CLASSINFO("InterfaceID", "{5A2F068E-3A52-4CB8-AD00-CEA6FC4186A5}")
	///Опеределение глобального идентификатора интерфейса асинхронного взаимодействия
	Q_CLASSINFO("EventsID",    "{6202D35E-D43B-4D92-90DE-9679F0EFF433}")
	///Указание о необходимости регистрации объекта
    Q_CLASSINFO("RegisterObject", "yes")
public:
	MApplication(QObject *parent = 0);
	~MApplication()
	{
		 FreeLibrary(MCA_LIB);
	}
private:
	#include "Operatory_upravleniya_BS_MCA_impl.hpp"
	HMODULE MCA_LIB;
	QThread mca_thread;
	QString mca_dll_path;
	int NPK;
	boost::shared_ptr<NPK_IBEP_Thread> npk_ibep_thread;
	QString settings_fname;
public slots:
	bool is_alive()
	{
		return true;
	}
	void SetNPKError(int code, QString err)
	{
		NPK = code;
		this->toProtocol(err);
		emit NPKError(code, err);
	}
	void SetOverPowerError()
	{
		NPK = 1;
		SetNPKError(1, "Превышена допустимая мощность");
	}
	/**
	 *	\brief Вывод сообщения клиенту в протокол
	 *
	 *	В начале сообщения добавляется временная метка
	 *	\param message - Содержание сообщения
	 */
	void toProtocol(QString message)
	{
		emit toProtocols(message);
	}
	void toLog(QString message)
	{
		emit toLogs(message);
	}
	int SOSTOYANIE_IBEP(QVariant& IMYA);
	int INFORMACIYA_IBEP(QVariant& IMYA);
	int PODKL_K_IBEP();
	int OTKL_IBEP();
	int USTANOVKA_NAPR_IBEP(double NAPR);
	int PODKL_KOMMUT_BS();
	int OTKL_KOMMUT_BS();
	int PODKL_NEKOMMUT_BS();
	int OTKL_NEKOMMUT_BS();
	int PERIOD_TOKA_UTECHKI(int VREMYA);
	int VKL_KONTROL_TOKA_UTECHKI();
	int OTKL_KONTROL_TOKA_UTECHKI();
	int PODKL_K_CVK();
	int OTKL_CVK();
	int USTANOVIT_NPK_MOSHH(int N, QString PR);
	int SNYAT_NPK_MOSHH();
signals:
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
	/**
	 *	\brief Асинхронный сигнал, передающий клиенту сообщение об изменении статуса устройства
	 *	\param key - имя устройства
	 *	\param status - статус
	 *  \param time - временная метка
	 */
	void changeStatus(QString key, QString status, QString time);
	void NPKError(int code, QString msg);
};

// Вывод сообщения в лог + возврат кода
#define LOG_AND_RETURN(msg, code) { toProtocol(msg); return code; }

#endif