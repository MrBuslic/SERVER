#pragma warning (push, 0)
#include <windows.h>
#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <qtservice/qtservice.h>

#include "asn_application.h"
#pragma warning (pop)

#define QAXSERVICE \
	}\
	bool isService() const\
	{\
		return true;\


class ASNService : public QtService<QApplication>
{
public:
    ASNService(int argc, char **argv)
	: QtService<QApplication>(argc, argv, "QASN_server")
    {
        setServiceDescription("ASN Server");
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

QAXFACTORY_BEGIN("{B3BC1804-5DDE-40F8-8621-10FD5BB470D7}", "{AD0051E0-98A7-49D4-986C-ADB80DB5E1CD}")
	QAXCLASS(ASNAppl)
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
		ASNAppl appobject;

		return QAxFactory::registerActiveObject(&appobject);
	}

	ASNService service(argc, argv);
	return service.exec();
}
