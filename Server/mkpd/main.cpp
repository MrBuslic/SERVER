#include "MainWidget.h"
#include <QTextCodec>
#include <QApplication>
#include "startimage.h"
#include "application.h"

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
	MApplication mApp;
	TestThread* thread = new TestThread(&mApp);
	MyLoadImage img;
	QObject::connect(&mApp, SIGNAL(SelfTestStart(QString)), &img, SLOT(setLabelText(QString)));
	QObject::connect(&mApp, SIGNAL(SelfTestComplete(QString)), &img, SLOT(setLabelText(QString)));
	thread->start();	
	img.start();
	while (!mApp.test_complete)
	{
		QApplication::processEvents();
		Sleep(100);
	}
	img.stop();
	MainWidget* main_widget = new MainWidget(&mApp);
	main_widget->setWindowTitle("Панель управления");
	main_widget->showMaximized();

	return app.exec();
}