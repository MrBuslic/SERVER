#include <winsock2.h>
#include <windows.h>

#include "mbk07_application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <socket_rpc.h>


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
	QApplication app(argc, argv);
	LogWidget log_widget;
	log_widget.show();
	MBK07Appl appobject;
	return app.exec();
}
