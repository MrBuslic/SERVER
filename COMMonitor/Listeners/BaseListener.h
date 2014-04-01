#ifndef MONLISTENER_HPP
#define MONLISTENER_HPP

#include "OMNI_monitor.h"

// Интерфейс к методам монитора
class MonitorServicesInterface
{
public:
	virtual ~MonitorServicesInterface() {};
	// Задаёт новое значение БВ
	virtual void SetTimeStamp(int tickId, QDateTime utc) = 0;
	// Запрашивает текущее значение БВ, в секундах
	virtual double GetTime() = 0;
	// Добавляет сообещине в журнал клиента
	virtual void AppendToLog(const QVariantList& what) = 0;
};

// Интерфейс листенеров - объектов, выполняющих обработку сообещний МКО
class MonitorListenerInterface
{
public:
	virtual ~MonitorListenerInterface() {} ;
	// Метод, передающий на обработку полученное сообщение
	virtual void Commit(const OMNI_msg& mko_msg) = 0;
};

// Базовый класс для листенеров, пользующихся методами монитора
class MonitorServicesConsumer
{
protected:
	MonitorServicesInterface* pService;
public:
	MonitorServicesConsumer(MonitorServicesInterface* _pService)
		: pService(_pService) {};
};

class NPKException : public std::exception
{
public:
	enum ErrorCode
	{
		TPO = 1,
		MCA = 2,
		OK  = 3
	};
	explicit NPKException(const char* _what, ErrorCode npkCode) 
		: std::exception(_what), code(npkCode) {};
	ErrorCode npkCode() const { return code; };
protected:
	ErrorCode code;
};

class ListenerMessage : public std::exception
{
public:
	explicit ListenerMessage(const char* _what) 
		: std::exception(_what) {} ;
};

#endif