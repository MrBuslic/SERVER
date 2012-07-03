#include "OMNIBUSModule.h"
#include "asn_application.h"
#include <exception>

int ASNAppl::Run(QString script)
{
	int res = 0;
	try
	{
		OMNIBUSModule& omni = SOMNIBUSModule::Instance();
		omni.Init("mkpa:mkpa@192.168.1.11/{e05be27a-d9b9-4898-9589-5008b0cbed55}");
		(*omni)->self_test();
		serv.Run(script.toLocal8Bit());
	}
	catch(std::exception& err)
	{
		res = 3;
		serv.Stop();
	}

	return res;
};