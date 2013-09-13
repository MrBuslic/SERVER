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


#endif