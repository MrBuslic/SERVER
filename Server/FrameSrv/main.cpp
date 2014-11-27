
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
        setServiceDescription("First server");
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

QAXFACTORY_BEGIN("{B4A4D8E5-C485-48A1-8D79-024C044435A9}", "{0495F7F0-DDA6-4A1D-B9E0-C38943FC7D73}")
	QAXCLASS(MApplication)
	QAXSERVICE
QAXFACTORY_END()

Q_DECLARE_METATYPE(FrameInf);
#include <QMessageBox>
int main(int argc, char **argv)
{
	try
	{
		QMessageBox::critical(0, "ddd", "dddddd");
		CoInitializeSecurity(NULL, 1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);
		QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

		qRegisterMetaType<FrameInf>();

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
