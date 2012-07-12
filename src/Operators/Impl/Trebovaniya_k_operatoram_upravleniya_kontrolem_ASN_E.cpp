#include "application.h"
#include "asn_server.h"

int MApplication::PODKL_KPA_ASN(QString file)
{
	int res = SUCCESS;
	try
	{
		asn_serverLib::ASNAppl asn;
		asn.setControl("mkpa:mkpa@192.168.1.11/{78482130-8866-4efd-a4f5-4d1b7a89617d}");
		connect(&asn, SIGNAL(SRVExecute(int, QString)), this, SLOT(ExecuteASNCmd(int, QString)),Qt::DirectConnection);
		connect(&asn, SIGNAL(cbk_interupt()), this, SLOT(Interupt()), Qt::DirectConnection);
		connect(&asn, SIGNAL(asn_error(QString)), this, SLOT(toLog(QString)), Qt::DirectConnection);
		asn.Run(file);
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
