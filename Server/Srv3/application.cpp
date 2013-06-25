#include "application.h"

MApplication::MApplication(QObject *parent): QObject(parent)
{
	mca_dll_path = QCoreApplication::applicationDirPath() + "/MCAPUOP.dll";
	LoadLibrary((wchar_t*)mca_dll_path.utf16());
	
}