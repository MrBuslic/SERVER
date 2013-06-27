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
	: QtService<QApplication>(argc, argv, "QCOMServer3")
    {
        setServiceDescription("IBEP and Company");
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

QAXFACTORY_BEGIN("{5AA96A35-BCD2-406C-9619-45786D04B544}", "{A621BA17-DD8C-4E46-97E5-136976540423}")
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
		//SErrorLog::Instance().writeln();
		MessageBox(0, (wchar_t*)QString(err.what()).utf16(), L"Ошибка", MB_DEFAULT_DESKTOP_ONLY);
	}
	catch(...)
	{
		MessageBox(0, L"Критическая ошибка", L"Ошибка", MB_DEFAULT_DESKTOP_ONLY);
		//SErrorLog::Instance().writeln("Критическая ошибка");
	}
}
