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
	QObject::connect(&mApp, SIGNAL(showResult(bool)), &img, SLOT(getResult(bool)));
	thread->start();	
	img.start();
	while (!mApp.test_complete)
	{
		QApplication::processEvents();
		Sleep(100);
	}
	QMessageBox* message_box = new QMessageBox(0);
	message_box->setWindowTitle("Самотестирование");
	message_box->setStandardButtons(QMessageBox::Ok);
	if (mApp.all_tested){
		message_box->setText("Самотестирование успешно пройдено!");
		message_box->exec();
	}
	else{
		message_box->setText("Самотестирование пройдено с ошибками! Работа программы будет остановлена");
		message_box->exec();
		return -1;
	}
	img.stop();
	MainWidget* main_widget = new MainWidget(&mApp);
	main_widget->setWindowTitle("Панель управления");
	main_widget->showMaximized();

	return app.exec();
}