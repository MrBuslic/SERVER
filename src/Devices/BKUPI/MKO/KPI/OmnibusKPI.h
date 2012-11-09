#pragma once

#pragma warning (push, 0)
#include <QVariant>
#include <QList>
#pragma warning (pop)

#include "OMNIBUSModule.h"

class OmnibusKPI : public QObject
{
	Q_OBJECT
public:
	OmnibusKPI(OMNIBUSModule* omniModule);
	///Ожидание получения КПИ
	bool waitKPI(int timeout = 2000);
	void clearMsgsKpi();

	void setSCHBKFlag()
	{
		got_schbk = true;
	}

	bool getSCHBKReceived()
	{
		bool tmp = got_schbk;
		got_schbk = false;

		return tmp;
	}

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

	QVariantList getKPI()
	{
		return kpi;
	}

	void setKPI(const QVariantList& data)
	{
		kpi = data;
	}
	
private:
	QVariantList kpi;
	bool got_schbk;
	bool pups_flag;
	int pups;

	OMNIBUSModule* omnibus_handler;
};
