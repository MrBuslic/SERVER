#include "application.h"

int MApplication::PODKL_KPA_ASN(QString file)
{
	bool res = false;

	try
	{
		LARGE_INTEGER tv;
		QueryPerformanceCounter(&tv);
		//ASNModule asn(tv,getModuleReference<OMNIBUSModule>());

		//connect(&asn, SIGNAL(process(QString)), this, SLOT(toProtocol(QString))); 
		//
		//res = asn.Test();
	}
	catch(std::exception& err)
	{
		toProtocol(QString(typeid(err).name()) + ". " + err.what());
		return DRIVER_ERROR;
	}

	return SUCCESS;
}
int MApplication::OTKLYUCHIT_KPA_ASN(QString TEKST)
{
	bool res = true;
	try 
	{ 
		//SASNModule::Instance().Test();
	}
	catch(std::exception& err)
	{
		toProtocol(err.what());
		res = false;
	}
	return res;
}
