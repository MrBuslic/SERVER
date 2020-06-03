#pragma once
#if _MSC_VER > 1800
#include "OMNIBUSModule.h"
#endif
#pragma warning (push, 0)
#include <QVariant>
#include <QList>
#pragma warning (pop)

class PUPS733Verifyer;

/**
*	\class OmnibusPUPS733
*	\brief Класс обработчика ПУПС 14Р733
*/
class OmnibusPUPS733 : public QObject
{
	Q_OBJECT
public:
	/**
	*	\brief Конструктор класса OmnibusPUPS733
	*	\param omniModule - указатель на Омнибас
	*/
	OmnibusPUPS733(OMNIBUSModule* omniModule);
	/**
	*	\brief Ожидание получения ПУПС
	*	\param timeout - время таймаута
	*	\return Признак успешности ожидания
	*/
	bool waitPUPS(int timeout = 2000);
	///Очистка флагов
	void clearMsgs();
	///Восстановление основного листенера
	void restore();
	/**
	*	\brief Установка значения ПУПС
	*	\param _pups - значение ПУПС
	*/
	void setPUPS(int _pups)
	{
		pups = _pups;
	}
	/**
	*	\brief Получение значения ПУПС
	*	\return Значение ПУПС
	*/
	int getPUPS() const
	{
		return pups;
	}
	/**
	*	\brief Получение флага принятия ПУПС
	*	\return Флаг принятия ПУПС
	*/	
	bool getPUPSReceived() const
	{
		return pups != -1;
	}

private:
	///ПУПС
	int pups;
	///Указатель на Омнибас
	OMNIBUSModule* omnibus_handler;
	///Листенер для ПУПСов
	boost::shared_ptr<PUPS733Verifyer> pups_listener;
};
