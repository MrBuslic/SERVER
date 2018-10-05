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
	if (mApp.startupErrors.size() != 0)
	{
		QString err_msg;
		for each (QString error in mApp.startupErrors)
		{
			err_msg += "-- " + error + "\n";
		}
		QMessageBox msg(QMessageBox::Critical, "Запуск", "При запуске программы возникли ошибки:\n" + err_msg);
		msg.addButton(new QPushButton("Продолжить"), QMessageBox::AcceptRole);
		msg.addButton(new QPushButton("Выход"), QMessageBox::RejectRole);
		if (msg.exec())
			return -1;
	}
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
	if (mApp.all_tested){
		QMessageBox msg(QMessageBox::Information, "Самотестирование", "Самотестирование успешно пройдено!", QMessageBox::Ok);
		msg.exec();
	}
	else{
		QMessageBox msg(QMessageBox::Critical, "Самотестирование", "Самотестирование пройдено с ошибками! Рекомендуется завершить работу программы");
		msg.addButton(new QPushButton("Продолжить работу"), QMessageBox::AcceptRole);
		msg.addButton(new QPushButton("Выход"), QMessageBox::RejectRole);
		if (msg.exec())
			return -1;
	}
	img.stop();
	MainWidget* main_widget = new MainWidget(&mApp);
	main_widget->setWindowTitle("Панель управления");
	main_widget->showMaximized();

	return app.exec();
}