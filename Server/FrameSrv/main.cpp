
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

	//QMessageBox::critical(0, "crab", "<_^____^_>");
	LogWidget log_widget;
	log_widget.show();
	MApplication appobject;

	appobject.POSTR_SPEKTR_SI_BAO("D:\\films\\IK\\ШВ\\БТО1\\А1\\q10", "ШПК", "D:\\films\\IK\\ШВ\\БТО1\\А1\\q10\\g_data\\G.q10", 500, 500000);
	return app.exec();
}