#include <Windows.h>
#include <qapplication.h>
#include <qmainwindow.h>

#include <memory>
#include <stdlib.h>

#include <boost/filesystem.hpp>

#include "client/windows/crash_generation/crash_generation_server.h"
#include "graphic_msg.h"

namespace bfs = boost::filesystem;

SignalDumpMsg* MsgCatcher::signal_emitter = new SignalDumpMsg;
std::wstring MsgCatcher::url = L"";

#ifdef _WIN32
#include <Windows.h>

class SingleAppChecker
{
public:
	SingleAppChecker(wchar_t* name) :  mutexEvent(NULL), mutexName(name)
	{ 
	}
	bool  InstanceExists()
	{
		return OpenMutex(MUTEX_ALL_ACCESS, TRUE, mutexName);
	};

	bool LockInit()
	{
		return (CreateMutex(NULL, FALSE, mutexName) != NULL);	
	};

	bool LockDeinit()
	{
		return (ReleaseMutex(mutexEvent) == TRUE);
	};
private :
	wchar_t* mutexName;
	HANDLE mutexEvent;
};

#include <stdlib.h>

int __stdcall WinMain(HINSTANCE, HINSTANCE, LPSTR cmdLine,int)
{
	int argc = __argc;
	char** argv = __argv;

#else
int main(int argc, char ** argv)
{
#endif
	wchar_t mutex_name[] = L"Global\\BreakpadServerSpyMutex";
	SingleAppChecker sap(mutex_name);
	if(sap.InstanceExists())
	{
		//QMessageBox::information(0, "Ошибка", "Запуск программы невозможен : программа уже запущена, удалите программу из процессов.");
		//Another instance of breakpad already exists
		return 0;
	}
	else
		sap.LockInit();


	QApplication app(argc, argv);
	qRegisterMetaType<std::wstring>();

	typedef MsgCatcher MC;
	MC mc(&app);
	
	if(argc > 1)
	{
		std::string tmp_str(argv[1]);
		MC::url.assign(tmp_str.begin(), tmp_str.end());
	}

	const wchar_t kPipeName[] = L"\\\\.\\pipe\\BreakpadCrashServices\\TestServer";
	std::wstring dump_path = L"c:\\Dumps";
	
	if(!exists(bfs::path(dump_path)))
		create_directory(bfs::path(dump_path));
	
	typedef google_breakpad::CrashGenerationServer CGS;
	std::shared_ptr<CGS> crash_server(new CGS(kPipeName, 0,	MC::ShowClientConnected, 0,MC::ShowClientCrashed, 0, MC::ShowClientExited, 0, 0, 0, true, &dump_path));

	if (!crash_server->Start())
		QMessageBox::critical(NULL, "Unable to start server", "Dumper", QMessageBox::Ok);

	app.setQuitOnLastWindowClosed(false);
	return app.exec();
}