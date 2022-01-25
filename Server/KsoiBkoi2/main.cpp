#include <winsock2.h>
#include <windows.h>

#include "application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <QApplication>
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
	try
	{

		QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
		QApplication app(argc, argv);
		//QMessageBox::critical(0, "crab", "<_^____^_>");
		LogWidget log_widget;
		log_widget.show();
		MApplication appobject;
		//appobject.RCVS_NACHAT_PRIYOM_CVS("E:\\work\\mkpa\\env\\Build\\BuildDebug\\bin\\Debug\\new", 5);
		return app.exec();
	}
	catch(const std::exception& err)
	{
		ErrorLog::Instance().writeln(QString(err.what()));
	}
	catch(...)
	{
		ErrorLog::Instance().writeln("Критическая ошибка");
	}
	return 1;
}
