
#include "application.h"

#include <QTextCodec>
#include <QtCore/QCoreApplication>
#include <socket_rpc.h>
#include "fftw_wrapper.hpp"
#include <thread>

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

	fftw::Threading::init();
	fftw::Threading::use_nthreads(std::thread::hardware_concurrency());

	//QMessageBox::critical(0, "crab", "Y<_^___^_>Y");
	LogWidget log_widget;
	log_widget.show();
	MApplication appobject;


	//appobject.CHTENIE_FAJLOV_KADRA("ПИ15", "d:/tmp/pi15", 0);
	//Sleep(3000);
	//appobject.ZAPROS_PRINYATYX_MD_CBK("03:04:00", "03:04:08");
	//03:04:04
	return app.exec();
}