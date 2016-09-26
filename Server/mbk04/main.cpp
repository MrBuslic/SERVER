#include <winsock2.h>
#include <windows.h>

#include "application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include "QtService/qtservice.h"

#define QAXSERVICE \
	}\
	bool isService() const\
	{\
		return true;\


class ComService : public QtService<QApplication>
{
public:

    ComService(int argc, char **argv)
	: QtService<QApplication>(argc, argv, "QMBK04Server")
    {
        setServiceDescription("mbk04 server");
        setServiceFlags(NeedsStopOnShutdown);
    }

protected:
    void start()
    {
		QAxFactory::startServer();
    }
	void stop()
	{
		QAxFactory::stopServer();
	}
};

QAXFACTORY_BEGIN("{326E6CD6-B236-4414-8C3B-57EE240D3B94}", "{2B98587D-B8E2-4DA4-8097-1E2A3A908419}")
	QAXCLASS(MApplication)
	QAXSERVICE
QAXFACTORY_END()

int main(int argc, char **argv)
{
	try
	{
		CoInitializeSecurity(NULL, 1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

		const char* arg = "-i";
		if(argc > 1 && !strcmp(argv[1], arg))
		{
			//todo обработка ошибок
			MApplication appobject;

			return QAxFactory::registerActiveObject(&appobject);
		}
		//system("ResMan.exe -o");
		ComService service(argc, argv);
		return service.exec();
	}
	catch(const std::exception& err)
	{
		SErrorLog::Instance().writeln(QString(err.what()));
	}
	catch(...)
	{
		SErrorLog::Instance().writeln("Критическая ошибка");
	}
}
