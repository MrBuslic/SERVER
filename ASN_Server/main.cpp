#include <windows.h>
#include <iostream>
#include "asn_application.h"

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
	: QtService<QApplication>(argc, argv, "QASNServer")
    {
        setServiceDescription("ASN Testing service");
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

QAXFACTORY_BEGIN("{5135292B-96D8-4B0F-9E38-820715A26A8F}", "{3AD87A38-E0C0-49FA-B570-D15E19EF70E9}")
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
		try
		{
			ASNAppl appobject;
			return QAxFactory::registerActiveObject(&appobject);
		}
		catch(std::exception& err)
		{
			std::cout << err.what() << std::endl;
			return 1;
		}
	}

	ComService service(argc, argv);
	return service.exec();
}
