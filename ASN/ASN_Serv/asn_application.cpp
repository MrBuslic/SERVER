#pragma warning (push, 0)
#include <boost/scoped_array.hpp>
#include <boost/format/exceptions.hpp>
#pragma warning (pop)

#include "OMNIBUSModule.h"
#include "asn_application.h"

int ASNAppl::Run_(QString script)
{
	int res = 0;
	try
	{
		emit asn_error("АСН-Е не найден");
		return 1;
/*
		OMNIBUSModule& omni = SOMNIBUSModule::Instance();
		omni.setInterrupter(&SFOIModule::Instance());
		omni.Init("mkpa:mkpa@192.168.1.11/{e05be27a-d9b9-4898-9589-5008b0cbed55}");
		(*omni)->self_test();
		res = serv.Run(script.toLocal8Bit());
*/
	}
	catch(std::exception& err)
	{
		res = 3;
		emit asn_error(err.what());
	}
	catch(...)
	{
		res = 3;
		emit asn_error("Неизвестная ошибка КПА АСН");
	}
	serv.Stop();

	return res;
};