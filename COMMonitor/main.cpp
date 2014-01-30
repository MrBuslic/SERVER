#include <windows.h>

#include "mon_application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <QtService/qtservice.h>
#include <qstring.h>
#include <Windows.h>
#include <fstream>

#define QAXSERVICE \
	}\
	bool isService() const\
	{\
		return true;\

/**
*	\class ComService
*	\brief Класс службы
*/
class ComService : public QtService<QApplication>
{
public:
	/**
	*	\brief Конструктор класса ComService
	*	\param argc - число параметров из командной строки
	*	\param argv - параметры из командной строки
	*/
	ComService(int argc, char **argv)
	: QtService<QApplication>(argc, argv, "QCOMMonitor")
    {
        setServiceDescription("A OmniBusBox monitor COM service");
        setServiceFlags(NeedsStopOnShutdown);
    }

protected:
	///Выполняется при запуске службы
    void start()
    {
		QAxFactory::startServer();
    }
	///Выполняется при останове службы
	void stop()
	{
		QAxFactory::stopServer();
	}
};

QAXFACTORY_BEGIN("{C6BF275E-CAE6-4b61-813A-C5CD15CA339E}", "{166A651B-913C-4509-A9A4-8B9D750963FD}")
	QAXCLASS(MonAppl)
	QAXSERVICE
QAXFACTORY_END()

std::ofstream code_logging;

#include "Cycle/CycleXMLReader.h"

int main(int argc, char **argv)
{
	CoInitializeSecurity(NULL, 1, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);

	QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForTr(QTextCodec::codecForName("UTF-8"));
	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	QString log = "temp.log";
	code_logging = std::ofstream(log.toLocal8Bit());
	if (code_logging.good())
	{
		Trace::SetOutputStream(code_logging);
		Trace::SetOutputLevel(Trace::MSG_DEBUG);
	};

	if(argc > 1 && !strcmp(argv[1], "-x"))
	{
		//std::locale();
		//auto var = BUCycle::Cyclogram_LoadFromFile("d:\\migrate\\projects\\МЦА\\parser\\cycle_gen\\cycgen\\test3.xml");
		auto var = BUCycle::Cyclogram_LoadFromFile("C:\\projects\\env\\tzgenerator\\cyclogram\\single.xml");
		return -1;
	}

	const char* arg = "-i";
	if(argc > 1 && !strcmp(argv[1], arg))
	{
		MonAppl appobject;

		return QAxFactory::registerActiveObject(&appobject);
	}

	ComService service(argc, argv);

	return service.exec();
}
