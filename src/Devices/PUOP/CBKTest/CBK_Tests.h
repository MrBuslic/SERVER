#pragma once

#include <map>
#include <qstring>

class MemMapServer;

/*!
 * \brief
 * Класс для связи с отладчиком ЦБК.
 * 
 * Обеспечивает двусторонний обмен информацией через разделяемую память.
 * 
 */
class MemShareClass
{
public:
	typedef void (*pfnLogger)(const QString&);

	MemShareClass(pfnLogger pLogger);
	enum servstate
	{
		eError,
		eConnecting,
		eHandshake,
		eRead,
		eFin
	};
	typedef servstate (MemShareClass::*statecb)(MemMapServer*);

	void InitStates();
	bool RunTests(const QString& testName);
	unsigned int pko_addr;
	unsigned int foi_addr;
	unsigned int mfsk_addr;
	unsigned int mfsk_z_addr;
	unsigned int mds_addr;

protected:
	pfnLogger pLogger;
	bool testSucceeded;
	std::map<servstate, statecb> states;
	servstate cbConnecting(MemMapServer* server) ;
	servstate cbHandshake(MemMapServer* server)	;
	servstate cbRead(MemMapServer* server) ;
};