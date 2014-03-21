#ifndef MONLISTENER_HPP
#define MONLISTENER_HPP

#include "OMNI_monitor.h"

class MonitorServicesInterface
{
public:
	virtual ~MonitorServicesInterface() {};
	virtual void SetTimeStamp(int tickId, QDateTime utc) = 0;
	virtual double GetTime() = 0;
	virtual void AppendToLog(const QVariantList& what) = 0;
};

class MonitorListenerInterface
{
public:
	virtual ~MonitorListenerInterface() {} ;
	virtual void Commit(const OMNI_msg& mko_msg) = 0;
	//virtual int getID() const = 0;
};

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