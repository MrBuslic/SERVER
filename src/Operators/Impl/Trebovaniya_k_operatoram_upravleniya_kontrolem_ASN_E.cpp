#include "application.h"
#include "asn_server.h"

int MApplication::PODKL_KPA_ASN(QString file)
{
	try
	{
		asn_serverLib::ASNAppl asn_serv;
		connect(&asn_serv, SIGNAL(SRVExecute(int, QString)), this, SLOT(ExecuteASNCmd(int, QString)));
		connect(&asn_serv, SIGNAL(cbk_interupt()), this, SLOT(Interupt()));
		asn_serv.Run(file);
		disconnect(&asn_serv, SIGNAL(SRVExecute(int, QString)), this, SLOT(ExecuteASNCmd(int, QString)));
		disconnect(&asn_serv, SIGNAL(cbk_interupt()), this, SLOT(Interupt()));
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
