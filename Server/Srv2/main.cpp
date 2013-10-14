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
	: QtService<QApplication>(argc, argv, "QCOMServer2")
    {
        setServiceDescription("Second server");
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

QAXFACTORY_BEGIN("{6A87DB25-4A74-4F61-9CAE-A2127178A373}", "{6EB4D387-B6F2-4697-AF22-6D38C0B96D37}")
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
