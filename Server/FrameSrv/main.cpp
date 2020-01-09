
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
	SMongoSingleton_v3::Instance();
	fftw::Threading::init();
	fftw::Threading::use_nthreads(std::thread::hardware_concurrency());

	//QMessageBox::critical(0, "crab", "Y<_^___^_>Y");
	LogWidget log_widget;
	log_widget.show();
	MApplication appobject;


	//appobject.PREOBRAZ_KADR_V_KU10("d:/films/IK/FKPCH/A4", "d:/films/IK/FKPCH/A4/q10");
	//qDebug() << appobject.CIKLOGRAMMA_VCH_KONTROL("d:/films/IK/CHKD/chkd.xml", "7");
	//qDebug() << appobject.CHTENIE_FAJLOV_KADRA("ПИ15", "d:/films/IK/CHKD", 0);
	//Sleep(200000);
	return app.exec();
}