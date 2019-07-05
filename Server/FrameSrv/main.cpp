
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


	//appobject.PREOBRAZ_KADR_V_KU10("d:/films/IK/fkpch_fail", "d:/films/IK/fkpch_fail/q10");
	//appobject.CIKLOGRAMMA_VCH_KONTROL("d:/films/IK/shv_vch.xml", "9");
	//appobject.CHTENIE_FAJLOV_KADRA("ВТФ", "d:/films/IK/m10_new", 0);
	Sleep(20000);
	return app.exec();
}