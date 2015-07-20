#include <Windows.h>
#include <qapplication.h>
#include <qmainwindow.h>

#include <memory>
#include <stdlib.h>
#include <aclapi.h>
#include <tchar.h>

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

	const wchar_t kPipeName[] = L"\\\\.\\pipe\\BreakpadCrashServices\\MKPABreakpad";
	std::wstring dump_path = L"c:\\Dumps";
	
	if(!exists(bfs::path(dump_path)))
		create_directory(bfs::path(dump_path));
	
	typedef google_breakpad::CrashGenerationServer CGS;

	//////////////////////////////////////////////////////
	//////////////////////////////////////////////////////

	DWORD dwRes, dwDisposition;
    PSID pEveryoneSID = NULL, pAdminSID = NULL;
    PACL pACL = NULL;
    PSECURITY_DESCRIPTOR pSD = NULL;
    EXPLICIT_ACCESS ea[2];
    SID_IDENTIFIER_AUTHORITY SIDAuthWorld =
            SECURITY_WORLD_SID_AUTHORITY;
    SID_IDENTIFIER_AUTHORITY SIDAuthNT = SECURITY_NT_AUTHORITY;
    SECURITY_ATTRIBUTES sa;
    LONG lRes;
    HKEY hkSub = NULL;

    // Create a well-known SID for the Everyone group.
    if(!AllocateAndInitializeSid(&SIDAuthWorld, 1,
                     SECURITY_WORLD_RID,
                     0, 0, 0, 0, 0, 0, 0,
                     &pEveryoneSID))
    {
        //_tprintf(_T("AllocateAndInitializeSid Error %u\n"), GetLastError());
        //goto Cleanup;
    }

    // Initialize an EXPLICIT_ACCESS structure for an ACE.
    // The ACE will allow Everyone read access to the key.
    ZeroMemory(&ea, 2 * sizeof(EXPLICIT_ACCESS));
    ea[0].grfAccessPermissions = KEY_ALL_ACCESS;
    ea[0].grfAccessMode = SET_ACCESS;
    ea[0].grfInheritance= NO_INHERITANCE;
    ea[0].Trustee.TrusteeForm = TRUSTEE_IS_SID;
    ea[0].Trustee.TrusteeType = TRUSTEE_IS_WELL_KNOWN_GROUP;
    ea[0].Trustee.ptstrName  = (LPTSTR) pEveryoneSID;

    // Create a SID for the BUILTIN\Administrators group.
    if(! AllocateAndInitializeSid(&SIDAuthNT, 2,
                     SECURITY_BUILTIN_DOMAIN_RID,
                     DOMAIN_ALIAS_RID_ADMINS,
                     0, 0, 0, 0, 0, 0,
                     &pAdminSID)) 
    {
        //_tprintf(_T("AllocateAndInitializeSid Error %u\n"), GetLastError());
        //goto Cleanup; 
    }

    // Initialize an EXPLICIT_ACCESS structure for an ACE.
    // The ACE will allow the Administrators group full access to
    // the key.
    ea[1].grfAccessPermissions = KEY_ALL_ACCESS;
    ea[1].grfAccessMode = SET_ACCESS;
    ea[1].grfInheritance= NO_INHERITANCE;
    ea[1].Trustee.TrusteeForm = TRUSTEE_IS_SID;
    ea[1].Trustee.TrusteeType = TRUSTEE_IS_GROUP;
    ea[1].Trustee.ptstrName  = (LPTSTR) pAdminSID;

    // Create a new ACL that contains the new ACEs.
    dwRes = SetEntriesInAcl(2, ea, NULL, &pACL);
    if (ERROR_SUCCESS != dwRes) 
    {
        //_tprintf(_T("SetEntriesInAcl Error %u\n"), GetLastError());
        //goto Cleanup;
    }

    // Initialize a security descriptor.  
    pSD = (PSECURITY_DESCRIPTOR) LocalAlloc(LPTR, 
                             SECURITY_DESCRIPTOR_MIN_LENGTH); 
    if (NULL == pSD) 
    { 
        //_tprintf(_T("LocalAlloc Error %u\n"), GetLastError());
        //goto Cleanup; 
    } 
 
    if (!InitializeSecurityDescriptor(pSD,
            SECURITY_DESCRIPTOR_REVISION)) 
    {  
        //_tprintf(_T("InitializeSecurityDescriptor Error %u\n"),
        //                        GetLastError());
        //goto Cleanup; 
    } 
 
    // Add the ACL to the security descriptor. 
    if (!SetSecurityDescriptorDacl(pSD, 
            TRUE,     // bDaclPresent flag   
            pACL, 
            FALSE))   // not a default DACL 
    {  
        //_tprintf(_T("SetSecurityDescriptorDacl Error %u\n"),
        //    GetLastError());
        //goto Cleanup; 
    } 

    // Initialize a security attributes structure.
    sa.nLength = sizeof (SECURITY_ATTRIBUTES);
    sa.lpSecurityDescriptor = pSD;
    sa.bInheritHandle = FALSE;

    // Use the security attributes to set the security descriptor 
    // when you create a key.
    lRes = RegCreateKeyEx(HKEY_CURRENT_USER, _T("mykey"), 0, _T(""), 0, 
            KEY_READ | KEY_WRITE, &sa, &hkSub, &dwDisposition); 
    //_tprintf(_T("RegCreateKeyEx result %u\n"), lRes );

	//////////////////////////////////////////////////////
	/////////////////////////////////////////////////////
	std::shared_ptr<CGS> crash_server(new CGS(kPipeName, 0/*&sa*/,	MC::ShowClientConnected, 0,MC::ShowClientCrashed, 0, MC::ShowClientExited, 0, 0, 0, true, &dump_path));

	if (!crash_server->Start())
		QMessageBox::critical(NULL, "Unable to start server", "Dumper", QMessageBox::Ok);

	app.setQuitOnLastWindowClosed(false);
	return app.exec();
}