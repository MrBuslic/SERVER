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
	: QtService<QApplication>(argc, argv, "MBK02Server")
    {
        setServiceDescription("mbk02 server");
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

QAXFACTORY_BEGIN("{548C11C7-BACB-463E-8387-F545889BF1DF}", "{62CEA6E3-C81E-4BE4-A7F1-D5FC81247F02}")
	QAXCLASS(MApplication)
	QAXSERVICE
QAXFACTORY_END()

int main(int argc, char **argv)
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
