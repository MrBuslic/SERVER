#ifndef MONLISTENER_HPP
#define MONLISTENER_HPP

#include "OMNI_monitor.h"
#include <exception>
#include <memory>
#include "log_message.hpp"

class ListenerError : public std::runtime_error
{
public:
	explicit ListenerError(const char* descr) 
		: std::runtime_error(descr) {};
};

// Интерфейс к методам монитора
class MonitorServicesInterface
{
public:
	virtual ~MonitorServicesInterface() {};
	// Задаёт новое значение БВ
	virtual void SetTimeStamp(int tickId, QDateTime utc) = 0;
	virtual void SetBVData(long long msk, int tickId, QDateTime utc) = 0;
	// Задает значение ПУПС
	virtual void SetNewPUPS(int pups) = 0;
	virtual void SetBAOData(QString name, int com_code) = 0;
	// Сохраняет текущую конфигурацию ЦБК
	virtual void SetCBKConfig(const QVariantList& words) = 0;
	// Запрашивает текущее значение БВ, в секундах
	virtual double GetTime() = 0;
	// Добавляет сообещине в журнал клиента
	virtual void AppendToLog(const QVariantList& what, 
		ClientMessage::MsgTypes msgtype) = 0;
};

// Интерфейс листенеров - объектов, выполняющих обработку сообещний МКО
class MonitorListenerInterface
{
public:
	typedef std::weak_ptr<MonitorListenerInterface> WPtr;
	
	virtual ~MonitorListenerInterface() {} ;
	// Метод, передающий на обработку полученное сообщение
	virtual void Commit(const OMNI_msg::SPtr& mko_msg) = 0;
	virtual bool IsFinished() const = 0;
};

// Базовый класс для листенеров, пользующихся методами монитора
class MonitorServicesConsumer
{
protected:
	MonitorServicesInterface* pService;
	void AddDebugLog(const QString& what)
	{
		pService->AppendToLog(QVariantList() << what, ClientMessage::msgDebugLogging);
	}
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


#endif