#include <windows.h>

#include "mon_application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <QtService/qtservice.h>
#define QAXSERVICE \
	}\
	bool isService() const\
	{\
		return true;\


class ComService : public QtService<QApplication>
{
public:
    ComService(int argc, char **argv)
	: QtService<QApplication>(argc, argv, "QCOMMonitor")
    {
        setServiceDescription("A OmniBusBox monitor COM service");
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

QAXFACTORY_BEGIN("{C6BF275E-CAE6-4b61-813A-C5CD15CA339E}", "{166A651B-913C-4509-A9A4-8B9D750963FD}")
	QAXCLASS(MonAppl)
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
		MonAppl appobject;

		return QAxFactory::registerActiveObject(&appobject);
	}

	ComService service(argc, argv);
	return service.exec();
}
