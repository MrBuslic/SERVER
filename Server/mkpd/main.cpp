#include "PSH3620.h"
#include <QTextCodec>
#include <QApplication>

#ifdef WIN32
#include "windows.h"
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

	PSH3620* main_widget = new PSH3620();
	main_widget->show();

	return app.exec();
}
