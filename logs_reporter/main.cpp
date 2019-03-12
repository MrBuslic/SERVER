#include <Windows.h>
#include <qmainwindow.h>
#include <QApplication>
#include <QTextCodec>
#include <QStyleFactory>
#include "MainWidget.h"





#include <Windows.h>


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
	app.setStyle(QStyleFactory::create("Motif"));
	LogRWidget main_widget;
    main_widget.show();
    return app.exec();
}