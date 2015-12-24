#include <windows.h>

#include "mbk07_application.h"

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
	: QtService<QApplication>(argc, argv, "MBK07Server")
    {
        setServiceDescription("A MBK07 KPA service");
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

QAXFACTORY_BEGIN("{D68E6694-B3A9-4DE9-A23C-205444D69708}", "{01507F80-7571-454D-90EB-4F986ECAD080}")
	QAXCLASS(MBK07Appl)
	QAXSERVICE
QAXFACTORY_END()

int main(int argc, char **argv)
{
	CoInitializeSecurity(NULL, 1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);

//	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
  //  QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	const char* arg = "-i";
	if(argc > 1 && !strcmp(argv[1], arg))
	{
		MBK07Appl appobject;

		return QAxFactory::registerActiveObject(&appobject);
	}

	ComService service(argc, argv);
	return service.exec();
}
