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
	explicit NPKException(const char* _what, int npkCode) 
		: std::exception(_what), code(npkCode) {};
	int npkCode() const { return code; };
protected:
	int code;
};

class ListenerMessage : public std::exception
{
public:
	explicit ListenerMessage(const char* _what) 
		: std::exception(_what) {} ;
};

#endif