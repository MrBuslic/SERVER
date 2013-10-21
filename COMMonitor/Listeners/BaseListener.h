#ifndef MONLISTENER_HPP
#define MONLISTENER_HPP

#include "OMNI_monitor.h"

class MonitorListenerInterface
{
public:
	virtual ~MonitorListenerInterface() {} ;
	virtual void Commit(const OMNI_msg& mko_msg) = 0;
	//virtual int getID() const = 0;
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