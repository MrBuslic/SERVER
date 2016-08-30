#include <windows.h>

#include "mon_application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <QtService/qtservice.h>
#include <qstring.h>
#include <Windows.h>
#include <fstream>


#include "client/windows/crash_generation/client_info.h"
#include "client/windows/handler/exception_handler.h"

#include "client/windows/common/ipc_protocol.h"
#include "common/scoped_ptr.h"
#include "google_breakpad/common/minidump_format.h"
#include "client/windows/crash_generation/crash_generation_client.h"

#include "common/windows/string_utils-inl.h"
#include "common/windows/guid_string.h"

using namespace google_breakpad;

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

	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	std::wstring breakpad_command(L"crash_service.exe");

	STARTUPINFOW         siStartupInfo;
	PROCESS_INFORMATION piProcessInfo;
	memset(&siStartupInfo, 0, sizeof(siStartupInfo));
	siStartupInfo.cb = sizeof(siStartupInfo);
	memset(&piProcessInfo, 0, sizeof(piProcessInfo));


	if (!CreateProcessW(NULL, const_cast<LPWSTR>(breakpad_command.c_str()), NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &siStartupInfo, &piProcessInfo))
	{
		//lg << MLoggingScope::logSeverity::lsCritical << "ERROR " << "unable to start breakpad service";
	}

	static int kCustomInfoCount = 2;
	static CustomInfoEntry kCustomInfoEntries[] = {
		CustomInfoEntry(L"prod", L"common"),
		CustomInfoEntry(L"ver", L"1.0"),
	};

	CustomClientInfo custom_info = { kCustomInfoEntries, kCustomInfoCount };

	CrashGenerationClient* crash_generation_client = new CrashGenerationClient(L"\\\\.\\pipe\\BreakpadCrashServices\\MKPABreakpad", MiniDumpNormal, &custom_info);

	ExceptionHandler* g_handler = nullptr;
	int i = 0;
	for (; i<5; i++)
	{
		if (crash_generation_client->Register())
		{
			// Registration with the crash generation server succeeded.
			// Out-of-process dump generation is guaranteed.
			g_handler = new ExceptionHandler(L"", nullptr, nullptr, NULL, ExceptionHandler::HANDLER_ALL, crash_generation_client);
			//g_handler->set_handle_debug_exceptions(true);
			break;
		}
		int tmp = GetLastError();
		Sleep(500);
	}

	//QString log = "temp.log";
	//code_logging = std::ofstream(log.toLocal8Bit());
	//if (code_logging.good())
	//{
	//	Trace::SetOutputStream(code_logging);
	//	Trace::SetOutputLevel(Trace::MSG_DEBUG);
	//};

	if(argc > 1 && !strcmp(argv[1], "-x"))
	{
		//std::locale();
		//auto var = BUCycle::Cyclogram_LoadFromFile("d:\\migrate\\projects\\МЦА\\parser\\cycle_gen\\cycgen\\test3.xml");
		auto var = BUCycle::Cyclogram_LoadFromFile("d:\\tmp\\00-047.xml", nullptr);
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
