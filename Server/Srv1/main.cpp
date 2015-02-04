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
	: QtService<QApplication>(argc, argv, "QCOMServer")
    {
		MessageBoxA(0, "sss", "sss",  MB_DEFAULT_DESKTOP_ONLY);
        setServiceDescription("First server");
        setServiceFlags(NeedsStopOnShutdown);
    }

protected:
    void start()
    {
		MessageBoxA(0, "sss", "sss",  MB_DEFAULT_DESKTOP_ONLY);
		QAxFactory::startServer();
    }
	void stop()
	{
		QAxFactory::stopServer();
	}
};

QAXFACTORY_BEGIN("{edd3e836-f537-4c6f-be7d-6014c155cc7a}", "{b7da3de8-83bb-4bbe-9ab7-99a05819e201}")
	QAXCLASS(MApplication)
	QAXSERVICE
QAXFACTORY_END()

int main(int argc, char **argv)
{
	try
	{
		CoInitializeSecurity(NULL, 1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);
		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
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
