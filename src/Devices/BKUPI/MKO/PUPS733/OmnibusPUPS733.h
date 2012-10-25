#pragma once

#include "OMNIBUSModule.h"
#include <QVariant>
#include <QList>

class PUPS733Verifyer;

class OmnibusPUPS733 : public QObject
{
	Q_OBJECT
public:
	OmnibusPUPS733(OMNIBUSModule* omniModule);
	///Ожидание получения КПИ
	bool waitPUPS(int timeout = 2000);
	void clearMsgs();

	void setPUPS(int _pups)
	{
		pups = _pups;
	}

	int getPUPS()
	{
		return pups;
	}
	
	bool getPUPSReceived()
	{
		return pups != -1;
	}

private:
	int pups;

	OMNIBUSModule* omnibus_handler;
	boost::shared_ptr<PUPS733Verifyer> pups_listener;
};
