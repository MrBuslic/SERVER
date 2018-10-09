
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

	//appobject.POSTR_SPEKTR_SI_BAO("d:/test/SHPK_2", "ШПК", "d:/test/shpk/g_data/G.q10", 500, 500000);
	//appobject.PREOBRAZ_KADR_V_KU10("D:/fkpch", "D:/fkpch/q10");
	//appobject.POBIT_SRAVN_KADR("D:/films/Для Олега/Тестирование БКОИ 10.08.2018 17.26.37/ФКПЧ/Конф_БКОИ_№30/А4_без_сжатия/frame00002.bin", "D:/films/Для Олега/БАО_0301/ЭТАЛОНЫ_ИМИТ/ШПК/rs0000.q10", "D:/films/Для Олега/БАО_0301/ЭТАЛОНЫ_ИМИТ/ФКПЧ/rf0000.q10", 0);
	return app.exec();
}