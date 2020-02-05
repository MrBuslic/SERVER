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

#include <socket_rpc.h>
using namespace google_breakpad;


std::ofstream code_logging;

#include "Cycle/CycleXMLReader.h"

#ifdef WIN32

int __stdcall WinMain(HINSTANCE, HINSTANCE, LPSTR cmdLine, int)
{
	int argc = __argc;
	char** argv = __argv;

#else
int main(int argc, char **argv)
{
#endif

	QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));

	SMongoSingleton_v3::Instance();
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
		//auto var = BUCycle::Cyclogram_LoadFromFile("d:\\migrate\\projects\\Ã÷¿\\parser\\cycle_gen\\cycgen\\test3.xml");
		auto var = BUCycle::Cyclogram_LoadFromFile("d:\\tmp\\00-047.xml", nullptr);
		return -1;
	}

	QApplication app(argc, argv);
	LogWidget log_widget;
	log_widget.show();
	MonAppl appl;
	return app.exec();
}
