//#include "PSH3620.h"
#include "MainWidget.h"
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

	//QMessageBox::critical(0, "crab", "crab");
	//MainWidget *main_widget=new MainWidget();
	MainWidget main_widget;
//	main_widget.setMinimumSize(500, 500);
	main_widget.setWindowTitle("Панель управления");
	main_widget.showMaximized();

	return app.exec();
}