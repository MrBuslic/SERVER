#pragma once

#pragma warning (push, 0)
#include <QVariant>
#include <QList>
#pragma warning (pop)
#ifndef MBK02_SERVER
#include "OMNIBUSModule.h"
#endif
/**
 * \brief Класс взаимодействия с 14Р732
 */
class OmnibusKPI
{
public:
	/**
	 * \brief Инициализация объекта взаимодействия с 14Р732
	 * \param omniModule - объект взаимодействия абонентами через МКО
	 */
#ifndef MBK02_SERVER
	OmnibusKPI(OMNIBUSModule* omniModule);
#else
	OmnibusKPI();
#endif
	/**
	 * \brief Ожидание получения КПИ
	 * \param timeout - время ожидания КПИ
	 * \return true - если истекло время ожидания
	 */
	bool waitKPI(int timeout = 2000);
	void setNoWaitListener(int timeout);
	/**
	 * \brief Вернуть объект взаимодействия с 14Р732 в исходное состояние
	 */
	void clearMsgsKpi();
	/**
	 * \brief Установить признак приема СЧБК
	 */
	void setSCHBKFlag()
	{
		got_schbk = true;
	}
	/**
	 * \brief Получить признак приема СЧБК
	 */
	bool getSCHBKReceived()
	{
		bool tmp = got_schbk;
		got_schbk = false;

		return tmp;
	}
	/**
	 * /brief Задать принятый ПУПС
	 * /param _pups - свежепринятый ПУПС
	 */
	void setPUPS(int _pups)
	{
		pups = _pups;
	}
	/**
	 * \brief Получить ПУПС
	 */
	int getPUPS()
	{
		return pups;
	}
	/**
	 * \brief Получить признак полученного ПУПС
	 */
	bool getPUPSReceived()
	{
		return pups != -1;
	}
	/**
	 * \brief Получить принятий КПИ
	 */
	QVariantList getKPI()
	{
		return kpi;
	}
	/**
	 * \brief Установить новый КПИ
	 * \param data - новый КПИ
	 */
	void setKPI(const QVariantList& data)
	{
		kpi = data;
	}
	
private:
	///Принятый КПИ
	QVariantList kpi;
	///Признак наличия СЧБК
	bool got_schbk;
	///Признак наличия ПУПС
	bool pups_flag;
	///Принятый ПУПС
	int pups;
	///Объект взаимодействия абонентами через МКО
#ifndef MBK02_SERVER
	OMNIBUSModule* omnibus_handler;
#endif
};
